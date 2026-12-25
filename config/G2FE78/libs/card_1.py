# Dolphin SDK, memory card files up to CARDFormat. mwcceppc GC/1.2.5n; flags from the retail SDK build (see docs/libraries.md).
cflags_sdk = [
    "-O4,p", "-inline auto", "-char unsigned", "-nodefaults", "-proc gekko", "-fp hard", "-Cpp_exceptions off",
    "-enum int", "-warn pragmas", "-requireprotos", '-pragma "cats off"', "-D__GEKKO__", "-DSDK_REVISION=1", "-DRELEASE",
    "-I-", "-i include/sdk", "-i include/sdk/libc", "-ir src/dolphin",
]
LIBS = [
    {
        "lib": "dolphin_card_1",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/card/CARDBios.c"),
            Object(Matching, "dolphin/card/CARDBlock.c"),
            Object(Matching, "dolphin/card/CARDDir.c"),
            Object(Matching, "dolphin/card/CARDCheck.c"),
            Object(Matching, "dolphin/card/CARDMount.c"),
            Object(Matching, "dolphin/card/CARDFormat.c"),
        ],
    },
]
