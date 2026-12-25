# GCC 2.95 libgcc, as shipped with SN ProDG. Unlike the game it was not built with -ffast-math, and the small data limit
# differs by file: the division routines keep their 256-byte table in .sdata2, the others use no small data.
LIBS = [
    {
        "lib": "libgcc",
        "mw_version": "ProDG/3.9.3",
        "cflags": ["-O2", "-G256"],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "libgcc/_ashldi3.c"),
            Object(Matching, "libgcc/_ashrdi3.c"),
            Object(Matching, "libgcc/_divdi3.c"),
            Object(Matching, "libgcc/_lshrdi3.c"),
            Object(Matching, "libgcc/_moddi3.c"),
            Object(Matching, "libgcc/_udivdi3.c"),
            Object(Matching, "libgcc/_umoddi3.c"),
        ],
    },
    {
        "lib": "libgcc_startup",
        "mw_version": "ProDG/3.9.3",
        "cflags": ["-O2", "-G0"],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "libgcc/_exit.c"),
            Object(Matching, "libgcc/_pure.c"),
            Object(Matching, "libgcc/_eh.c"),
            Object(Matching, "libgcc/__main.c"),
            Object(Matching, "libgcc/ctor_lists.c"),
        ],
    },
]
