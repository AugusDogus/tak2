# RAD Bink, bundle and bit plane decoding. ProDG 3.9.3 like the game, but with all constants in .rodata (-G0) and
# without -ffast-math.
LIBS = [
    {
        "lib": "bink_expand",
        "mw_version": "ProDG/3.9.3",
        "cflags": ["-O2", "-G0", "-I include", "-I include/libc"],
        "progress_category": "game",
        "objects": [
            Object(Matching, "bink/src/sdk/decode/expand.c"),
            Object(Matching, "bink/src/sdk/varbits.c"),
            Object(Matching, "bink/src/sdk/bitplane.c"),
        ],
    },
]
