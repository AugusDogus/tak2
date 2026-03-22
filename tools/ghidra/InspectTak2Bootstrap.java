import java.util.ArrayList;
import java.util.List;

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Data;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.Symbol;
import ghidra.util.task.ConsoleTaskMonitor;

public class InspectTak2Bootstrap extends GhidraScript {
    private static final long[] TARGETS = new long[] {
        0x80003100L,
        0x80003108L,
        0x80003110L,
        0x8000315CL,
        0x80003160L,
        0x80344A60L,
        0x80344AE0L,
        0x80405B40L,
        0x8040644CL,
    };

    private Address addr(long value) {
        return toAddr(value);
    }

    private void printBlock(Address address) {
        MemoryBlock block = currentProgram.getMemory().getBlock(address);
        if (block == null) {
            println("  block: <none>");
            return;
        }
        println("  block: " + block.getName() + " range=" + block.getStart() + ".." + block.getEnd());
    }

    private void printSymbols(Address address) {
        List<Symbol> symbols = new ArrayList<>();
        for (Symbol symbol : currentProgram.getSymbolTable().getSymbols(address)) {
            symbols.add(symbol);
        }
        if (symbols.isEmpty()) {
            println("  symbol: <none>");
            return;
        }
        for (Symbol symbol : symbols) {
            println("  symbol: " + symbol.getName() + " type=" + symbol.getSymbolType());
        }
    }

    private void printFunction(Address address) {
        Function function = getFunctionContaining(address);
        if (function == null) {
            function = getFunctionAt(address);
        }
        if (function == null) {
            println("  function: <none>");
            return;
        }
        println("  function: " + function.getName() + " entry=" + function.getEntryPoint());
    }

    private void printInstruction(Address address) {
        Instruction instruction = getInstructionAt(address);
        if (instruction == null) {
            instruction = getInstructionContaining(address);
        }
        if (instruction == null) {
            println("  instruction: <none>");
            return;
        }
        println("  instruction: " + instruction.getAddress() + " " + instruction);
        for (int i = 0; i < instruction.getNumOperands(); i++) {
            Reference[] refs = instruction.getOperandReferences(i);
            for (Reference ref : refs) {
                println("    operand_ref[" + i + "]: " + ref.getFromAddress() + " -> " + ref.getToAddress() + " " + ref.getReferenceType());
            }
        }
    }

    private void printRefsTo(Address address, int limit) {
        Reference[] refs = getReferencesTo(address);
        println("  refs_to: " + refs.length);
        for (int i = 0; i < refs.length && i < limit; i++) {
            println("    " + refs[i].getFromAddress() + " " + refs[i].getReferenceType());
        }
    }

    private void printData(Address address) {
        Data data = getDataContaining(address);
        if (data == null) {
            data = getDataAt(address);
        }
        if (data == null) {
            println("  data: <none>");
            return;
        }
        println("  data: " + data.getAddress() + " " + data.getDataType().getName() + " len=" + data.getLength());
    }

    private void printWords(Address address, int count) throws Exception {
        for (int i = 0; i < count; i++) {
            Address here = address.add(i * 4L);
            try {
                int value = currentProgram.getMemory().getInt(here);
                long unsigned = value & 0xffffffffL;
                println(String.format("  %s %08X", here, unsigned));
            }
            catch (Exception e) {
                println("  " + here + " <unreadable>");
            }
        }
    }

    private void decompileStart() throws Exception {
        Function function = getFunctionAt(addr(0x80003100L));
        if (function == null) {
            println("No function at 0x80003100 to decompile.");
            return;
        }
        DecompInterface iface = new DecompInterface();
        iface.openProgram(currentProgram);
        DecompileResults results = iface.decompileFunction(function, 60, new ConsoleTaskMonitor());
        println("\n=== DECOMPILE __start ===");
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
        println("Program: " + currentProgram.getName());
        println("Image base: " + currentProgram.getImageBase());
        println("Language: " + currentProgram.getLanguageID());

        for (long target : TARGETS) {
            Address address = addr(target);
            println("\n=== ADDRESS " + address + " ===");
            printBlock(address);
            printSymbols(address);
            printFunction(address);
            printInstruction(address);
            printData(address);
            printRefsTo(address, 12);
            if (target == 0x80344A60L || target == 0x80344AE0L || target == 0x80405B40L) {
                println("  raw words:");
                printWords(address, 16);
            }
        }

        decompileStart();
    }
}
