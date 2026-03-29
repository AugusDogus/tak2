import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Reference;
import ghidra.util.task.ConsoleTaskMonitor;

public class InspectTak2CollisionShapes extends GhidraScript {
    private static final long[] FUNCTIONS = new long[] {
        0x801816FCL,
        0x80181914L,
        0x80181AE4L,
        0x80181CFCL,
        0x80181E00L,
        0x80181E7CL,
        0x80181F2CL,
        0x80182028L,
        0x801820DCL,
        0x80044C00L,
        0x80045214L,
        0x80045F9CL,
        0x800461A0L,
        0x8003CB08L,
        0x8003CA9CL,
        0x8003D670L,
        0x8003D7D8L,
        0x8003DCC8L,
        0x8003DD84L,
        0x80043BDCL,
        0x80043D10L,
        0x8004F378L,
        0x80053360L,
        0x80064BF0L,
        0x80064770L,
        0x8004A0D8L,
        0x8004A4E4L,
        0x8005F980L,
    };

    private static final long[] DATA_TARGETS = new long[] {
        0x8034B930L,
        0x8034B934L,
        0x8034F1DCL,
        0x8034F1E0L,
        0x8034F1E8L,
        0x8034F1F0L,
        0x80373530L,
        0x80373580L,
        0x8037FC10L,
    };

    private void dumpData(long value) throws Exception {
        Address address = toAddr(value);
        println("\n=== DATA " + address + " ===");
        Data data = getDataAt(address);
        if (data == null) {
            data = getDataContaining(address);
        }
        if (data != null) {
            println("data: " + data);
            println("type: " + data.getDataType().getName() + " len=" + data.getLength());
        } else {
            println("data: <none>");
        }
        for (int i = 0; i < 20; i++) {
            Address here = address.add(i * 4L);
            try {
                int word = currentProgram.getMemory().getInt(here);
                println(String.format("%s %08X", here, word & 0xffffffffL));
            } catch (Exception e) {
                println(here + " <unreadable>");
                break;
            }
        }
    }

    private void decompileFunction(long value) throws Exception {
        Address address = toAddr(value);
        Function function = getFunctionAt(address);
        println("\n=== FUNCTION " + address + " ===");
        if (function == null) {
            println("function: <none>");
            return;
        }
        println("name: " + function.getName());
        println("entry: " + function.getEntryPoint());
        Reference[] refs = getReferencesTo(address);
        println("refs_to: " + refs.length);
        for (int i = 0; i < refs.length && i < 12; i++) {
            println("  " + refs[i].getFromAddress() + " " + refs[i].getReferenceType());
        }

        DecompInterface iface = new DecompInterface();
        iface.openProgram(currentProgram);
        DecompileResults results = iface.decompileFunction(function, 60, new ConsoleTaskMonitor());
        if (results == null || !results.decompileCompleted()) {
            println("decompile failed");
            iface.dispose();
            return;
        }
        println(results.getDecompiledFunction().getC());
        iface.dispose();
    }

    @Override
    public void run() throws Exception {
        println("Program: " + currentProgram.getName());
        for (long dataTarget : DATA_TARGETS) {
            dumpData(dataTarget);
        }
        for (long functionTarget : FUNCTIONS) {
            decompileFunction(functionTarget);
        }
    }
}
