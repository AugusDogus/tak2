import java.util.LinkedHashSet;
import java.util.Set;

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Reference;
import ghidra.util.task.ConsoleTaskMonitor;

public class InspectTak2Tables extends GhidraScript {
    private Address addr(long value) {
        return toAddr(value);
    }

    private void decompileFunction(Function function) throws Exception {
        DecompInterface iface = new DecompInterface();
        iface.openProgram(currentProgram);
        DecompileResults results = iface.decompileFunction(function, 60, new ConsoleTaskMonitor());
        println("\n=== FUNCTION " + function.getName() + " @ " + function.getEntryPoint() + " ===");
        if (results == null || !results.decompileCompleted()) {
            println("  decompile failed");
            iface.dispose();
            return;
        }
        println(results.getDecompiledFunction().getC());
        iface.dispose();
    }

    @Override
    public void run() throws Exception {
        long[] targets = new long[] { 0x80344A60L, 0x80344AE0L };
        Set<Function> functions = new LinkedHashSet<>();

        for (long target : targets) {
            Address address = addr(target);
            println("\n=== REFS TO " + address + " ===");
            for (Reference ref : getReferencesTo(address)) {
                println(ref.getFromAddress() + " " + ref.getReferenceType());
                Function function = getFunctionContaining(ref.getFromAddress());
                if (function != null) {
                    functions.add(function);
                }
            }
        }

        for (Function function : functions) {
            decompileFunction(function);
        }
    }
}
