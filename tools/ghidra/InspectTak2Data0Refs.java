import java.util.LinkedHashMap;
import java.util.Map;

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.symbol.Reference;

public class InspectTak2Data0Refs extends GhidraScript {
    @Override
    public void run() throws Exception {
        Address start = toAddr(0x80344A60L);
        Address end = toAddr(0x80344B20L);
        Map<String, Integer> seen = new LinkedHashMap<>();

        println("Scanning references into " + start + ".." + end);
        for (long value = 0x80344A60L; value < 0x80344B20L; value += 4) {
            Address address = toAddr(value);
            Reference[] refs = getReferencesTo(address);
            if (refs.length == 0) {
                continue;
            }
            println("\n" + address + " refs=" + refs.length);
            for (Reference ref : refs) {
                println("  " + ref.getFromAddress() + " " + ref.getReferenceType());
                String key = ref.getFromAddress().toString();
                if (!seen.containsKey(key)) {
                    seen.put(key, 1);
                }
            }
        }

        println("\nUnique ref sites: " + seen.size());
        for (String key : seen.keySet()) {
            println("  " + key);
        }
    }
}
