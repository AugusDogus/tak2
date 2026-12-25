# newlib 1.8.2 as shipped with SN ProDG: strtoul, the string functions and SN's vfprintf.
LIBS = [
    {
        "lib": "libc_2",
        "mw_version": "ProDG/3.9.3",
        "cflags": ["-O2", "-fno-common"],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "libc/strtoul.c"),
            Object(Matching, "libc/memcmp.c"),
            Object(Matching, "libc/memcpy.c"),
            Object(Matching, "libc/memmove.c"),
            Object(Matching, "libc/memset.c"),
            Object(Matching, "libc/strcasecmp.c"),
            Object(Matching, "libc/strcat.c"),
            Object(Matching, "libc/strcmp.c"),
            Object(Matching, "libc/strcpy.c"),
            Object(Matching, "libc/strlen.c"),
            Object(Matching, "libc/strncasecmp.c"),
            Object(Matching, "libc/strncat.c"),
            Object(Matching, "libc/strncpy.c"),
            Object(Matching, "libc/strstr.c"),
            Object(Matching, "libc/vfprintf.c"),
        ],
    },
]
