# RAD Bink, audio and picture transforms. ProDG 3.9.3 at -O2 -G0, without the game's -ffast-math.
LIBS = [
    {
        "lib": "bink_fft",
        "mw_version": "ProDG/3.9.3",
        "cflags": ["-O2", "-G0"],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "bink/src/sdk/fft.c"),
            Object(Matching, "bink/src/sdk/dct.c"),
        ],
    },
]
