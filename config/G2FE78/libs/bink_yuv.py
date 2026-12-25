# Bink (RAD Game Tools), YUV blitters. ProDG 3.9.3 at -O2, without the game's -ffast-math.
LIBS = [
    {
        "lib": "bink_yuv",
        "mw_version": "ProDG/3.9.3",
        "cflags": ["-O2", "-G0"],
        "progress_category": "sdk",
        "objects": [
            Object(Matching, "bink/src/sdk/decode/yuv.cpp"),
        ],
    },
]
