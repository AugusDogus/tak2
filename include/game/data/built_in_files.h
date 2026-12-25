#ifndef GAME_BUILT_IN_FILES_H
#define GAME_BUILT_IN_FILES_H
// The files that are part of the program: the font of the first messages, and the pictures of the save file.
#include "game/text.h"

// A CompressedBlock with its data.
struct PackedKaravanDatabase {
    char magic[4];
    S32 size;
    S32 packedSize;
    S32 checksum;
    S32 packedChecksum;
    U8 data[0x4C6F];
};

// Banner and icon of the save file. MemoryCard reads the head as BannerFile and copies the rest into the CardHeader.
struct SaveBannerFile {
    enum { kBannerWidth = 96, kBannerHeight = 32, kIconSize = 32 };

    U8 format;                      // 1: 8 bits per pixel with a palette
    U8 unk_01;
    U8 bounce;
    U8 iconSpeeds[8];               // 0: no more icons
    U8 unk_0B[0x15];
    char title[0x20];               // the two lines on the memory card screen of the console
    char comment[0x20];
    U8 banner[kBannerWidth * kBannerHeight];        // in tiles of 8 x 4 pixels
    U16 bannerPalette[256];                         // RGB5A3
    U8 icon[kIconSize * kIconSize];
    U16 iconPalette[256];
};
SIZE_CHECK(SaveBannerFile, 0x1460);

extern "C" {
extern PackedKaravanDatabase kKaravanDatabase;      // fonts\Karavan.dbl
extern FontFile kKaravanFont;                       // fonts\Karavan.fnt
extern SaveBannerFile kSaveIcon;                    // jjgcn.ico
}

#endif
