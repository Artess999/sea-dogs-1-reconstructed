#!/usr/bin/env python3
"""Generate per-module machine-readable string audit descriptions.

Reads the evidence collected from the reference binaries, annotations and
current target builds, compares reference game strings against our built DLLs,
and writes docs/strings/<TARGET>.json for every target.

Usage:
    python tools/recon/strings_audit_json.py [--audit-json PATH] [--out-dir DIR] [TARGET ...]

The bundled evidence snapshot (strings_audit_evidence.json.gz) is used by
default; regenerate it from the reference binaries with
tools/recon/strings_audit_collect.py, or pass --audit-json to use another
evidence JSON.
"""
import argparse, gzip, json, os, re, collections, pefile, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
DEFAULT_AUDIT = Path(__file__).resolve().parent / 'strings_audit_evidence.json.gz'
OUT = ROOT / 'docs' / 'strings'


def load_audit(path):
    p = Path(path)
    if p.suffix == '.gz':
        with gzip.open(p, 'rt', encoding='utf-8') as f:
            return json.load(f)
    with open(p, encoding='utf-8') as f:
        return json.load(f)


parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--audit-json', default=os.environ.get('SD1_STRING_AUDIT_JSON', str(DEFAULT_AUDIT)))
parser.add_argument('--out-dir', default=str(OUT))
parser.add_argument('targets', nargs='*')
args = parser.parse_args()
AUDIT = args.audit_json
OUT = args.out_dir
entries = load_audit(AUDIT)
with open(ROOT / 'tools' / 'recon' / 'targets.json', encoding='utf-8') as f:
    targets = json.load(f)
ROOT = str(ROOT)
OUT = str(OUT)

by_target = collections.defaultdict(list)
for e in entries:
    by_target[e.get('T')].append(e)

printable_re = re.compile(rb'[\x09\x0a\x0d\x20-\x7e]+\x00')

def extract_strings(path):
    """Return {section_name: Counter(text)} for NUL-terminated printable strings in .rdata/.data."""
    if not os.path.exists(path):
        return None
    pe = pefile.PE(path)
    data = pe.__data__
    out = {}
    for s in pe.sections:
        nm = s.Name.rstrip(b'\0').decode('latin1')
        if not (nm.startswith('.rdata') or nm.startswith('.data')):
            continue
        rp = s.PointerToRawData
        sz = min(s.SizeOfRawData, s.Misc_VirtualSize) if s.Misc_VirtualSize else s.SizeOfRawData
        blob = data[rp:rp + sz]
        c = collections.Counter()
        for m in printable_re.finditer(blob):
            c[m.group()[:-1].decode('latin1')] += 1
        out[nm] = c
    return out

def is_ptr_table_decl(decl):
    if not decl:
        return False
    # e.g. "char * g_menuStrings[4];", "char * g_widgetNames[2];"
    return ('char' in decl) and ('*' in decl) and ('[' in decl)

def mode_for(cfg):
    flags = ['/ML', '/W3', '/O2', '/GX-', '/FD', '/nologo', '/c'] + list(cfg.get('cflags') or [])
    if '/GF' in flags:
        return 'gf_readonly'
    if '/Od' in flags:
        return 'od_unpooled'
    # No /Od: build default /O2; /O2 implies /Gf. Explicit /Gf is the same.
    return 'o2_gf_pooled'

def ref_path(target, cfg):
    if target == 'ENGINE':
        return os.path.join(ROOT, 'ref', 'ENGINE.exe')
    return os.path.join(ROOT, 'ref', 'MODULES', cfg.get('filename', target + '.dll'))

def our_path(target, cfg):
    fn = cfg.get('filename', target + '.dll')
    if cfg.get('kind') == 'exe':
        return os.path.join(ROOT, 'sd1_source', 'BUILD', 'game', fn)
    return os.path.join(ROOT, 'sd1_source', 'BUILD', 'game', 'MODULES', fn)

def relpath(p):
    return os.path.relpath(p, ROOT).replace('\\', '/')

def classify_entry(e, mode, ptr_table_bounds):
    sec = e.get('sec')
    va = e.get('va')
    str_val = e.get('str')
    old_ev = set(e.get('evidence') or [])
    code_refs = e.get('code_refs') or 0
    code_fns = e.get('code_fns') or 0
    ptr_sites = e.get('ptr_sites') or []
    identities = e.get('identities') or []
    other_ends = e.get('other_ends') or []
    array_ends = e.get('array_end_refs') or []

    # Multiple references from one function are not proof of a named shared
    # variable: VC6 can reuse one literal address through a local pointer
    # (e.g. Boarding g_strRansack / g_strRansack_2). Count distinct referencing
    # functions plus pointer-table refs as independent references instead.

    # pointer-table boundary coincidence: string immediately after a pointer table,
    # and code compares the table cursor against that address.
    boundary = any(is_ptr_table_decl(x.get('decl')) and (x.get('va', 0) + x.get('size', 0) == va) for x in other_ends)
    spurious_identity_count = 0
    if boundary and identities:
        uniq_ident = set(x.get('insn') for x in identities if x.get('insn') is not None)
        spurious_identity_count = min(code_refs, len(uniq_ident))

    # array_end immediate that is merely the end of a pointer table (layout coincidence)
    array_end_spurious = any(x.get('target') in ptr_table_bounds for x in array_ends)

    effective_code_refs = max(0, code_refs - spurious_identity_count)
    effective_code_fns = 0 if effective_code_refs == 0 else min(code_fns, effective_code_refs)
    multi_unpooled = (
        effective_code_fns >= 2
        or (effective_code_fns >= 1 and len(ptr_sites) >= 1)
        or len(ptr_sites) >= 2
    )
    independent_refs = effective_code_refs + len(ptr_sites)
    dead_no_xref = (code_refs == 0 and not ptr_sites)

    evidence = []
    # old audit evidence tokens
    if sec == '.rdata':
        evidence = ['RDATA']
    if 'write/dst' in old_ev:
        evidence.append('WRITE_OR_DST')
    if 'size/copy' in old_ev:
        evidence.append('BUFFER_SIZE_OR_COPY')
    if 'index/buffer' in old_ev:
        evidence.append('INDEX_OR_BUFFER')
    if 'identity' in old_ev and not boundary:
        evidence.append('IDENTITY')
    if 'array_end' in old_ev and not array_end_spurious:
        evidence.append('ARRAY_END_IDENTITY')
    if mode == 'od_unpooled' and multi_unpooled:
        evidence.append('MULTI_REF_UNPOOLED')

    # determine kind / zero-buffer
    current = e.get('current') or ''
    gi = e.get('global_info') or {}
    if str_val is None:
        kind = 'char_buffer'
    elif str_val == '' and (e.get('decision') == 'DATA_ZERO_BUFFER_GLOBAL' or 'GLOBAL' in current or gi.get('symbol')):
        kind = 'char_buffer'
    else:
        kind = 'string'

    if sec == '.rdata':
        decision = 'GLOBAL_CONST_CHAR_ARRAY'
        evidence = ['RDATA']
    elif sec == '.data':
        if kind == 'char_buffer' and (str_val is None or str_val == ''):
            decision = 'GLOBAL_CHAR_ARRAY'
            evidence = ['ZERO_TAIL_OR_EMPTY_BUFFER']
        elif evidence:
            decision = 'GLOBAL_CHAR_ARRAY'
        else:
            decision = 'INLINE_STRING'
            evidence = ['SINGLE_READONLY_DATA']
            if dead_no_xref:
                evidence.append('DEAD_NO_XREF')
    else:
        # fallback: treat as global const if read-only, else mutable/inline
        decision = 'GLOBAL_CONST_CHAR_ARRAY' if sec == '.rdata' else ('GLOBAL_CHAR_ARRAY' if evidence else 'INLINE_STRING')
        if not evidence:
            evidence = ['SINGLE_READONLY_DATA']

    # pooled target: multiple refs to equal literals are not proof of a variable.
    # Keep the info in evidence only when it did not influence classification.
    if mode != 'od_unpooled' and independent_refs > 1:
        note = 'POOLED_EQUAL_REFS_NOT_PROOF'
    else:
        note = None

    return {
        'kind': kind,
        'decision': decision,
        'evidence': evidence,
        'independent_refs': independent_refs,
        'dead_no_xref': dead_no_xref,
        'note': note,
    }

def make_entry(e, mode, ptr_table_bounds, our_counts):
    cl = classify_entry(e, mode, ptr_table_bounds)
    scope = e.get('universe') or 'excluded'
    text = e.get('str')
    sec = e.get('sec')
    gi = e.get('global_info') or {}
    symbol = gi.get('symbol') if (gi and cl['decision'] in ('GLOBAL_CONST_CHAR_ARRAY', 'GLOBAL_CHAR_ARRAY') and scope != 'excluded') else None
    code_refs = e.get('code_refs') or 0
    ptr_sites = e.get('ptr_sites') or []
    if scope == 'excluded':
        decision = 'EXCLUDED'
        evidence = []
        reason = e.get('reason') or 'excluded'
    else:
        decision = cl['decision']
        evidence = cl['evidence']
        reason = e.get('reason') or ''
    our_count = None
    if text is not None and our_counts is not None:
        our_count = our_counts.get(sec, collections.Counter()).get(text, 0)
    out = {
        'ref_addr': f'0x{e.get("va"):08x}' if e.get('va') is not None else None,
        'section': sec,
        'scope': scope,
        'kind': cl['kind'],
        'text': text,
        'length': len(text) if text is not None else 0,
        'decision': decision,
        'evidence': evidence,
        'symbol': symbol,
        'reason': reason,
        'code_refs': code_refs,
        'pointer_refs': len(ptr_sites),
        'independent_refs': cl['independent_refs'],
        'dead_no_xref': cl['dead_no_xref'],
        'our_occurrences_same_section': our_count,
    }
    if cl['note']:
        out['note'] = cl['note']
    return out

def main():
    os.makedirs(OUT, exist_ok=True)
    only = set(args.targets)
    # write for all targets in targets.json that have an annotation/ref
    target_names = sorted(set(list(by_target.keys()) + list(targets.keys())))
    written = 0
    for target in target_names:
        if only and target not in only:
            continue
        cfg = targets.get(target) or {}
        es = by_target.get(target, [])
        mode = mode_for(cfg)
        # collect pointer table ends across module from other_ends with pointer-array declarations
        ptr_table_bounds = set()
        for e in es:
            for x in (e.get('other_ends') or []):
                if is_ptr_table_decl(x.get('decl')):
                    try:
                        base = x.get('va', 0)
                        ptr_table_bounds.add(base)
                        ptr_table_bounds.add(base + x.get('size', 0))
                    except Exception:
                        pass
        rp = ref_path(target, cfg)
        op = our_path(target, cfg)
        our_counts = extract_strings(op) if os.path.exists(op) else None
        ref_raw_counts = extract_strings(rp) if os.path.exists(rp) else None

        items = []
        for e in es:
            items.append(make_entry(e, mode, ptr_table_bounds, our_counts))
        items.sort(key=lambda x: (int(x['ref_addr'], 16) if x['ref_addr'] else 0))

        # counts
        game = [x for x in items if x['scope'] == 'game']
        amb = [x for x in items if x['scope'] == 'ambiguous']
        excl = [x for x in items if x['scope'] == 'excluded']
        game_dec = collections.Counter(x['decision'] for x in game)
        amb_dec = collections.Counter(x['decision'] for x in amb)
        excl_reasons = collections.Counter(x['reason'] for x in excl)
        game_kinds = collections.Counter(x['kind'] for x in game)

        # comparison: game string multiset by (section,text) vs our binary raw strings same section
        ref_game = collections.Counter()
        ref_addrs = collections.defaultdict(list)
        for x in game:
            if x['kind'] != 'string' or x['text'] is None or x['text'] == '':
                continue
            key = (x['section'], x['text'])
            ref_game[key] += 1
            ref_addrs[key].append((x['ref_addr'], x['dead_no_xref']))

        missing = []
        extra_occ = []
        if our_counts is None:
            our_counts = {}
        all_keys = set(ref_game.keys())
        for sec, c in our_counts.items():
            for t in c:
                all_keys.add((sec, t))
        # only iterate reference game keys for missing/extra occurrences; extra raw separately
        for key in sorted(ref_game.keys(), key=lambda k: (k[0], k[1])):
            sec, text = key
            rn = ref_game[key]
            on = our_counts.get(sec, collections.Counter()).get(text, 0)
            if on < rn:
                addrs = ref_addrs[key]
                missing.append({
                    'section': sec,
                    'text': text,
                    'reference_count': rn,
                    'our_count': on,
                    'missing_count': rn - on,
                    'reference_addresses': [a for a, d in addrs],
                    'dead_no_xref_addresses': [a for a, d in addrs if d],
                })
            elif on > rn:
                ref_raw_n = None
                if ref_raw_counts is not None:
                    ref_raw_n = ref_raw_counts.get(sec, collections.Counter()).get(text, 0)
                extra_occ.append({
                    'section': sec,
                    'text': text,
                    'reference_game_count': rn,
                    'reference_raw_count_same_section': ref_raw_n,
                    'our_count': on,
                    'extra_count': on - rn,
                    'possible_service_occurrence': bool(ref_raw_n is not None and ref_raw_n > rn),
                })

        game_unique_texts = set(t for s, t in ref_game.keys())
        missing_texts = set(x['text'] for x in missing if x['our_count'] == 0)
        unique_equal = len(missing_texts) == 0
        multiset_equal = len(missing) == 0 and len(extra_occ) == 0

        # raw service comparison: unique/multiset counts; list strings only in ours/ref raw (content fully absent on other side)
        raw_summary = None
        raw_only_ours = []
        raw_only_ref = []
        if ref_raw_counts is not None and our_counts is not None:
            ref_all = collections.Counter()
            for sec, c in ref_raw_counts.items():
                for t, n in c.items():
                    ref_all[t] += n
            our_all = collections.Counter()
            for sec, c in our_counts.items():
                for t, n in c.items():
                    our_all[t] += n
            only_ours = sorted((t for t in our_all if our_all[t] > ref_all.get(t, 0)), key=lambda s: (-our_all[s], s))
            only_ref = sorted((t for t in ref_all if ref_all[t] > our_all.get(t, 0)), key=lambda s: (-ref_all[s], s))
            raw_only_ours = [{'text': t, 'our_count': our_all[t], 'ref_count': ref_all.get(t, 0)} for t in only_ours]
            raw_only_ref = [{'text': t, 'ref_count': ref_all[t], 'our_count': our_all.get(t, 0)} for t in only_ref]
            raw_summary = {
                'reference_raw_counts_by_section': {k: sum(v.values()) for k, v in ref_raw_counts.items()},
                'our_raw_counts_by_section': {k: sum(v.values()) for k, v in our_counts.items()},
                'reference_unique_raw': len(ref_all),
                'our_unique_raw': len(our_all),
                'raw_strings_only_in_ours_count': len(raw_only_ours),
                'raw_strings_only_in_reference_count': len(raw_only_ref),
            }

        out = {
            'schema_version': 1,
            'ruleset': 'strings-classification-v1',
            'module': target,
            'reference': relpath(rp),
            'our_binary': relpath(op),
            'our_binary_exists': os.path.exists(op),
            'pooling_mode': mode,
            'compile_flags': cfg.get('cflags', []),
            'file_compile_flags': cfg.get('file_cflags', {}),
            'summary': {
                'reference_entries': len(items),
                'game_entries': len(game),
                'game_strings': game_kinds.get('string', 0),
                'game_char_buffers': game_kinds.get('char_buffer', 0),
                'ambiguous_entries': len(amb),
                'excluded_entries': len(excl),
                'game_decisions': dict(game_dec),
                'ambiguous_decisions': dict(amb_dec),
                'excluded_reasons': dict(excl_reasons),
            },
            'comparison': {
                'method': 'NUL-terminated printable ASCII strings per .rdata/.data section; reference game multiset vs our binary raw multiset',
                'game_unique_texts_equal': unique_equal,
                'game_multiset_equal': multiset_equal,
                'game_unique_text_count': len(game_unique_texts),
                'missing_in_our_binary': missing,
                'extra_occurrences_in_our_binary': extra_occ,
                'raw_service': raw_summary,
            },
            'strings': items,
        }
        # include raw-only lists separately to keep summary compact but still machine-readable
        if raw_summary is not None:
            out['comparison']['raw_only_in_ours'] = raw_only_ours
            out['comparison']['raw_only_in_reference'] = raw_only_ref
        path = os.path.join(OUT, target + '.json')
        with open(path, 'w', encoding='utf-8', newline='\n') as f:
            json.dump(out, f, ensure_ascii=False, indent=1)
            f.write('\n')
        written += 1
    print('written', written)
    print('out', OUT)

if __name__ == '__main__':
    main()
