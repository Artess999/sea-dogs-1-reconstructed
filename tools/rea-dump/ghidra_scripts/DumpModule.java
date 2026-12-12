// Dump one binary's functions, assembly, string references and pseudocode to
// the shared rea-dump raw format (meta.json + functions.jsonl), mirroring the
// idalib analyser's output so the assembler can consume either provider.
//
// Runs under analyzeHeadless as a -postScript; args[0] is the raw output
// directory. External functions are listed in meta["externals"] and omitted
// from functions.jsonl; thunks are listed in meta["thunks"] and emitted
// normally. A decompiler failure records pseudocode: null plus an error string
// and continues; it never aborts the dump.
//
// @category rea-dump

import java.io.BufferedWriter;
import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.OutputStreamWriter;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.List;

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressIterator;
import ghidra.program.model.address.AddressSetView;
import ghidra.program.model.data.StringDataInstance;
import ghidra.program.model.listing.CodeUnit;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.listing.Program;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolTable;

public class DumpModule extends GhidraScript {

    private static final String ANALYSER_NAME = "Ghidra 12.1.4";
    private static final String ANALYSER_VERSION = "12.1.4";

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 1) {
            throw new IllegalArgumentException("missing raw output directory argument");
        }
        File rawDir = new File(args[0]);
        if (!rawDir.isDirectory() && !rawDir.mkdirs()) {
            throw new IOException("cannot create raw dir: " + rawDir);
        }

        Program program = currentProgram;
        Listing listing = program.getListing();

        List<Long> externals = new ArrayList<>();
        List<Long> thunks = new ArrayList<>();
        List<String> warnings = new ArrayList<>();

        DecompInterface ifc = new DecompInterface();
        ifc.openProgram(program);

        File functionsFile = new File(rawDir, "functions.jsonl");
        int count = 0;
        try (BufferedWriter writer = new BufferedWriter(
                new OutputStreamWriter(new FileOutputStream(functionsFile),
                        StandardCharsets.UTF_8))) {
            FunctionIterator iter = program.getFunctionManager().getFunctions(true);
            while (iter.hasNext() && !monitor.isCancelled()) {
                Function f = iter.next();
                long entry = f.getEntryPoint().getOffset();
                if (f.isExternal()) {
                    externals.add(entry);
                    continue;
                }
                if (f.isThunk()) {
                    thunks.add(entry);
                }
                writeFunction(writer, listing, ifc, f, warnings);
                count++;
            }
        } finally {
            ifc.dispose();
        }

        // External functions live in a separate collection: getFunctions(true)
        // excludes them in Ghidra 12.1.4. Record their EXTERNAL-space offsets
        // (the brief's "entry offset") so the externals inventory is complete.
        FunctionIterator extIter = program.getFunctionManager().getExternalFunctions();
        while (extIter.hasNext() && !monitor.isCancelled()) {
            externals.add(extIter.next().getEntryPoint().getOffset());
        }

        writeMeta(rawDir, program, externals, thunks, warnings);

        println("WROTE " + count + " functions");
    }

    private void writeFunction(BufferedWriter writer, Listing listing, DecompInterface ifc,
            Function f, List<String> warnings) throws IOException {
        long addr = f.getEntryPoint().getOffset();
        AddressSetView body = f.getBody();
        long size = body == null ? 0L : body.getNumAddresses();
        String name = f.getName();
        if (name == null || name.isEmpty()) {
            name = "sub_" + Long.toHexString(addr).toUpperCase();
        }

        StringBuilder sb = new StringBuilder();
        sb.append("{\"addr\":").append(addr);
        sb.append(",\"size\":").append(size);
        sb.append(",\"name\":").append(jsonString(name));
        sb.append(",\"insns\":[");
        if (body != null) {
            InstructionIterator ii = listing.getInstructions(body, true);
            boolean first = true;
            while (ii.hasNext() && !monitor.isCancelled()) {
                Instruction insn = ii.next();
                if (!first) {
                    sb.append(',');
                }
                first = false;
                sb.append("{\"ea\":").append(insn.getAddress().getOffset());
                sb.append(",\"text\":").append(jsonString(instructionText(insn)));
                sb.append(",\"comment\":")
                        .append(jsonString(instructionComment(listing, insn)));
                sb.append('}');
            }
        }
        sb.append(']');

        String pseudocode = null;
        String error = null;
        try {
            DecompileResults res = ifc.decompileFunction(f, 120, monitor);
            if (res != null && res.decompileCompleted()
                    && res.getDecompiledFunction() != null) {
                pseudocode = res.getDecompiledFunction().getC();
                if (pseudocode == null) {
                    error = "Ghidra decompiler produced no output";
                }
            } else {
                error = (res != null && res.getErrorMessage() != null)
                        ? res.getErrorMessage()
                        : "Ghidra decompiler produced no output";
            }
        } catch (Exception exc) {
            error = "Ghidra decompiler failed: " + exc;
        }
        if (pseudocode == null) {
            warnings.add("pseudocode failed for 0x" + Long.toHexString(addr)
                    + " (" + name + ")");
        }

        sb.append(",\"pseudocode\":").append(jsonString(pseudocode));
        sb.append(",\"error\":").append(jsonString(error));
        sb.append('}');
        writer.write(sb.toString());
        writer.write("\n");
    }

    private String instructionText(Instruction insn) {
        int n = insn.getNumOperands();
        if (n == 0) {
            return insn.getMnemonicString();
        }
        StringBuilder sb = new StringBuilder(insn.getMnemonicString());
        for (int i = 0; i < n; i++) {
            sb.append(i == 0 ? " " : ", ");
            sb.append(insn.getDefaultOperandRepresentation(i));
        }
        return sb.toString();
    }

    private String instructionComment(Listing listing, Instruction insn) {
        String comment = insn.getComment(CodeUnit.EOL_COMMENT);
        if (comment != null && !comment.isEmpty()) {
            return comment;
        }
        Reference[] refs = insn.getReferencesFrom();
        for (Reference ref : refs) {
            Data data = listing.getDataAt(ref.getToAddress());
            if (data != null && StringDataInstance.isString(data)) {
                StringDataInstance sdi = StringDataInstance.getStringDataInstance(data);
                if (sdi != null) {
                    String value = sdi.getStringValue();
                    if (value != null) {
                        return "\"" + value + "\"";
                    }
                }
            }
        }
        return null;
    }

    private void writeMeta(File rawDir, Program program, List<Long> externals,
            List<Long> thunks, List<String> warnings) throws IOException {
        String executablePath = normalizePath(program.getExecutablePath());
        String binary = executablePath == null ? program.getName()
                : new File(executablePath).getName();

        StringBuilder sb = new StringBuilder();
        sb.append("{\n");
        sb.append("  \"binary\": ").append(jsonString(binary)).append(",\n");
        sb.append("  \"binary_path\": ").append(jsonString(executablePath)).append(",\n");
        sb.append("  \"sha256\": ")
                .append(jsonString(program.getExecutableSHA256())).append(",\n");
        sb.append("  \"provider\": \"ghidra\",\n");
        sb.append("  \"analyser\": {\"name\": ").append(jsonString(ANALYSER_NAME))
                .append(", \"version\": ").append(jsonString(ANALYSER_VERSION))
                .append("},\n");
        sb.append("  \"image_base\": ")
                .append(program.getImageBase().getOffset()).append(",\n");
        sb.append("  \"sections\": ").append(sectionsJson(program)).append(",\n");
        sb.append("  \"entry\": ").append(entryJson(program)).append(",\n");
        sb.append("  \"externals\": ").append(longArray(externals)).append(",\n");
        sb.append("  \"thunks\": ").append(longArray(thunks)).append(",\n");
        sb.append("  \"vtable_targets\": [],\n");
        sb.append("  \"recognized\": [],\n");
        sb.append("  \"warnings\": ").append(stringArray(warnings)).append("\n");
        sb.append("}\n");

        File metaFile = new File(rawDir, "meta.json");
        try (BufferedWriter writer = new BufferedWriter(
                new OutputStreamWriter(new FileOutputStream(metaFile),
                        StandardCharsets.UTF_8))) {
            writer.write(sb.toString());
        }
    }

    private String sectionsJson(Program program) {
        List<MemoryBlock> blocks = new ArrayList<>(Arrays.asList(program.getMemory().getBlocks()));
        blocks.sort(Comparator.comparingLong(b -> b.getStart().getOffset()));
        StringBuilder sb = new StringBuilder("[");
        for (int i = 0; i < blocks.size(); i++) {
            if (i > 0) {
                sb.append(',');
            }
            MemoryBlock b = blocks.get(i);
            sb.append("{\"name\":").append(jsonString(b.getName()));
            sb.append(",\"start\":").append(b.getStart().getOffset());
            // getEnd() is the last byte (inclusive); the raw schema stores an
            // exclusive end (matching IDA seg.end_ea and the half-open
            // (start, end) intervals coverage.py subtracts).
            sb.append(",\"end\":").append(b.getEnd().getOffset() + 1L);
            sb.append(",\"exec\":").append(b.isExecute());
            sb.append('}');
        }
        sb.append(']');
        return sb.toString();
    }

    private String entryJson(Program program) {
        SymbolTable syms = program.getSymbolTable();
        AddressIterator it = syms.getExternalEntryPointIterator();
        Long entry = null;
        Long fallback = null;
        while (it.hasNext()) {
            Address address = it.next();
            long offset = address.getOffset();
            if (fallback == null) {
                fallback = offset;
            }
            Symbol sym = syms.getPrimarySymbol(address);
            if (sym != null && "entry".equalsIgnoreCase(sym.getName())) {
                entry = offset;
                break;
            }
        }
        if (entry == null) {
            entry = fallback;
        }
        return entry == null ? "null" : jsonString("0x" + Long.toHexString(entry));
    }

    // Ghidra reports a local Windows import path as "/D:/dir/file"; strip the
    // leading separator so the assembler can reopen the original binary.
    private static String normalizePath(String path) {
        if (path != null && path.length() > 2 && path.charAt(0) == '/'
                && path.charAt(2) == ':' && Character.isLetter(path.charAt(1))) {
            return path.substring(1);
        }
        return path;
    }

    private static String longArray(List<Long> values) {
        StringBuilder sb = new StringBuilder("[");
        for (int i = 0; i < values.size(); i++) {
            if (i > 0) {
                sb.append(',');
            }
            sb.append(values.get(i));
        }
        sb.append(']');
        return sb.toString();
    }

    private static String stringArray(List<String> values) {
        StringBuilder sb = new StringBuilder("[");
        for (int i = 0; i < values.size(); i++) {
            if (i > 0) {
                sb.append(',');
            }
            sb.append(jsonString(values.get(i)));
        }
        sb.append(']');
        return sb.toString();
    }

    // Minimal JSON string encoder. Printable non-ASCII is written literally so
    // the file stays UTF-8 with no unicode escapes (only quote, backslash and
    // the named control characters are escaped; raw control bytes below 0x20
    // use the four-hex-digit escape form).
    private static String jsonString(String s) {
        if (s == null) {
            return "null";
        }
        StringBuilder sb = new StringBuilder(s.length() + 2);
        sb.append('"');
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            switch (c) {
                case '\\':
                    sb.append("\\\\");
                    break;
                case '"':
                    sb.append("\\\"");
                    break;
                case '\n':
                    sb.append("\\n");
                    break;
                case '\r':
                    sb.append("\\r");
                    break;
                case '\t':
                    sb.append("\\t");
                    break;
                default:
                    if (c < 0x20) {
                        sb.append(String.format("\\u%04x", (int) c));
                    } else {
                        sb.append(c);
                    }
            }
        }
        sb.append('"');
        return sb.toString();
    }
}
