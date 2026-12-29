#!/usr/bin/env python3
"""Collect string-audit evidence from the reference binaries.

Scans the reference PE files (ref/), annotation markers
(reccmp/annotations/), current source definitions (sd1_source/) and our built
binaries, then writes the evidence snapshot consumed by
tools/recon/strings_audit_json.py.

The output is gzip-compressed JSON by default:
    tools/recon/strings_audit_evidence.json.gz

Usage:
    python tools/recon/strings_audit_collect.py [--out PATH] [TARGET ...]

Requires system Python with pefile and capstone (the same dependencies used by
the other reference-inspection tools).
"""
import argparse, gzip, json, os, re, struct, sys, time
from collections import Counter, defaultdict
from pathlib import Path

import pefile, capstone

ROOT = Path(__file__).resolve().parent.parent.parent
TARGETS = json.load(open(ROOT / 'tools' / 'recon' / 'targets.json', encoding='utf-8'))
DEFAULT_OUT = Path(__file__).resolve().parent / 'strings_audit_evidence.json.gz'
targets = TARGETS

def pe_path(T): return ROOT/'ref'/'ENGINE.exe' if T=='ENGINE' else ROOT/'ref'/'MODULES'/TARGETS[T]['filename']

def parse_annot(T):
    p=ROOT/'reccmp'/'annotations'/(T+'.cpp')
    lines=p.read_text(encoding='utf-8',errors='replace').splitlines()
    markers=[]
    for i,l in enumerate(lines):
        m=re.match(r'^//\s*(FUNCTION|LIBRARY|STUB|GLOBAL|VTABLE|STRING):\s*(\S+)\s+(0x[0-9a-fA-F]+)(.*)$',l)
        if not m: continue
        kind,mod,va=m.group(1),m.group(2),int(m.group(3),16); rest=m.group(4).strip()
        nxt=lines[i+1].strip() if i+1<len(lines) else ''
        symbol=None
        if kind in ('FUNCTION','LIBRARY','STUB'):
            if nxt.startswith('//'):
                t=nxt[2:].strip()
                if t and not re.match(r'^(FUNCTION|LIBRARY|STUB|GLOBAL|VTABLE|STRING):',t):
                    symbol=t
            if symbol is None and rest and rest not in ('SYMBOL',''):
                symbol=rest
        elif kind=='GLOBAL':
            symbol=decl_sym(nxt) if nxt else None
        markers.append({'kind':kind,'va':va,'line':i+1,'next':nxt,'rest':rest,'symbol':symbol})
    return markers

def section_info(pe):
    base=pe.OPTIONAL_HEADER.ImageBase
    secs=[]
    for s in pe.sections:
        name=s.Name.rstrip(b'\0').decode('latin1')
        start=base+s.VirtualAddress; vsize=max(s.Misc_VirtualSize,s.SizeOfRawData)
        secs.append((name,start,start+vsize,s))
    return secs

def section_for(pe,va):
    base=pe.OPTIONAL_HEADER.ImageBase
    s=pe.get_section_by_rva(va-base)
    if s is None: return None
    start=base+s.VirtualAddress; end=start+max(s.Misc_VirtualSize,s.SizeOfRawData)
    if start<=va<end: return s.Name.rstrip(b'\0').decode('latin1')
    return None

def read_mem(pe,va,n):
    try: return pe.get_data(va-pe.OPTIONAL_HEADER.ImageBase,n)
    except Exception: return b''

def cstr(pe,va,maxlen=2048):
    data=read_mem(pe,va,maxlen)
    z=data.find(b'\0')
    if z<0: return None
    b=data[:z]
    if len(b)>1024: return None
    if any(c not in (9,10,13) and (c<0x20 or c>=0x7f) for c in b): return None
    return b.decode('latin1')

def decl_size(decl):
    # approximate sizeof for annotation declaration line
    # strip initializer
    s=decl.split('=')[0].strip().rstrip(';').strip()
    m=re.search(r'([A-Za-z_][A-Za-z0-9_]*)\s*((?:\[[^\]]*\])+)\s*$',s)
    if not m: return None
    name=m.group(1); dims=re.findall(r'\[([^\]]*)\]',m.group(2))
    def eval_dim(x):
        x=x.strip()
        try:
            if x.lower().startswith('0x'): return int(x,16)
            return int(x,0)
        except Exception: return None
    vals=[]
    for d in dims:
        v=eval_dim(d)
        if v is None: return None
        vals.append(v)
    # base type before name
    pre=s[:m.start(1)].strip()
    if '*' in pre:
        elem=4
    elif re.search(r'\b(char|signed char|unsigned char|BYTE|byte)\b',pre):
        elem=1
    elif re.search(r'\b(short|wchar_t|WORD)\b',pre):
        elem=2
    elif re.search(r'\b(int|long|dword|DWORD|float|BOOL|UINT|LONG)\b',pre):
        elem=4
    elif re.search(r'\b(double)\b',pre):
        elem=8
    else:
        return None
    total=elem
    for v in vals: total*=v
    return total

def decl_sym(decl):
    s=decl.split('=')[0].strip().rstrip(';').strip()
    m=re.search(r'([A-Za-z_][A-Za-z0-9_]*)\s*(?:\([^)]*\))?\s*(?:\[[^\]]*\])*\s*$',s)
    return m.group(1) if m else None

# known called functions argument semantics
# map lower name (strip leading _ and @ decoration / stdcall suffix) -> (arg_count, dest_arg_indices, size_arg_indices, stdcall)
CRT_WRITE_ARGS={
 'strcpy':(2,{0},set()), 'strncpy':(3,{0},set()), 'strcat':(2,{0},set()), 'strncat':(3,{0},set()),
 'sprintf':(None,{0},set()), 'vsprintf':(3,{0},set()),
 'memset':(3,{0},{2}), 'memcpy':(3,{0},{2}), 'memmove':(3,{0},{2}),
 'strrev':(1,{0},set()), 'strset':(2,{0},set()), 'strupr':(1,{0},set()), 'strlwr':(1,{0},set()),
 '_itoa':(3,{1},set()), '_ltoa':(3,{1},set()), '_ultoa':(3,{1},set()),
 '_gcvt':(3,{2},set()), '_ecvt':(4,{2},set()), '_fcvt':(4,{2},set()),
 'gets':(1,{0},set()), 'fgets':(3,{0},set()),
 'strtok':(2,{0},set()),
 'wsprintfa':(None,{0},set()), 'wvsprintfa':(2,{0},set()), 'lstrcpya':(2,{0},set()), 'lstrcat':(2,{0},set()), 'lstrcpyn':(3,{0},set()),
 'getprivateprofilestringa':(6,{3},{4}), 'getprivateprofilestructa':(7,{3},{4}),
 'getmodulefilenamea':(3,{1},{2}),
 'gettemppatha':(2,{1},{0}), 'getcurrentdirectorya':(2,{1},{0}),
 'getwindowsdirectorya':(2,{0},{1}), 'getsystemdirectorya':(2,{0},{1}),
 'getfullpathnamea':(4,{2},{1}),
 'readfile':(5,{1},set()),
 'getprivateprofilestringw':(6,{3},{4}),
}
STDCALL_NAMES=set(['getprivateprofilestringa','getprivateprofilestructa','getmodulefilenamea','gettemppatha','getcurrentdirectorya','getwindowsdirectorya','getsystemdirectorya','getfullpathnamea','readfile','writefile','wsprintfa','wvsprintfa','getfileattributesa','createfilea','findfirstfilea','loadlibrarya','getasynckeystate','setfilepointer','closehandle','heapalloc','heapfree','tlsalloc','tlsgetvalue','tlssetvalue','virtualalloc','virtualfree','getprocaddress'])
def norm_callee(name):
    if not name: return ''
    n=name.strip()
    n=re.sub(r'@\d+$','',n) # stdcall decoration
    if n.startswith('_'): n=n[1:]
    if '@' in n: n=n.split('@')[0]
    return n.lower()

def get_imports(pe):
    out={}
    try:
        for entry in pe.DIRECTORY_ENTRY_IMPORT:
            for imp in entry.imports:
                if imp.name:
                    out[imp.address]=imp.name.decode('latin1')
                elif imp.ordinal: out[imp.address]=f'ord_{imp.ordinal}'
    except Exception: pass
    return out

def data_pointer_refs(pe):
    base=pe.OPTIONAL_HEADER.ImageBase
    out=[]
    reloc_sites=[]
    try:
        reloc_sites=pe.DIRECTORY_ENTRY_BASERELOC
    except Exception:
        reloc_sites=None
    if reloc_sites:
        for block in reloc_sites:
            for e in block.entries:
                if getattr(e,'type',None)!=pefile.RELOCATION_TYPE['IMAGE_REL_BASED_HIGHLOW']:
                    continue
                loc=base+e.rva
                ls=section_for(pe,loc)
                if ls not in ('.rdata','.data'): continue
                raw=read_mem(pe,loc,4)
                if len(raw)<4: continue
                val=struct.unpack('<I',raw)[0]
                ts=section_for(pe,val)
                if ts in ('.rdata','.data'):
                    out.append({'site':loc,'site_sec':ls,'target':val,'target_sec':ts,'scan':False})
        return out
    # fallback scan aligned dwords
    for s in pe.sections:
        sn=s.Name.rstrip(b'\0').decode('latin1')
        if sn not in ('.rdata','.data'): continue
        data=s.get_data(); start=base+s.VirtualAddress
        n=min(len(data), max(0,s.Misc_VirtualSize))
        for off in range(0,n-3,4):
            val=struct.unpack_from('<I',data,off)[0]
            ts=section_for(pe,val)
            if ts in ('.rdata','.data'):
                out.append({'site':start+off,'site_sec':sn,'target':val,'target_sec':ts,'scan':True})
    return out

def disasm_targets(T,pe,markers):
    base=pe.OPTIONAL_HEADER.ImageBase
    # module functions from annotation FUNCTION markers (procedures sizes)
    sec=next(s for s in pe.sections if s.Name.rstrip(b'\0')==b'.text')
    faddrs=sorted(set(m['va'] for m in markers if m['kind']=='FUNCTION'))
    if not faddrs:
        return [], [], [], [], []
    try:
        pj=json.load(open(ROOT/'ref'/'rea'/'ida'/T/'procedures.json',encoding='utf-8'))
        bystart={}
        for row in pj:
            a=int(str(row['addr']),16) if not isinstance(row['addr'],int) else row['addr']
            z=int(str(row['size']),16) if not isinstance(row['size'],int) else row['size']
            bystart[a]=z
    except Exception: bystart={}
    text_end=base+sec.VirtualAddress+sec.Misc_VirtualSize
    procs=[]
    for i,a in enumerate(faddrs):
        z=bystart.get(a)
        if z is None or z>0x10000:
            nxt=faddrs[i+1] if i+1<len(faddrs) else min(text_end,a+0x100)
            z=max(1,min(nxt-a,0x4000))
        procs.append((a,z))
    # name maps for call resolution
    name_by_addr={}
    for m in markers:
        if m['kind'] in ('LIBRARY','FUNCTION','STUB') and m.get('symbol'):
            name_by_addr[m['va']]=m['symbol']
    # annotation next line for SYMBOL functions is comment? load lines properly handled below
    imp=get_imports(pe)
    md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True
    md.skipdata=True
    addr_refs=[]    # {insn, fn, target, how, op}
    mem_access=[]   # {insn, fn, eff, base, index, disp, write, size, op}
    call_events=[]  # {insn, fn, callee, args:[{value, arg_index}], ...}
    identity_refs=[] # {insn, fn, target, how}
    text=sec.get_data(); text_va=base+sec.VirtualAddress
    for fn_start,fn_size in procs:
        off=fn_start-text_va
        if off<0 or off>=len(text): continue
        code=text[off:off+fn_size]
        insns=list(md.disasm(code,fn_start))
        # jump targets for reset
        targets=set()
        for ins in insns:
            if ins.mnemonic.startswith('j') and ins.operands and ins.operands[0].type==capstone.x86.X86_OP_IMM:
                targets.add(ins.operands[0].imm)
        # track regs and stack; simple values are int data VA or None
        regs={}
        stack=[]  # index 0 = [esp]
        last_val=None
        def stack_set(idx,val):
            nonlocal stack
            while len(stack)<=idx: stack.append(None)
            stack[idx]=val
        prev_uncond=False
        for ins in insns:
            if ins.address in targets or prev_uncond:
                regs={}
                stack=[]
            prev_uncond=False
            # local helper reads
            mnem=ins.mnemonic
            try:
                if ins.id==0 or mnem=='.byte':
                    continue
                ops=ins.operands
            except Exception:
                continue
            # determine values of operands before execution
            def reg_val(op):
                if op.type==capstone.x86.X86_OP_REG:
                    return regs.get(ins.reg_name(op.reg))
                return None
            def op_val(op):
                if op.type==capstone.x86.X86_OP_REG: return regs.get(ins.reg_name(op.reg))
                if op.type==capstone.x86.X86_OP_IMM: return op.imm & 0xffffffff
                if op.type==capstone.x86.X86_OP_MEM:
                    m=op.mem
                    if m.base==0 and m.index==0:
                        return None  # memory read unknown
                    bv=regs.get(ins.reg_name(m.base)) if m.base else 0
                    iv=regs.get(ins.reg_name(m.index)) if m.index else 0
                    if m.index and iv is None: return None
                    if m.base and bv is None: return None
                    if m.index:
                        # if index is constant? otherwise unknown
                        if iv is None: return None
                        return (bv or 0)+(iv*m.scale)+(m.disp&0xffffffff)
                    return (bv or 0)+(m.disp & 0xffffffff)
                return None
            # Handle stack pointer ops
            if mnem in ('push','pushad'):
                if mnem=='push' and ops:
                    val=op_val(ops[0])
                    # if push immediate in data => address ref captured below
                    stack.insert(0,val)
                else:
                    stack=[None]*8+stack
                # register effects below not needed except esp
            elif mnem=='pop':
                val=stack.pop(0) if stack else None
                if ops and ops[0].type==capstone.x86.X86_OP_REG: regs[ins.reg_name(ops[0].reg)]=val
            elif mnem=='sub' and len(ops)==2 and ops[0].type==capstone.x86.X86_OP_REG and ins.reg_name(ops[0].reg)=='esp' and ops[1].type==capstone.x86.X86_OP_IMM:
                n=(ops[1].imm+3)//4
                stack=[None]*n+stack
            elif mnem=='add' and len(ops)==2 and ops[0].type==capstone.x86.X86_OP_REG and ins.reg_name(ops[0].reg)=='esp' and ops[1].type==capstone.x86.X86_OP_IMM:
                n=(ops[1].imm+3)//4
                stack=stack[n:] if n<=len(stack) else []
            elif mnem=='and' and len(ops)==2 and ops[0].type==capstone.x86.X86_OP_REG and ins.reg_name(ops[0].reg)=='esp':
                stack=[None]*len(stack)
            # Record direct address refs / mem accesses / identity before updates
            # immediate operands and lea absolute
            if mnem=='lea' and len(ops)==2 and ops[0].type==capstone.x86.X86_OP_REG and ops[1].type==capstone.x86.X86_OP_MEM and ops[1].mem.base==0 and ops[1].mem.index==0:
                va=ops[1].mem.disp & 0xffffffff
                secn=section_for(pe,va)
                if secn in ('.rdata','.data','.text'):
                    addr_refs.append({'insn':ins.address,'fn':fn_start,'target':va,'how':'lea','op':f'{mnem} {ins.op_str}','sec':secn})
            for i,op in enumerate(ops):
                if op.type==capstone.x86.X86_OP_IMM:
                    va=op.imm & 0xffffffff
                    secn=section_for(pe,va)
                    if secn in ('.rdata','.data'):
                        addr_refs.append({'insn':ins.address,'fn':fn_start,'target':va,'how':'imm','op':f'{mnem} {ins.op_str}','sec':secn})
                elif op.type==capstone.x86.X86_OP_MEM:
                    m=op.mem
                    # determine access/write
                    access=op.access
                    iswrite=bool(access & capstone.CS_AC_WRITE)
                    # caps may leave 0; use dest position for common writes
                    if i==0 and mnem in ('mov','movzx','movsx','stosb','stosd','stosw','lodsb','lodsd','lea','cmp','test','push','call','jmp'):
                        if mnem in ('mov','movzx','movsx','stosb','stosd','stosw') and len(ops)>1:
                            iswrite=True
                        elif mnem=='lea': iswrite=False
                    # absolute mem access -> content access at disp
                    if m.base==0 and m.index==0:
                        va=m.disp & 0xffffffff
                        secn=section_for(pe,va)
                        if secn in ('.rdata','.data'):
                            mem_access.append({'insn':ins.address,'fn':fn_start,'eff':va,'base':None,'index':False,'disp':0,'write':iswrite,'size':op.size,'op':f'{mnem} {ins.op_str}','direct':True})
                    else:
                        bv=None; iv=None
                        if m.base:
                            bv=regs.get(ins.reg_name(m.base))
                        if m.index:
                            iv=regs.get(ins.reg_name(m.index))
                        # known base data address, index unknown or known
                        if m.base and bv is not None and section_for(pe,bv) in ('.rdata','.data'):
                            eff=bv+(m.disp & 0xffffffff)
                            if not m.index:
                                mem_access.append({'insn':ins.address,'fn':fn_start,'eff':eff,'base':bv,'index':False,'disp':m.disp & 0xffffffff,'write':iswrite,'size':op.size,'op':f'{mnem} {ins.op_str}','direct':False})
                            else:
                                # indexed access based on known base
                                mem_access.append({'insn':ins.address,'fn':fn_start,'eff':bv,'base':bv,'index':True,'disp':m.disp & 0xffffffff,'write':iswrite,'size':op.size,'op':f'{mnem} {ins.op_str}','direct':False})
                        elif m.index and op is None:
                            pass
            # inline/repeated string copy/memset evidence
            if mnem.startswith('rep movs') or mnem in ('movsb','movsd','movsw'):
                esiv=regs.get('esi'); ediv=regs.get('edi'); ecxv=regs.get('ecx')
                scale=2 if 'movsw' in mnem else (4 if 'movsd' in mnem else 1)
                size=ecxv*scale if isinstance(ecxv,int) and 0<=ecxv<0x10000 else None
                if esiv is not None and section_for(pe,esiv) in ('.rdata','.data'):
                    mem_access.append({'insn':ins.address,'fn':fn_start,'eff':esiv,'base':esiv,'index':False,'disp':0,'write':False,'copy':True,'size':size,'op':f'{mnem} {ins.op_str}','direct':False})
                if ediv is not None and section_for(pe,ediv) in ('.rdata','.data'):
                    mem_access.append({'insn':ins.address,'fn':fn_start,'eff':ediv,'base':ediv,'index':False,'disp':0,'write':True,'copy':True,'size':size,'op':f'{mnem} {ins.op_str}','direct':False})
            if mnem.startswith('rep stos') or mnem in ('stosb','stosd','stosw'):
                ediv=regs.get('edi'); ecxv=regs.get('ecx')
                scale=2 if 'stosw' in mnem else (4 if 'stosd' in mnem else 1)
                size=ecxv*scale if isinstance(ecxv,int) and 0<=ecxv<0x10000 else None
                if ediv is not None and section_for(pe,ediv) in ('.rdata','.data'):
                    mem_access.append({'insn':ins.address,'fn':fn_start,'eff':ediv,'base':ediv,'index':False,'disp':0,'write':True,'copy':True,'size':size,'op':f'{mnem} {ins.op_str}','direct':False})
            # Identity test/cmp on registers known to data address
            if mnem in ('test','cmp') and len(ops)>=2:
                # if operand uses register known data address without memory base? capture before update
                vals=[]
                for op in ops[:2]:
                    if op.type==capstone.x86.X86_OP_REG:
                        v=regs.get(ins.reg_name(op.reg))
                        if v is not None and section_for(pe,v) in ('.rdata','.data'):
                            vals.append((v,ins.reg_name(op.reg)))
                    elif op.type==capstone.x86.X86_OP_IMM:
                        v=op.imm & 0xffffffff
                        if section_for(pe,v) in ('.rdata','.data'):
                            vals.append((v,'imm'))
                for v,rn in vals:
                    # if other operand is memory referencing rn, it's content read not identity; but check simply
                    identity_refs.append({'insn':ins.address,'fn':fn_start,'target':v,'how':f'{mnem} {ins.op_str}','reg':rn})
            # Calls
            if mnem=='call' and ops:
                callee=None
                op=ops[0]
                if op.type==capstone.x86.X86_OP_IMM:
                    t=op.imm & 0xffffffff
                    callee=name_by_addr.get(t)
                    if not callee:
                        # maybe import? direct call to IAT? no
                        callee=f'sub_{t:08X}'
                elif op.type==capstone.x86.X86_OP_MEM and op.mem.base==0 and op.mem.index==0:
                    iat=op.mem.disp & 0xffffffff
                    callee=imp.get(iat)
                    if not callee: callee=f'iat_{iat:08X}'
                if callee:
                    key=norm_callee(callee)
                    spec=CRT_WRITE_ARGS.get(key)
                    # capture args as stack top values (up to 8) before call
                    argvals=[stack[i] if i<len(stack) else None for i in range(8)]
                    call_events.append({'insn':ins.address,'fn':fn_start,'callee':callee,'key':key,'args':argvals,'op':f'{mnem} {ins.op_str}'})
                    # pop args if stdcall known
                    if key in STDCALL_NAMES:
                        # guess arg count from spec or common
                        n=spec[0] if spec and spec[0] is not None else 4
                        stack=stack[n:] if n<=len(stack) else []
            # Update regs for simple writes
            if mnem in ('mov','movzx','movsx','lea') and len(ops)>=2 and ops[0].type==capstone.x86.X86_OP_REG:
                dst=ins.reg_name(ops[0].reg)
                if mnem=='lea' and ops[1].type==capstone.x86.X86_OP_MEM and ops[1].mem.base==0 and ops[1].mem.index==0:
                    regs[dst]=ops[1].mem.disp & 0xffffffff
                else:
                    regs[dst]=op_val(ops[1])
                # ignore lower byte partial regs? map them too? regs key like eax/al; if al set unknown maybe keep eax wrong; clear full on partial
                if dst in ('al','ah','ax','bl','bh','bx','cl','ch','cx','dl','dh','dx'):
                    full={'al':'eax','ah':'eax','ax':'eax','bl':'ebx','bh':'ebx','bx':'ebx','cl':'ecx','ch':'ecx','cx':'ecx','dl':'edx','dh':'edx','dx':'edx'}[dst]
                    regs[full]=None
            elif mnem in ('xor','sub') and len(ops)==2 and ops[0].type==capstone.x86.X86_OP_REG and ops[1].type==capstone.x86.X86_OP_REG and ins.reg_name(ops[0].reg)==ins.reg_name(ops[1].reg):
                regs[ins.reg_name(ops[0].reg)]=0
            elif mnem in ('add','sub') and len(ops)==2 and ops[0].type==capstone.x86.X86_OP_REG and ops[1].type==capstone.x86.X86_OP_IMM:
                dst=ins.reg_name(ops[0].reg); old=regs.get(dst)
                if old is not None and section_for(pe,old) in ('.rdata','.data'):
                    delta=ops[1].imm if mnem=='add' else -ops[1].imm
                    regs[dst]=(old+delta)&0xffffffff
                else: regs[dst]=None
            elif mnem in ('inc','dec') and ops and ops[0].type==capstone.x86.X86_OP_REG:
                dst=ins.reg_name(ops[0].reg); old=regs.get(dst)
                if old is not None and section_for(pe,old) in ('.rdata','.data'):
                    regs[dst]=(old+(1 if mnem=='inc' else -1))&0xffffffff
                else: regs[dst]=None
            # mov [esp+disp], val writes stack
            if mnem=='mov' and len(ops)==2 and ops[0].type==capstone.x86.X86_OP_MEM and ops[0].mem.base and ins.reg_name(ops[0].mem.base)=='esp' and ops[0].mem.index==0:
                disp=ops[0].mem.disp
                if disp>=0:
                    val=op_val(ops[1])
                    stack_set(disp//4,val)
            # invalidate caller-saved regs on call
            if mnem=='call':
                for r in ('eax','ecx','edx'):
                    regs[r]=None
            if mnem in ('jmp','ret','retn','int3','hlt','ud2'):
                prev_uncond=True
    return addr_refs,mem_access,call_events,identity_refs,procs



# Alias module globals so the analyzer code (originally imported as `ae`) resolves here.
ae = sys.modules[__name__]

def target_mode(T):
    cf=TARGETS[T].get('cflags',[])
    if '/Od' in cf: return 'Od'
    return 'O2'

def get_defs(T,sym):
    if not sym: return []
    d=ROOT/'sd1_source'/T
    res=[]
    if not d.exists():
        for p in (ROOT/'sd1_source').iterdir():
            if p.is_dir() and p.name.lower()==T.lower(): d=p; break
    if not d.exists(): return []
    pat=re.compile(r'\b'+re.escape(sym)+r'\b')
    for p in list(d.glob('*.cpp'))+list(d.glob('*.h')):
        txt=p.read_text(encoding='utf-8',errors='replace').splitlines()
        for i,line in enumerate(txt):
            if not pat.search(line): continue
            st=line.strip()
            if st.startswith('extern ') or st.startswith('//') or st.startswith('*'): continue
            # skip if it's a usage not declaration: require type token before sym and sym followed by [ = ; (
            if re.search(r'([*]|\b(char|wchar_t|unsigned|signed|int|long|short|float|double|BOOL|DWORD|BYTE|void|[A-Z_][A-Za-z0-9_]*))\s+'+re.escape(sym)+r'\s*(?:\[|=|;|\(|\))',line):
                res.append({'file':str(p.relative_to(ROOT)),'line':i+1,'text':st})
    return res

def source_literal_occurrences(T,s):
    # find string literal occurrences in target source matching decoded s; return count/context
    if s is None: return []
    d=ROOT/'sd1_source'/T
    if not d.exists():
        for p in (ROOT/'sd1_source').iterdir():
            if p.is_dir() and p.name.lower()==T.lower(): d=p; break
    if not d.exists(): return []
    # build c escape forms maybe compare via ast-ish: scan string literals with regex and C-unescape
    def unesc(t):
        out=[]; i=0
        while i<len(t):
            c=t[i]
            if c=='\\' and i+1<len(t):
                n=t[i+1]
                mp={'n':'\n','r':'\r','t':'\t','\\':'\\','"':'"',"'":"'",'0':'\0','a':'\a','b':'\b','f':'\f','v':'\v'}
                if n in mp: out.append(mp[n]); i+=2; continue
                if n in '01234567':
                    j=i+1; oc=''
                    while j<len(t) and len(oc)<3 and t[j] in '01234567': oc+=t[j]; j+=1
                    out.append(chr(int(oc,8))); i=j; continue
                if n=='x':
                    j=i+2; hx=''
                    while j<len(t) and len(hx)<2 and t[j] in '0123456789abcdefABCDEF': hx+=t[j]; j+=1
                    if hx: out.append(chr(int(hx,16))); i=j; continue
                out.append(n); i+=2; continue
            out.append(c); i+=1
        return ''.join(out)
    lits=[]
    for p in list(d.glob('*.cpp'))+list(d.glob('*.h')):
        txt=p.read_text(encoding='utf-8',errors='replace')
        # simple regex string literal (not handles concatenation)
        for m in re.finditer(r'"((?:[^"\\\n]|\\.)*)"',txt):
            val=unesc(m.group(1))
            if val==s:
                line=txt.count('\n',0,m.start())+1
                lits.append({'file':str(p.relative_to(ROOT)),'line':line,'start':m.start(),'raw':m.group(0)})
    return lits

def analyze_target(T, verbose=False):
    mode=target_mode(T)
    pe=pefile.PE(str(ae.pe_path(T)))
    markers=ae.parse_annot(T)
    globals_=[]
    for m in markers:
        if m['kind']=='GLOBAL':
            sz=ae.decl_size(m['next']) if m['next'] else None
            sym=m.get('symbol')
            defs=get_defs(T,sym) if sym else []
            srcdef=defs[0] if defs else None
            srctext=srcdef['text'] if srcdef else ''
            globals_.append({**m,'size':sz,'end':(m['va']+sz) if sz else None,'defs':defs,
                             'src_const':bool(re.search(r'\bconst\b',srctext)),'src_static':bool(re.search(r'\bstatic\b',srctext)),
                             'src_init':'=' in srctext if srcdef else None})
    strings=[m for m in markers if m['kind']=='STRING']
    vtables=[m for m in markers if m['kind']=='VTABLE']
    # import names and addresses
    imp_names={}
    imp_name_vas=set()
    try:
        for entry in pe.DIRECTORY_ENTRY_IMPORT:
            for imp in entry.imports:
                if imp.name:
                    nm=imp.name.decode('latin1'); imp_names[imp.address]=nm
                    imp_name_vas.add(imp.address)
                    # name string is referenced by import descriptor address (RVAs); compute string VA? pefile doesn't give name RVA easily; use import directory parsing later if needed
    except Exception: pass
    # disasm + data pointers
    addr_refs,mem_access,call_events,identity_refs,procs=ae.disasm_targets(T,pe,markers)
    data_ptrs=ae.data_pointer_refs(pe)
    # maps
    refs_by_target=defaultdict(list)
    for r in addr_refs: refs_by_target[r['target']].append(r)
    ident_by_target=defaultdict(list)
    for r in identity_refs: ident_by_target[r['target']].append(r)
    ptr_by_target=defaultdict(list)
    for r in data_ptrs: ptr_by_target[r['target']].append(r)
    # call args by address (value)
    call_by_target=defaultdict(list)
    for c in call_events:
        for i,v in enumerate(c['args']):
            if v is not None:
                call_by_target[v].append({'insn':c['insn'],'fn':c['fn'],'callee':c['callee'],'key':c['key'],'arg_index':i,'args':c['args'],'op':c['op']})
    # global object ranges for containment/end
    gobjs=[g for g in globals_ if g['size'] is not None]
    ends_by_va=defaultdict(list)
    for g in gobjs:
        ends_by_va[g['va']+g['size']].append(g)
    marker_by_va={m['va']:m for m in markers if m['kind'] in ('GLOBAL','STRING')}
    all_marker_by_va={m['va']:m for m in markers}
    vtable_vas=set(v['va'] for v in vtables)
    # candidate addresses
    cands=set(marker_by_va)
    for va in refs_by_target:
        if ae.cstr(pe,va) is not None: cands.add(va)
    for va in ptr_by_target:
        if ae.cstr(pe,va) is not None: cands.add(va)
    # maybe current GLOBAL char arrays with no cstr should be included separately later
    # helpers
    def find_enclosing(va):
        res=[]
        for g in gobjs:
            if g['va']<=va<g['va']+g['size']:
                res.append(g)
        return res
    rows=[]
    for va in sorted(cands):
        sec=ae.section_for(pe,va)
        if sec not in ('.rdata','.data'): continue
        s=ae.cstr(pe,va)
        mk=marker_by_va.get(va)
        # predecessor/interior
        interior=False
        prev=ae.read_mem(pe,va-1,1)
        if prev and prev[0]!=0 and prev[0]>=0x20 and prev[0]<0x7f:
            # scan backward up to 100 bytes until NUL/nonprintable
            back=ae.read_mem(pe,va-100,100) if va>=1 else b''
            if back:
                z=back.rfind(b'\0')
                if z>=0 and all((c in (9,10,13) or 0x20<=c<0x7f) for c in back[z+1:]):
                    interior=True
        # refs
        ar=[r for r in refs_by_target.get(va,[])]
        # code instruction sites (address refs) dedupe
        code_sites=sorted(set(r['insn'] for r in ar))
        # data pointer sites
        ptr_sites=sorted(set(r['site'] for r in ptr_by_target.get(va,[])))
        # calls
        cr=call_by_target.get(va,[])
        # mem accesses relevant
        span = (mk['size'] if mk and mk['kind']=='GLOBAL' and mk.get('size') else None) or (len(s)+1 if s is not None else 1)
        maxspan=max(span, len(s)+1 if s is not None else 1)
        rel_mem=[]
        for m in mem_access:
            if m['direct']:
                if va<=m['eff']<va+maxspan+32: # allow access within buffer/beyond string
                    # only count if within reasonable declared span or string+4? control false positives: require <= va+maxspan or base exact
                    if m['eff']<va+maxspan:
                        rel_mem.append({**m,'kind':'direct','offset':m['eff']-va})
            else:
                if m['base']==va:
                    rel_mem.append({**m,'kind':'base','offset':m['disp']})
                elif m['eff']>=va and m['eff']<va+maxspan:
                    rel_mem.append({**m,'kind':'eff','offset':m['eff']-va})
        # identity refs
        ids=ident_by_target.get(va,[])
        # array_end refs
        array_end_refs=[]
        end_targets=set()
        if span:
            end_targets.add(va+span)
        if s is not None:
            end_targets.add(va+len(s)+1)
        for t in end_targets:
            if t==va: continue
            # a reference to the start of another string/object is not this array's end
            ts=ae.cstr(pe,t)
            if ts: continue
            for r in refs_by_target.get(t,[]):
                array_end_refs.append({'target':t,'insn':r['insn'],'op':r['op'],'fn':r['fn']})
            for r in ident_by_target.get(t,[]):
                array_end_refs.append({'target':t,'insn':r['insn'],'op':r['how'],'fn':r['fn']})
        # other object ends coinciding
        other_ends=[{'va':g['va'],'sym':g['symbol'],'decl':g['next'],'size':g['size']} for g in ends_by_va.get(va,[])]
        # write/index evidence
        copy_refs=[m for m in rel_mem if m.get('copy') and m.get('write')]
        direct_writes=[m for m in rel_mem if m.get('write')]
        # call dest writes
        call_dst=[]; call_size=[]; call_unknown=[]
        for c in cr:
            spec=ae.CRT_WRITE_ARGS.get(c['key'])
            if spec and c['arg_index'] in spec[1]:
                call_dst.append(c)
                if spec[2]:
                    for ai in spec[2]:
                        if ai<len(c['args']) and c['args'][ai] is not None:
                            call_size.append({'callee':c['callee'],'size':c['args'][ai]})
            elif spec and c['arg_index'] not in spec[1]:
                pass
            else:
                call_unknown.append(c)
        index_access=[m for m in rel_mem if (m.get('index') or (m.get('kind')=='base' and m.get('offset',0)!=0) or (m.get('write') and m.get('kind') in ('direct','base','eff')))]
        # content direct read/write any
        has_mem=bool(rel_mem)
        # references count
        indep_code=set(code_sites)
        # exclude code refs that are only coincident other array end not string? keep raw counts plus separate
        other_end_insns=set()
        for g in other_ends:
            for r in refs_by_target.get(va,[]):
                # if instruction equals? all refs at va; ambiguous if this target is end of another array
                other_end_insns.add(r['insn'])
        # check other end refs instruction context: cmp/mov? mark all ambiguous
        funcs=set(r['fn'] for r in ar)
        if mode=='Od':
            multi_od = (len(funcs)>=2) or (len(funcs)>=1 and len(ptr_sites)>=1) or (len(ptr_sites)>=2)
        else:
            multi_od = False
        # current state/marker
        marker_kind=mk['kind'] if mk else None
        # enclosing global object (not self marker)
        enc=find_enclosing(va)
        field_of=[g for g in enc if g['va']!=va]
        # exclusion guesses
        excl=[]
        if va in vtable_vas: excl.append('vtable')
        if s and (s.startswith('.?A') or s.startswith('.?B')): excl.append('rtti')
        if field_of: excl.append('field/embedded-object')
        # markers for CRT? none yet
        # source info
        if mk and mk['kind']=='GLOBAL':
            ginfo=next((g for g in globals_ if g['va']==va),None)
        else: ginfo=None
        # literal occurrences (limit costly? do only when needed? all could be huge 105*strings; okay maybe slow. skip for now unless marker STRING/unmarked rdata?)
        lits=[]
        if (marker_kind in (None,'STRING')) and s is not None:
            # only match for unmarked rdata or STRING markers maybe many; do on demand? skip for report speed? We'll include for rdata/unmarked only
            if sec=='.rdata' or marker_kind is None:
                lits=source_literal_occurrences(T,s)[:5]
        # provisional evidence flags
        ev=[]
        if direct_writes or call_dst: ev.append('write/dst')
        if call_size or copy_refs: ev.append('size/copy')
        if index_access: ev.append('index/buffer')
        if array_end_refs: ev.append('array_end')
        if ids: ev.append('identity')
        if multi_od: ev.append('od_multi_ref')
        # classification
        if excl:
            cls='EXCLUDE:'+','.join(sorted(set(excl)))
        elif sec=='.rdata':
            cls='RDATA_GLOBAL_CONST_ARRAY'
        elif sec=='.data':
            if ev:
                cls='DATA_GLOBAL_MUTABLE'
            else:
                cls='DATA_INLINE_LITERAL'
        else:
            cls='OTHER'
        rows.append({
            'T':T,'va':va,'sec':sec,'str':s,'len':len(s) if s is not None else None,'interior':interior,
            'marker':marker_kind,'marker_next':mk['next'] if mk else None,'decl_size':mk.get('size') if mk else None,
            'global_info':ginfo,'defs':ginfo['defs'][:3] if ginfo else [],
            'code_refs':len(code_sites),'code_fns':len(funcs),'func_list':sorted(funcs)[:10],'code_sites':code_sites[:20],'ptr_sites':ptr_sites[:20],
            'call_dst':[c['callee'] for c in call_dst[:5]],'call_size':call_size[:5],
            'direct_writes':[{'insn':m['insn'],'op':m['op']} for m in direct_writes[:5]],
            'copy_refs':[{'insn':m['insn'],'op':m['op'],'size':m.get('size'),'write':m.get('write')} for m in copy_refs[:5]],
            'index_access':[{'insn':m['insn'],'op':m['op'],'offset':m.get('offset'),'index':m.get('index')} for m in index_access[:5]],
            'array_end_refs':array_end_refs[:5],
            'other_ends':other_ends,'identities':[{'insn':r['insn'],'how':r['how']} for r in ids[:5]],
            'excl':excl,'evidence':ev,'class':cls,'mode':mode,'lits':lits
        })
    pe.close()
    return {'T':T,'mode':mode,'file_cflags':TARGETS[T].get('file_cflags',{}),'markers':len(markers),
            'global_count':len(globals_),'string_markers':len(strings),'rows':rows,'procs':len(procs)}



CRT_PAT=re.compile(r'^(\(null\)|runtime error |TLOSS error|SING error|DOMAIN error|R60\d\d|Microsoft |abnormal program|_y[01n]|frexp|fmod|_hypot|_cabs|ldexp|modf|fabs|floor|ceil|tan|cos|sin|sqrt|atan2|atan|acos|asin|tanh|cosh|sinh|log10|log|pow|exp|\.\?A|\.\?B)')
def has_str_init(text):
    if not text: return False
    # string literal in declaration or source
    return bool(re.search(r'=\s*"',text) or re.search(r'=\s*L"',text))
def is_multidim(nextline,defs):
    parts=[]
    if nextline: parts.append(nextline.split('=',1)[0])
    for d in defs: parts.append(d['text'].split('=',1)[0])
    for txt in parts:
        if re.search(r'\][^;=)]*\[', txt): return True
    return False
def is_char_array_decl(nextline,defs):
    # examine declaration head (before initializer '='), not string literal contents
    parts=[]
    if nextline: parts.append(nextline.split('=',1)[0])
    for d in defs:
        parts.append(d['text'].split('=',1)[0])
    txt=' '.join(parts)
    if not re.search(r'\bchar\b',txt): return False
    if re.search(r'\bchar\s*\*+',txt) or re.search(r'\*+\s*[A-Za-z_]',txt): return False
    if not re.search(r'\[',txt): return False
    return True
def classify(r):
    x=dict(r)
    T=x['T']; sec=x['sec']; mk=x['marker']; s=x['str']; ev=x['evidence']
    defs=x.get('defs') or []
    decl=x.get('marker_next') or ''
    srcdef=defs[0]['text'] if defs else ''
    # exclusions already flagged
    if x['excl']:
        return {**x,'universe':'excluded','reason':'/'.join(x['excl']),'decision':'','action':'','current':''}
    if mk=='GLOBAL':
        ischar=is_char_array_decl(decl,defs)
        if not ischar:
            return {**x,'universe':'excluded','reason':'non-string data/pointer/struct','decision':'','action':'','current':'GLOBAL non-string'}
        if is_multidim(decl,defs):
            return {**x,'universe':'excluded','reason':'array field object (multidim char array)','decision':'','action':'','current':'GLOBAL char[][]'}
        # char array; determine string vs buffer/numeric
        src_const=bool(re.search(r'\bconst\b',srcdef))
        ann_const=bool(re.search(r'\bconst\b',decl))
        if sec=='.rdata':
            # string if printable or string init; numeric rdata char arrays excluded if no string init
            if (s is None or s=='') and not has_str_init(srcdef) and not has_str_init(decl):
                return {**x,'universe':'excluded','reason':'numeric/non-string char array','decision':'','action':'','current':'GLOBAL char[]'}
            eff_const=src_const if defs else ann_const
            current='GLOBAL const char[]' if eff_const else 'GLOBAL char[]'
            decision='RDATA_CONST_ARRAY'
            action='OK' if (eff_const and (src_const or not defs)) else 'MAKE_CONST'
            if src_const and not ann_const: action='SYNC_ANNOT_CONST'
            if not defs and ann_const: action='OK'
            return {**x,'universe':'game','reason':'','decision':decision,'action':action,'current':current}
        else: # .data
            is_brace_init = (bool(re.search(r'=\s*\{', srcdef or decl)) and not has_str_init(srcdef) and not has_str_init(decl))
            eff_const=src_const if defs else ann_const
            if (s is None or s=='') and not has_str_init(srcdef) and not has_str_init(decl):
                current='GLOBAL char[]' if not eff_const else 'GLOBAL const char[]'
                decision='DATA_ZERO_BUFFER_GLOBAL'
                action='OK' if not eff_const else 'MAKE_MUTABLE'
                return {**x,'universe':'game','reason':'','decision':decision,'action':action,'current':current}
            if is_brace_init:
                current='GLOBAL char[]' if not eff_const else 'GLOBAL const char[]'
                return {**x,'universe':'game','reason':'','decision':'DATA_ZERO_BUFFER_GLOBAL','action':'OK' if not eff_const else 'MAKE_MUTABLE','current':current}
            # string char array in .data
            current='GLOBAL char[]' if not eff_const else 'GLOBAL const char[]'
            if ev:
                decision='DATA_GLOBAL'
                action='OK' if not eff_const else 'MAKE_MUTABLE'
            else:
                decision='DATA_INLINE'
                action='TO_INLINE'
            return {**x,'universe':'game','reason':'','decision':decision,'action':action,'current':current}
    if mk=='STRING':
        if sec=='.rdata':
            return {**x,'universe':'game','reason':'','decision':'RDATA_CONST_ARRAY','action':'RESTORE_CONST_ARRAY','current':'STRING inline'}
        else:
            if ev:
                return {**x,'universe':'game','reason':'','decision':'DATA_GLOBAL','action':'RESTORE_GLOBAL_CHAR','current':'STRING inline'}
            else:
                return {**x,'universe':'game','reason':'','decision':'DATA_INLINE','action':'OK','current':'STRING inline'}
    # unmarked
    if sec=='.rdata':
        if s and CRT_PAT.search(s):
            return {**x,'universe':'excluded','reason':'CRT/third-party string','decision':'','action':'','current':''}
        if x['code_refs']==0 and not x['lits']:
            # could be CRT data table or unreferenced metadata
            return {**x,'universe':'excluded','reason':'CRT/third-party or metadata (no module code ref)','decision':'','action':'','current':''}
        if s is None or s=='':
            return {**x,'universe':'excluded','reason':'non-string/data table','decision':'','action':'','current':''}
        if x['lits']:
            return {**x,'universe':'game','reason':'','decision':'RDATA_CONST_ARRAY','action':'RESTORE_CONST_ARRAY','current':'unmarked inline literal'}
        else:
            return {**x,'universe':'ambiguous','reason':'unmarked rdata string without source literal','decision':'RDATA_CONST_ARRAY','action':'REVIEW','current':'unmarked'}
    # .data unmarked
    if s is None or s=='':
        return {**x,'universe':'excluded','reason':'non-string/data','decision':'','action':'','current':''}
    if not x['lits']:
        # ref-only dead table string, decide inline unless evidence; no source table
        dec='DATA_GLOBAL' if ev else 'DATA_INLINE'
        return {**x,'universe':'ambiguous','reason':'reference-only/dead table string (no current source literal/table)','decision':dec,'action':'REFERENCE_ONLY','current':'unmarked ref-only'}
    # source literal exists
    if ev:
        return {**x,'universe':'game','reason':'','decision':'DATA_GLOBAL','action':'RESTORE_GLOBAL_CHAR','current':'unmarked inline literal'}
    return {**x,'universe':'game','reason':'','decision':'DATA_INLINE','action':'OK','current':'unmarked inline literal'}



def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--out', default=str(DEFAULT_OUT))
    ap.add_argument('targets', nargs='*')
    args = ap.parse_args()
    names = args.targets or sorted(TARGETS)
    bad = [t for t in names if t not in TARGETS]
    if bad:
        ap.error('unknown target(s): ' + ', '.join(bad))
    res = []
    for T in names:
        t0 = time.time()
        r = analyze_target(T)
        res.append(r)
        print(f'{T}: {len(r["rows"])} evidence rows ({time.time()-t0:.1f}s)', flush=True)
    allc = []
    for tr in res:
        T = tr['T']
        for r in tr['rows']:
            c = classify(r)
            c['mode'] = tr['mode']
            allc.append(c)
    payload = json.dumps(allc, ensure_ascii=False, indent=1)
    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    if out.suffix == '.gz':
        out.write_bytes(gzip.compress(payload.encode('utf-8'), compresslevel=9))
    else:
        out.write_text(payload, encoding='utf-8')
    print(f'wrote {out}: {len(allc)} entries, {len(names)} target(s)')


if __name__ == '__main__':
    main()
