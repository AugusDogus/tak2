# A small XML reader of unknown origin (see src/xml/xml.c). ProDG, the game's flags; -fno-builtin
# because GCC's own memset would mark the call as variadic (crclr), which retail does not.
LIBS = [
    {
        "lib": "xml",
        "mw_version": "ProDG/3.9.3",
        "cflags": [*cflags_prodg, "-fno-builtin"],
        "progress_category": "game",
        "objects": [
            Object(Matching, "xml/xml.c"),
        ],
    },
]
