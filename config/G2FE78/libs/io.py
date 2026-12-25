# Dolphin SDK, input and output: video, serial, expansion and controllers. Flags as in dolphin_base.py; EXIBios.c is -O3,p.
cflags_sdk = [
    "-O4,p", "-inline auto", "-char unsigned", "-nodefaults", "-proc gekko", "-fp hard", "-Cpp_exceptions off",
    "-enum int", "-warn pragmas", "-requireprotos", '-pragma "cats off"', "-D__GEKKO__", "-DSDK_REVISION=1", "-DRELEASE",
    "-I-", "-i include/sdk", "-i include/sdk/libc", "-ir src/dolphin",
]
LIBS = [
    {
        "lib": "io",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/vi/vi.c"),
            Object(Matching, "dolphin/si/SIBios.c"),
            Object(Matching, "dolphin/si/SISamplingRate.c"),
            Object(Matching, "dolphin/exi/EXIBios.c", cflags=["-O3,p" if flag == "-O4,p" else flag for flag in cflags_sdk]),
            Object(Matching, "dolphin/exi/EXIUart.c"),
            Object(Matching, "dolphin/pad/Pad.c"),
        ],
    },
]
