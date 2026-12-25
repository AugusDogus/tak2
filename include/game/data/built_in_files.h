#ifndef GAME_BUILT_IN_FILES_H
#define GAME_BUILT_IN_FILES_H
// The files that are part of the program: the font of the first messages, and the pictures of the save file. They are game data, so only
// their types are here: the contents come from the owner's main.dol at build time ("extract" in config.yml, build/G2FE78/include/game/data).
#include "game/text.h"

// A CompressedBlock with its data, packed with zlib as Compress__PackBlock does it: the texture of the font Karavan, 256 x 256 with
// 8 bits per pixel and a palette of 256 colours.
struct PackedKaravanDatabase {
    char magic[4];
    S32 size;
    S32 packedSize;
    S32 checksum;
    S32 packedChecksum;
    U8 data[0x4C6F];
};

// Banner ("Tak 2") and icon (the head of Tak) of the save file on the memory card. MemoryCard reads the head as BannerFile and copies the rest into the CardHeader.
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
extern U8 kKaravanDatabase[sizeof(PackedKaravanDatabase)];  // fonts\Karavan.dbl, a PackedKaravanDatabase
extern U8 kKaravanFont[sizeof(FontFile)];                   // fonts\Karavan.fnt, a FontFile; its numbers are little-endian, the loader swaps them
extern U8 kSaveIcon[sizeof(SaveBannerFile)];                // jjgcn.ico, a SaveBannerFile
}

#endif
