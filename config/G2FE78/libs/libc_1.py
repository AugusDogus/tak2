# newlib 1.8.2 with SN's changes, as in ProDG 3.9.3's libc (stdio input and formatting, stdlib).
LIBS = [
    {
        "lib": "libc_1",
        "mw_version": "ProDG/3.9.3",
        "cflags": ["-O2", "-DMB_CAPABLE", "-I include/newlib", "-I src/libc"],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "libc/sprintf.c"),
            Object(Matching, "libc/sscanf.c"),
            Object(Matching, "libc/vfscanf.c"),
            Object(Matching, "libc/atof.c"),
            Object(Matching, "libc/atoi.c"),
            Object(Matching, "libc/exit.c"),
            Object(Matching, "libc/mbtowc_r.c"),
            Object(Matching, "libc/qsort.c"),
            Object(Matching, "libc/strtod2.c"),
        ],
    },
]
