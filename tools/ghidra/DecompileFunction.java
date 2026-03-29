import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Parameter;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.Symbol;
import ghidra.util.task.ConsoleTaskMonitor;

/**
 * Headless decompilation helper: decompiles functions at given addresses
 * and prints Ghidra pseudocode + metadata to stdout.
 *
 * Usage (via analyzeHeadless -postScript):
 *   -postScript DecompileFunction.java 0x801816FC 0x80181AE4 ...
 *
 * If no addresses are given, reads from environment variable DECOMPILE_ADDRS
 * (comma-separated hex addresses).
 */
public class DecompileFunction extends GhidraScript {

    private Address addr(long value) {
        return toAddr(value);
    }

    private void decompileAddress(long addrValue) throws Exception {
        Address address = addr(addrValue);
        println("=== 0x" + Long.toHexString(addrValue).toUpperCase() + " ===");

        Function function = getFunctionAt(address);
        if (function == null) {
            function = getFunctionContaining(address);
        }
        if (function == null) {
            println("NO_FUNCTION");
            return;
        }

        println("NAME: " + function.getName());
        println("ENTRY: " + function.getEntryPoint());

        // Print parameters
        Parameter[] params = function.getParameters();
        StringBuilder paramStr = new StringBuilder("PARAMS:");
        for (Parameter p : params) {
            paramStr.append(" ").append(p.getDataType().getName()).append(" ").append(p.getName());
        }
        println(paramStr.toString());

        // Print return type
        println("RET: " + function.getReturnDataType().getName());

        // Print calling convention
        println("CC: " + function.getCallingConventionName());

        // Print symbols at this address
        for (Symbol sym : currentProgram.getSymbolTable().getSymbols(address)) {
            println("SYM: " + sym.getName() + " type=" + sym.getSymbolType());
        }

        // Print references TO this function
        Reference[] refs = getReferencesTo(address);
        if (refs.length > 0) {
            println("REFS_TO: " + refs.length);
            int show = Math.min(refs.length, 10);
            for (int i = 0; i < show; i++) {
                println("  FROM: " + refs[i].getFromAddress());
            }
        }

        // Decompile
        DecompInterface iface = new DecompInterface();
        iface.openProgram(currentProgram);
        DecompileResults results = iface.decompileFunction(function, 120, new ConsoleTaskMonitor());

        if (results == null || !results.decompileCompleted()) {
            println("DECOMP: FAILED");
            iface.dispose();
            return;
        }

        println("--- C PSEUDOCODE ---");
        println(results.getDecompiledFunction().getC());
        println("--- END ---");

        iface.dispose();
    }

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();

        if (args != null && args.length > 0) {
            for (String arg : args) {
                try {
                    long addr = Long.decode(arg);
                    decompileAddress(addr);
                } catch (NumberFormatException e) {
                    println("SKIP invalid address: " + arg);
                }
            }
        } else {
            // Fallback: read from env var
            String envAddrs = System.getenv("DECOMPILE_ADDRS");
            if (envAddrs != null && !envAddrs.isEmpty()) {
                for (String s : envAddrs.split(",")) {
                    try {
                        long addr = Long.decode(s.trim());
                        decompileAddress(addr);
                    } catch (NumberFormatException e) {
                        println("SKIP invalid address: " + s.trim());
                    }
                }
            } else {
                println("Usage: -postScript DecompileFunction.java 0x801816FC 0x80181AE4 ...");
                println("Or set DECOMPILE_ADDRS env var (comma-separated hex addresses)");
            }
        }
    }
}
