# Dolphin SDK, DVD file system and command layer. Flags as in dolphin_base.py, except signed char for dvd.
cflags_sdk = [
    "-O4,p", "-inline auto", "-char signed", "-nodefaults", "-proc gekko", "-fp hard", "-Cpp_exceptions off",
    "-enum int", "-warn pragmas", "-requireprotos", '-pragma "cats off"', "-D__GEKKO__", "-DSDK_REVISION=1", "-DRELEASE",
    "-I-", "-i include/sdk", "-i include/sdk/libc", "-ir src/dolphin",
]
LIBS = [
    {
        "lib": "dolphin_dvd_1",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_sdk,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/dvd/dvdfs.c"),
            Object(Matching, "dolphin/dvd/dvd.c"),
        ],
    },
]
