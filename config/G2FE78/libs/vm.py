# Dolphin SDK, virtual memory library (VM, VMBASE) and the CodeWarrior register save/restore functions it needs.
# A 2.x compiler: GC/2.0, 2.5 and 2.6 give the same code. Flags as for the rest of the SDK.
cflags_vm = [
    "-O4,p", "-inline auto", "-char unsigned", "-nodefaults", "-proc gekko", "-fp hard", "-Cpp_exceptions off",
    "-enum int", "-warn pragmas", "-requireprotos", '-pragma "cats off"', "-D__GEKKO__", "-DSDK_REVISION=1", "-DRELEASE",
    "-I-", "-i include/sdk", "-i include/sdk/libc", "-i src/dolphin/vm", "-i src/dolphin/vmbase",
]
LIBS = [
    {
        "lib": "vm",
        "mw_version": "GC/2.0",
        "cflags": cflags_vm,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/vm/VM.c"),
            Object(Matching, "dolphin/vm/VMPageReplacement.c"),
            Object(Matching, "dolphin/vm/VMMapping.c"),
            Object(Matching, "dolphin/vmbase/VMBase.c"),
            Object(Matching, "Runtime/runtime.c"),
        ],
    },
]
