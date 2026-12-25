# Dolphin SDK: display lists (gd), matrices, debugger stubs. mwcceppc GC/1.2.5n; flags from the retail SDK build (see docs/libraries.md).
cflags_sdk = [
    "-O4,p", "-inline auto", "-char unsigned", "-nodefaults", "-proc gekko", "-fp hard", "-Cpp_exceptions off",
    "-enum int", "-warn pragmas", "-requireprotos", '-pragma "cats off"', "-D__GEKKO__", "-DSDK_REVISION=1", "-DRELEASE",
    "-I-", "-i include/sdk", "-i include/sdk/libc", "-ir src/dolphin",
]
LIBS = [
    {
        "lib": "gd",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/db/db.c"),
            Object(Matching, "dolphin/amcstubs/AmcExi2Stubs.c"),
            Object(Matching, "dolphin/OdemuExi2/DebuggerDriver.c", extra_cflags=["-inline deferred"]),
            Object(Matching, "dolphin/mtx/mtx.c", extra_cflags=["-char signed"]),
            Object(Matching, "dolphin/mtx/mtx44.c", extra_cflags=["-char signed"]),
            Object(Matching, "dolphin/mtx/vec.c"),
            Object(Matching, "dolphin/gd/GDBase.c"),
            Object(Matching, "dolphin/gd/GDGeometry.c"),
            Object(Matching, "dolphin/gd/GDTev.c"),
            Object(Matching, "dolphin/gd/GDTexture.c"),
            Object(Matching, "dolphin/gd/GDTransform.c"),
        ],
    },
]
