# newlib 1.8.2 with SN's changes, as in ProDG 3.9.3's libc (integer printf core, strtol).
LIBS = [
    {
        "lib": "libc_3",
        "mw_version": "ProDG/3.9.3",
        "cflags": ["-O2"],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "libc/vfiprintf.c"),
            Object(Matching, "libc/strtol.c"),
        ],
    },
]
