# SN Systems libsn (version 59): start-up code, debugger stub and access to files on the host. The hand-written parts are
# assembly; the C parts were compiled without small data (see docs/libraries.md).
cflags_libsn = ["-O2", "-G 0", "-fno-common"]
asflags_libsn = [*config.asflags, "-I src"]
LIBS = [
    {
        "lib": "libsn",
        "mw_version": "ProDG/3.9.3",
        "cflags": cflags_libsn,
        "asflags": asflags_libsn,
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "libsn/crt0.s"),
            Object(Matching, "libsn/ppcdown.s"),
            Object(Matching, "libsn/fileserver.s"),
            Object(Matching, "libsn/proview.s"),
            Object(Matching, "libsn/tealeaf.s"),
            Object(Matching, "libsn/FSasync.c"),
            Object(Matching, "libsn/sndvd.c"),
            Object(Matching, "libsn/dummy.c"),
            Object(Matching, "libsn/malloc.c", cflags=["-O2", "-fno-common"]),  # its hooks are small data
            Object(Matching, "libsn/builtin-delete.c"),
            Object(Matching, "libsn/tors.c"),
        ],
    },
    {
        "lib": "libsn_commons",  # what SN's linker did with the common variables of the game
        "mw_version": "ProDG/3.9.3",
        "cflags": cflags_prodg,
        "progress_category": "game",
        "objects": [Object(Matching, "libsn/commons.cpp")],
    },
]
