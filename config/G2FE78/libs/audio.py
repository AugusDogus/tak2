# Dolphin SDK, audio: AI, AR, MIX and DSP. mwcceppc GC/1.2.5n; flags from the retail SDK build (see docs/libraries.md).
cflags_sdk = [
    "-O4,p", "-inline auto", "-char unsigned", "-nodefaults", "-proc gekko", "-fp hard", "-Cpp_exceptions off",
    "-enum int", "-warn pragmas", "-requireprotos", '-pragma "cats off"', "-D__GEKKO__", "-DSDK_REVISION=1", "-DRELEASE",
    "-I-", "-i include/sdk", "-i include/sdk/libc", "-ir src/dolphin",
]
LIBS = [
    {
        "lib": "dolphin_audio",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/ai/ai.c"),
            Object(Matching, "dolphin/ar/ar.c"),
            Object(Matching, "dolphin/ar/arq.c"),
            Object(Matching, "dolphin/mix/mix.c"),
            Object(Matching, "dolphin/dsp/dsp.c"),
            Object(Matching, "dolphin/dsp/dsp_debug.c"),
            Object(Matching, "dolphin/dsp/dsp_task.c"),
        ],
    },
]
