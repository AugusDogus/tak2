from ghidra.program.model.address import Address
from ghidra.util.task import ConsoleTaskMonitor
from ghidra.app.decompiler import DecompInterface
from jarray import zeros


TARGET_ADDRESSES = [
    0x80003100,  # __start
    0x80003108,  # _SDA2_BASE_ setup
    0x80003110,  # _SDA_BASE_ setup
    0x8000315C,  # suspicious hi relocation
    0x80003160,  # suspicious lo relocation
    0x80344A60,  # first early readonly block
    0x80344AE0,  # second early readonly block
    0x80405B40,  # sbss start used by startup clear
    0x8040644C,  # sbss end / stack boundary candidate
]


def a(value):
    return toAddr(value)


def words_at(address, count):
    memory = currentProgram.getMemory()
    out = []
    for i in range(count):
        try:
            out.append(memory.getInt(address.add(i * 4)) & 0xFFFFFFFF)
        except:
            out.append(None)
    return out


def print_symbols(address):
    symbols = currentProgram.getSymbolTable().getSymbols(address)
    printed = False
    for symbol in symbols:
        print("  symbol:", symbol.getName(), "type=", symbol.getSymbolType(), "global=", symbol.isGlobal())
        printed = True
    if not printed:
        print("  symbol: <none>")


def print_block(address):
    block = currentProgram.getMemory().getBlock(address)
    if block is None:
        print("  block: <none>")
        return
    print(
        "  block:",
        block.getName(),
        "range=%s..%s" % (block.getStart(), block.getEnd()),
        "read=%s write=%s execute=%s"
        % (block.isRead(), block.isWrite(), block.isExecute()),
    )


def print_function(address):
    function = getFunctionContaining(address)
    if function is None:
        function = getFunctionAt(address)
    if function is None:
        print("  function: <none>")
        return
    print(
        "  function:",
        function.getName(),
        "entry=%s" % function.getEntryPoint(),
        "body=%s" % function.getBody(),
    )


def print_instruction(address):
    inst = getInstructionAt(address)
    if inst is None:
        inst = getInstructionContaining(address)
    if inst is None:
        print("  instruction: <none>")
        return
    print("  instruction:", inst.getAddress(), inst)
    for op_index in range(inst.getNumOperands()):
        refs = inst.getOperandReferences(op_index)
        for ref in refs:
            print(
                "    operand_ref[%d]:" % op_index,
                ref.getFromAddress(),
                "->",
                ref.getToAddress(),
                ref.getReferenceType(),
            )


def print_references_to(address, limit):
    refs = list(getReferencesTo(address))
    print("  refs_to:", len(refs))
    for ref in refs[:limit]:
        print("    ", ref.getFromAddress(), ref.getReferenceType())


def print_words(address, count):
    items = words_at(address, count)
    for idx, word in enumerate(items):
        here = address.add(idx * 4)
        if word is None:
            print("  %s <unreadable>" % here)
        else:
            print("  %s %08X" % (here, word))


def decompile_start():
    function = getFunctionAt(a(0x80003100))
    if function is None:
        print("No function at __start to decompile.")
        return
    interface = DecompInterface()
    interface.openProgram(currentProgram)
    result = interface.decompileFunction(function, 60, ConsoleTaskMonitor())
    print("\n=== DECOMPILE __start ===")
    if result is None or not result.decompileCompleted():
        print("  decompile failed")
        interface.dispose()
        return
    print(result.getDecompiledFunction().getC())
    interface.dispose()


print("Program:", currentProgram.getName())
print("Image base:", currentProgram.getImageBase())
print("Language:", currentProgram.getLanguageID())

for value in TARGET_ADDRESSES:
    address = a(value)
    print("\n=== ADDRESS %s ===" % address)
    print_block(address)
    print_symbols(address)
    print_function(address)
    print_instruction(address)
    print_references_to(address, 12)
    if value in (0x80344A60, 0x80344AE0, 0x80405B40):
        print("  raw words:")
        print_words(address, 16)

decompile_start()
