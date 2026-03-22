import java.util.LinkedHashSet;
import java.util.Set;

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Reference;
import ghidra.util.task.ConsoleTaskMonitor;

public class InspectTak2RuntimeCallers extends GhidraScript {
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
        Address target = toAddr(0x8030c83cL);
        Function function = getFunctionAt(target);
        println("Target function: " + function);

        Set<Function> callers = new LinkedHashSet<>();
        for (Reference ref : getReferencesTo(target)) {
            println("xref: " + ref.getFromAddress() + " " + ref.getReferenceType());
            Function caller = getFunctionContaining(ref.getFromAddress());
            if (caller != null) {
                callers.add(caller);
            }
        }

        if (function != null) {
            decompileFunction(function);
        }
        for (Function caller : callers) {
            decompileFunction(caller);
        }
    }
}
