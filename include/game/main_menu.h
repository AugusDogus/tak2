#ifndef GAME_MAIN_MENU_H
#define GAME_MAIN_MENU_H

#include "game/menu.h"

// The screens of the main menu, the ids of their entries and the tables behind them. The classes are in game/menu_screens.h.
#ifndef TAK2_HOST

// Values of CGameMgr::menuScreen.
enum MainMenuScreen {
    kScreenMain = 0,
    kScreenExtras = 1,              // or, on the way to a Dinky game, the number of players
    kScreenPreviews = 2,
    kScreenStory = 3,               // first of the 8 pages with the cutscenes of Tak 2
    kScreenOtherCutscenes = 0xB,    // first of the 2 pages with the other cutscenes
    kScreenArtAndMusic = 0xD
};

// Ids of the entries, the argument of MainMenu::Choose.
enum MainMenuCommand {
    kNewAdventure = 0x100,
    kLoadGame = 0x101,
    kOptions = 0x10D,
    kStartNextLevel = 0x110,
    kPreviewHomeVideo = 0x122,
    kPreviewAvatar = 0x123,
    kPreviewFairlyOddParents = 0x124,
    kPreviewJimmyNeutron = 0x125,
    kPreviewSpongeBobMovie = 0x126,
    kExtras = 0x12D,
    kConceptArt = 0x12E,
    kIntroMovie = 0x130,
    kCredits = 0x135,
    kMagazineDemo = 0x151,
    kQuit = 0x152,
    kOnePlayerGame = 0x15B,
    kTwoPlayerGame = 0x15C,
    kDinkyGames = 0x15D,
    kPreviews = 0x170,
    kStory = 0x171,
    kOtherCutscenes = 0x172,
    kArtAndMusic = 0x173,
    kMoreGoodies = 0x174,           // next page of the story
    kStoryMovie = 0x175,
    kOtherMovie = 0x176,
    kPlayMusic = 0x177,
    kPlaySounds1 = 0x178,
    kPlaySounds2 = 0x179,
    kLockedFeature = 0x17A,
    kSuitPictures = 0x17B,
    kStartLevel1 = 0x223,
    kStartLevel2 = 0x224,
    kSpotMovie = 0x225,
    kStartLevel0 = 0x226
};

// A piece of music or a sound of the "Art and Music" screen.
struct SoundTest {
    const char* title;
    const char* sound;
};

enum { kNumMusicTests = 33, kNumSoundTests1 = 7, kNumSoundTests2 = 6 };

extern "C" {
extern SoundTest kMusicTests[kNumMusicTests];      // "Tak 2 Music"
extern SoundTest kSoundTests1[kNumSoundTests1];     // "Tak 2 Sound Effects 1"
extern SoundTest kSoundTests2[kNumSoundTests2];     // "Tak 2 Sound Effects 2"
}

#endif
#endif
