# Dolphin SDK, DVD library after dvd.c. mwcceppc GC/1.2.5n; like the rest of the SDK, but with signed chars.
cflags_dvd = [
    "-O4,p", "-inline auto", "-char signed", "-nodefaults", "-proc gekko", "-fp hard", "-Cpp_exceptions off",
    "-enum int", "-warn pragmas", "-requireprotos", '-pragma "cats off"', "-D__GEKKO__", "-DSDK_REVISION=1", "-DRELEASE",
    "-I-", "-i include/sdk", "-i include/sdk/libc", "-ir src/dolphin",
]
LIBS = [
    {
        "lib": "dolphin_dvd_2",
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_dvd,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "dolphin/dvd/dvdqueue.c"),
            Object(Matching, "dolphin/dvd/dvderror.c"),
            Object(Matching, "dolphin/dvd/dvdidutils.c"),
            Object(Matching, "dolphin/dvd/dvdFatal.c"),
            Object(Matching, "dolphin/dvd/fstload.c"),
            Object(Matching, "dolphin/dvd/dvdlow.c"),
        ],
    },
]
