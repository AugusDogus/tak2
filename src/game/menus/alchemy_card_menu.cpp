// The alchemy screen of the pause menu: recipe cards that are mixed from three ingredients, and mixing by hand.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/events.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/vtab.h"
#include "game/world.h"

enum {
    kAlchemyCards = 30,
    kIngredients = 3
};

// Items of the avatar that belong to alchemy. The first three are the ingredients 0 to 2; their amounts are what the
// player has.
enum AlchemyItem {
    kItemAnimal = 15,               // bugs
    kItemMineral = 16,              // crystals
    kItemVegetable = 17,            // fruits
    kItemCards0 = 18,               // the flags are the collected cards 0 to 31
    kItemCards32 = 19               // cards from 32 on
};

// AlchemyCard::reward
enum AlchemyReward {
    kRewardOnePlayerGame = 0,       // a Dinky game
    kRewardTwoPlayerGame = 1,
    kRewardBothGames = 2,
    kRewardCharacter = 3,           // for the Dinky games
    kRewardFlag = 4,                // a value in the persistent data
    kRewardFlagWithEvent = 5        // the same, and event 0x10150 with its name
};

// Recipe card.
struct AlchemyCard {
    S32 level;                      // LevelId of the world where the card is, -1: no card, only the recipe
    S32 position;                   // in the menu, -1: not shown
    U16 cost[kIngredients];         // of ingredients 2, 1 and 0
    S32 mixed;                      // 0x10
    S32 found;                      // 0x14
    S32 reward;                     // 0x18, AlchemyReward
    union {
        GP(const char) rewardFlag;  // 0x1C
        S32 rewardId;               // level or row of gDinkyCharacters, level -1: none
    };
    GP(const char) name;            // 0x20
    GP(const char) description;     // 0x24
};
SIZE_CHECK(AlchemyCard, 0x28);

const float kArrowDistance = 70.0f;         // pixels from the chosen ingredient

// TextItem::SetTextStyle with the fifth argument that the callers pass and the function does not use.
struct StyledText : MenuItem {
    VS8(slot1) VS8(slot2)
    virtual void CTextItem__SetTextStyle(float height, float spacing, float justify, float wrapWidth, float unused);
};

// The first member of a union is the one that an initialiser sets.
#define REWARD_ID(id) ((const char*)(id))

extern "C" {
AlchemyCard gAlchemyCards[kAlchemyCards] = {
    { LEVEL_ST1D1, 0, { 17, 6, 22 }, 0, 0, kRewardOnePlayerGame, REWARD_ID(LEVEL_D_FLEA),
      "Flea Flyer - One Player", "Unlock 1 player Flea Flyer Dinky Game" },
    { LEVEL_ST1D1, 0, { 5, 2, 8 }, 0, 0, kRewardFlag, "XMenu_Tak2Opening",
      "View Tak2 Opening Cinematic", "Unlock Tak2 Opening Cinematic in Extras Menu" },
    { LEVEL_ST1N2, 0, { 19, 62, 48 }, 0, 0, kRewardBothGames, REWARD_ID(LEVEL_D_HEAD),
      "Balloon Head Showdown - One and Two Player", "Unlock 1 and 2 player Balloon Head Showdown Dinky Game" },
    { LEVEL_ST1N2, 0, { 23, 9, 4 }, 0, 0, kRewardFlagWithEvent, "UnlockableFeatherColor",
      "Tak's Feather Color", "Unlock Change Tak's Feather Color" },
    { LEVEL_ST1D2, 0, { 37, 1, 8 }, 0, 0, kRewardTwoPlayerGame, REWARD_ID(LEVEL_D_VINE),
      "Vine Climb - Two Player", "Unlock 2 player Vine Climb Dinky Game" },
    { LEVEL_ST1D2, 0, { 5, 2, 2 }, 0, 0, kRewardCharacter, REWARD_ID(CHARACTER_JB),
      "Lok Character for Dinky Games", "Unlock Lok Character for Dinky Games" },
    { LEVEL_ST1N3, 0, { 31, 27, 3 }, 0, 0, kRewardFlagWithEvent, "UnlockableStrongerMagnet",
      "Increased mana magnet", "Unlock increased Mana Magnet" },
    { LEVEL_ARENA, 0, { 8, 13, 68 }, 0, 0, kRewardOnePlayerGame, REWARD_ID(LEVEL_D_ARENA),
      "Gloomleaf Arena - One Player", "Unlock 1 player Gloomleaf Arena Dinky Game" },
    { LEVEL_PLNTRM1A, 0, { 41, 41, 5 }, 0, 0, kRewardTwoPlayerGame, REWARD_ID(LEVEL_D_KRASHKOURSE),
      "Krash Kourse - Two Player", "Unlock 2 player Krash Kourse Dinky Game" },
    { LEVEL_ST1D3, 0, { 6, 16, 6 }, 0, 0, kRewardFlag, "XMenu_Commercials",
      "View Commercials", "Unlock Viewing Commercials in Extras Menu" },
    { LEVEL_ST1N4, 0, { 20, 33, 103 }, 0, 0, kRewardTwoPlayerGame, REWARD_ID(LEVEL_D_PULT),
      "Catapult Chaos - Two Player", "Unlock 2 player Catapult Chaos Dinky Game" },
    { LEVEL_ST1N4, 0, { 7, 17, 14 }, 0, 0, kRewardFlag, "XMenu_Music",
      "Game music", "Unlock game music in Extras Menu" },
    { LEVEL_PLNTRM1A, 0, { 2, 18, 31 }, 0, 0, kRewardFlagWithEvent, "UnlockableParticle",
      "New particle effects", "Unlock new particle effects" },
    { LEVEL_ST1D3, 0, { 81, 105, 1 }, 0, 0, kRewardOnePlayerGame, REWARD_ID(LEVEL_D_KUALIFIER),
      "Barrel Blitz - One Player", "Unlock 1 player Barrel Blitz Dinky Game" },
    { LEVEL_PLNTRM1B, 0, { 50, 71, 18 }, 0, 0, kRewardTwoPlayerGame, REWARD_ID(LEVEL_D_SKEE),
      "Chuckin\x92 Chickens - One and Two Player", "Unlock 1 and 2 player Chuckin\x92 Chickens Dinky Game" },
    { LEVEL_PLNTRM1B, 0, { 36, 55, 4 }, 0, 0, kRewardFlag, "XMenu_SFX1",
      "Sound Effects Set 1", "Unlock Sound Effects 1 in Extras Menu" },
    { LEVEL_ANMLTMPL, 0, { 142, 43, 83 }, 0, 0, kRewardTwoPlayerGame, REWARD_ID(LEVEL_D_DART),
      "Dart Tomb Dodgem - Two Player", "Unlock 2 player Dart Tomb Dodgem Dinky Game" },
    { LEVEL_ANMLTMPL, 0, { 38, 19, 16 }, 0, 0, kRewardCharacter, REWARD_ID(CHARACTER_DAVE2),
      "JB Character for Dinky Games", "Unlock JB Character for Dinky Games" },
    { LEVEL_ANMLTMPL, 0, { 17, 4, 11 }, 0, 0, kRewardFlag, "XMenu_TakSuitPics",
      "Pictures of the Tak suit", "Unlock Pictures of the Tak suit in Extras Menu" },
    { LEVEL_ST2RAA, 0, { 179, 61, 131 }, 0, 0, kRewardOnePlayerGame, REWARD_ID(LEVEL_D_GLIDE),
      "Glide Ride - One Player", "Unlock 1 player Glide Ride Dinky Game" },
    { LEVEL_ST2RAA, 0, { 0, 13, 44 }, 0, 0, kRewardCharacter, REWARD_ID(CHARACTER_FLORA),
      "Fauna Character for Dinky Games", "Unlock Fauna Character for Dinky Games" },
    { LEVEL_ST2RAB, 0, { 203, 17, 202 }, 0, 0, kRewardTwoPlayerGame, REWARD_ID(LEVEL_D_TENNIS),
      "Chicken Tennis - Two Player", "Unlock 2 player Chicken Tennis Dinky Game" },
    { LEVEL_ST2RAB, 0, { 51, 37, 30 }, 0, 0, kRewardFlag, "XMenu_ConceptArt",
      "View Concept Art", "Unlock Viewing Concept Art in Extras Menu" },
    { LEVEL_ANMLPZZL, 0, { 149, 62, 281 }, 0, 0, kRewardBothGames, REWARD_ID(LEVEL_D_FROGGER),
      "Frog Derby - One and Two Player", "Unlock 1 and 2 player Frog Derby Dinky Game" },
    { LEVEL_ANMLPZZL, 0, { 35, 171, 55 }, 0, 0, kRewardCharacter, REWARD_ID(CHARACTER_FAUNA),
      "Dead Juju Character for Dinky Games", "Unlock Dead Juju Character for Dinky Games" },
    { LEVEL_ANMLPZZL, 0, { 88, 21, 30 }, 0, 0, kRewardFlag, "XMenu_Tak1GameCinematic",
      "View Tak1 Game Cinematic", "Unlock Tak1 Game Cinematic in Extras Menu" },
    { -1, 0, { 204, 127, 233 }, 0, 0, kRewardBothGames, REWARD_ID(LEVEL_D_SNOWTRICK),
      "Snowboard Air Time - One and Two Player", "Unlock 1 and 2 player Snowboard Air Time Dinky Game" },
    { -1, 0, { 30, 47, 7 }, 0, 0, kRewardFlag, "XMenu_SFX2",
      "Sound Effects Set 2", "Unlock Sound Effects 2 in Extras Menu" },
    { -1, 0, { 52, 29, 18 }, 0, 0, kRewardFlag, "XMenu_Tak1Intro",
      "View Tak1 Opening Cinematic", "Unlock Tak1 Opening Cinematic in Extras Menu" },
    { -1, 0, { 2, 363, 99 }, 0, 0, kRewardCharacter, REWARD_ID(CHARACTER_DEADJUJU),
      "Tlaloc Character for Dinky Games", "Unlock Tlaloc Character for Dinky Games" },
};
}

static inline AvatarInventory* Items(CAvatar* player) { return player->inventory; }

static inline int HasItem(AvatarInventory* inventory, int item, U32 flags)
{
    int has = 0;
    if (inventory->slots[item].amount > 0.0f && (!flags || (inventory->slots[item].flags & flags))) has = 1;
    return has;
}

// Setup needs this many inline functions around the texture databases, and one around SetText, to be compiled as it was.
static inline CWorld* World() { return gWorld; }
static inline PauseMenu* Hud() { return World()->hud; }
static inline void* MenuTextures() { return Hud()->textures; }
static inline void* HudTextures() { return Hud()->hudTextures; }
static inline void SetText(TextItem* text, const char* s) { text->TextItem::SetText(s); }

// Unlike SetText above a virtual call.
static inline void SetWrapWidth(TextItem* text, float width) { text->SetWrapWidth(width); }

// Marks a card as found and puts it into the inventory if it is not there.
extern "C" void AlchemyCard__MarkFound(int card)
{
    int flag = 1;
    gAlchemyCards[card].found = flag;
    int item;
    if (card <= 31) {
        flag <<= card;
        item = kItemCards0;
    } else {
        item = kItemCards32;
        flag <<= card - 32;
    }
    CAvatar* player = gWorld->GetPlayer(0);
    if (!HasItem(Items(player), item, flag)) AvatarInventory__AddItem(player->inventory, item, flag, 1.0f);
}

AlchemyCardMenu::AlchemyCardMenu()
{
    AddChild(&ownedIcon0);
    AddChild(&ownedCount0);
    AddChild(&ownedIcon1);
    AddChild(&ownedCount1);
    AddChild(&ownedIcon2);
    AddChild(&ownedCount2);
    AddChild(&neededIcon0);
    AddChild(&neededCount0);
    AddChild(&neededIcon1);
    AddChild(&neededCount1);
    AddChild(&neededIcon2);
    AddChild(&neededCount2);
    AddChild(&cardName);
    AddChild(&cardDescription);
    AddChild(&prevLabel);
    AddChild(&nextLabel);
    AddChild(&selectIcon);
    AddChild(&selectLabel);
    AddChild(&backIcon);
    AddChild(&backLabel);
    AddChild(&helpIcon);
    AddChild(&helpLabel);
    for (int i = 0; i < 4; i++) AddChild(&background[i]);
    AddChild(&cardPicture);
    AddChild(&prevArrow);
    AddChild(&nextArrow);
    AddChild(&unk_3484);
    AddChild(&upArrow);
    AddChild(&downArrow);
    AddChild(&leftArrow);
    AddChild(&rightArrow);
    AddChild(&mixedText);
    AddChild(&messageBack);
    AddChild(&message);
    isOpen = 0;
    hidHint = 0;
    Hide();
}

AlchemyCardMenu::~AlchemyCardMenu() { RemoveChildren(); }

// Takes every part out of the tree and marks the screen as closed.
void AlchemyCardMenu::RemoveChildren()
{
    ownedIcon0.RemoveFromParent();
    ownedCount0.RemoveFromParent();
    ownedIcon1.RemoveFromParent();
    ownedCount1.RemoveFromParent();
    ownedIcon2.RemoveFromParent();
    ownedCount2.RemoveFromParent();
    neededIcon0.RemoveFromParent();
    neededCount0.RemoveFromParent();
    neededIcon1.RemoveFromParent();
    neededCount1.RemoveFromParent();
    neededIcon2.RemoveFromParent();
    neededCount2.RemoveFromParent();
    cardName.RemoveFromParent();
    cardDescription.RemoveFromParent();
    prevLabel.RemoveFromParent();
    nextLabel.RemoveFromParent();
    selectIcon.RemoveFromParent();
    selectLabel.RemoveFromParent();
    backIcon.RemoveFromParent();
    backLabel.RemoveFromParent();
    helpIcon.RemoveFromParent();
    helpLabel.RemoveFromParent();
    for (int i = 0; i < 4; i++) background[i].RemoveFromParent();
    cardPicture.RemoveFromParent();
    prevArrow.RemoveFromParent();
    nextArrow.RemoveFromParent();
    unk_3484.RemoveFromParent();
    upArrow.RemoveFromParent();
    downArrow.RemoveFromParent();
    leftArrow.RemoveFromParent();
    rightArrow.RemoveFromParent();
    mixedText.RemoveFromParent();
    messageBack.RemoveFromParent();
    message.RemoveFromParent();
    isOpen = 0;
}

void AlchemyCardMenu::Reset() {}

// The hint box makes room for the screen; Close brings it back.
void AlchemyCardMenu::Open()
{
    isOpen = 1;
    if (Hud()->hintBox.MenuPanel::IsOpen()) {
        hidHint = 1;
        Hud()->hintBox.MenuItem::Hide();
    }
    Show();
    Refresh();
    Sfx__Play2D("menu_entry", 1.0f, 0, 0.0f);
}

void AlchemyCardMenu::Close()
{
    isOpen = 0;
    Hide();
    if (hidHint) {
        Hud()->hintBox.MenuItem::Show();
        hidHint = 0;
    }
}

// Places an ingredient at (x, y) in units of the screen, with its number labelX to the right.
void AlchemyCardMenu::LayoutEntry(MenuItem* icon, int image, float size, float x, float y, TextItem* label, float height,
                                  float spacing, float labelX, float justify)
{
    icon->Init(HudTextures(), image, 0, 1, 1);
    icon->UseImageSize();
    icon->SetScale(size, size);
    icon->SetPivot(0.5f, 0.5f);
    icon->SetScreenPos(x, y);
    icon->SetLayer(0x7003);
    label->SetScreenPos(x + labelX - 0.004f, y);
    ((StyledText*)label)->CTextItem__SetTextStyle(height, spacing, 0.0f, 0.0f, 0.0f);
    label->SetPivot(0.5f, 0.5f);
    label->EnableShadow();
    label->SetJustify(justify);
    label->SetLayer(0x7005);
}

// Gives the cards their positions: first those of the worlds up to the current one and those already found, then the
// mixed ones.
void AlchemyCardMenu::NumberCards()
{
    shownCount = 0;
    int i;
    for (i = 0; i < cardCount; i++) gAlchemyCards[i].position = -1;
    for (i = 0; i < cardCount; i++) {
        int level = gAlchemyCards[i].level;
        if (level == -1 || level > levelId) {
            if (!gAlchemyCards[i].found) continue;
        }
        if (gAlchemyCards[i].mixed) continue;
        gAlchemyCards[i].position = shownCount++;
    }
    for (i = 0; i < cardCount; i++)
        if (gAlchemyCards[i].mixed) gAlchemyCards[i].position = shownCount++;
}

// Sets card from selection. If no card has that position the universal card is selected.
void AlchemyCardMenu::FindSelectedCard()
{
    if (!selection) {
        card = -1;
        return;
    }
    for (int i = 0; i < cardCount; i++) {
        if (gAlchemyCards[i].position == selection - 1) {
            card = i;
            return;
        }
    }
    selection = 0;
    card = -1;
}

// Marks the cards in the inventory of the player as found. self is not used. With 30 cards the second loop does nothing.
extern "C" void AlchemyCardMenu__FindCollectedCards(AlchemyCardMenu* self)
{
    CAvatar* player = gWorld->GetPlayer(0);
    int i;
    for (i = 0; i <= 31; i++) {
        if (HasItem(Items(player), kItemCards0, 1 << i)) AlchemyCard__MarkFound(i);
    }
    for (i = 32; i < kAlchemyCards; i++) {
        if (HasItem(Items(player), kItemCards32, 1 << (i - 32))) AlchemyCard__MarkFound(i);
    }
}

// A card counts as mixed when the player has its reward; it is then found too.
void AlchemyCardMenu::UpdateMixedCards()
{
    for (int i = 0; i < cardCount; i++) {
        gAlchemyCards[i].mixed = 0;
        int unlocked = 0;
        int reward = gAlchemyCards[i].reward;
        if (reward == kRewardOnePlayerGame) {
            int onePlayer, twoPlayer;
            if (gAlchemyCards[i].rewardId != -1) {
                DinkyTemple__IsLevelUnlocked(gAlchemyCards[i].rewardId, &onePlayer, &twoPlayer);
                if (onePlayer) unlocked = 1;
            }
        } else if (reward == kRewardTwoPlayerGame) {
            int onePlayer, twoPlayer;
            if (gAlchemyCards[i].rewardId != -1) {
                DinkyTemple__IsLevelUnlocked(gAlchemyCards[i].rewardId, &onePlayer, &twoPlayer);
                if (twoPlayer) unlocked = 1;
            }
        } else if (reward == kRewardBothGames) {
            int onePlayer, twoPlayer;
            if (gAlchemyCards[i].rewardId != -1) {
                DinkyTemple__IsLevelUnlocked(gAlchemyCards[i].rewardId, &onePlayer, &twoPlayer);
                if (onePlayer && twoPlayer) unlocked = 1;
            }
        } else if (reward == kRewardCharacter) {
            if (DinkyTemple__IsCharacterUnlocked(gAlchemyCards[i].rewardId)) unlocked = 1;
        } else if (reward == kRewardFlag || reward == kRewardFlagWithEvent) {
            if (CPersistentData__GetInt(&gGame->persistentData, gAlchemyCards[i].rewardFlag)) unlocked = 1;
        }
        if (unlocked) {
            gAlchemyCards[i].mixed = 1;
            AlchemyCard__MarkFound(i);
        }
    }
}

void AlchemyCardMenu::Setup()
{
    messageShown = 0;
    messageTime = 0.0f;
    helpShown = 0;
    levelId = gWorld->setup->level;
    if (levelId > LEVEL_FINAL) levelId = -1;
    selection = 0;
    cardCount = kAlchemyCards;
    AlchemyCardMenu__FindCollectedCards(this);
    UpdateMixedCards();
    NumberCards();
    FindSelectedCard();
    mixing = 0;
    int i;
    for (i = 0; i < kIngredients; i++) amounts[i] = 0;
    ingredient = 0;

    // a dark tint over the whole screen; everything fades in within a second
    float screenWidth = GetScreenWidthF(), screenHeight = GetScreenHeightF();
    Init(MenuTextures(), kNoImage, 0, 1, 1);
    SetScreenPos(0.0f, 0.0f);
    SetSize(screenWidth, screenHeight);
    SetColor(0.0f, 0.0f, 0.0f, 0.4f);
    SetTreeColor(0.0f, 0.0f, 0.0f, 0.4f);
    SetLayer(0x7000);
    EnsureAnimSet(0);
    anims->treeColor.a.UiAnimator::ClearKeys();
    anims->treeColor.r.UiAnimator::ClearKeys();
    anims->treeColor.g.UiAnimator::ClearKeys();
    anims->treeColor.b.UiAnimator::ClearKeys();
    anims->treeColor.a.UiAnimator::SetKey(0.0f, 0.2f);
    anims->treeColor.r.UiAnimator::SetKey(0.0f, 0.2f);
    anims->treeColor.g.UiAnimator::SetKey(0.0f, 0.2f);
    anims->treeColor.b.UiAnimator::SetKey(0.0f, 0.2f);
    anims->treeColor.a.UiAnimator::SetKey(1.0f, 1.0f);
    anims->treeColor.r.UiAnimator::SetKey(1.0f, 1.0f);
    anims->treeColor.g.UiAnimator::SetKey(1.0f, 1.0f);
    anims->treeColor.b.UiAnimator::SetKey(1.0f, 1.0f);
    anims->RestartAll(0);

    background[0].Init(HudTextures(), kImageFrameCorner, 0, 1, 1);
    background[0].SetScreenPos(0.0f, 0.0f);
    background[1].Init(HudTextures(), kImageFrameCorner, 0, 1, 1);
    background[1].SetScreenPos(0.5f, 0.0f);
    background[1].SetUVRect(1.0f, 0.0f, 0.0f, 1.0f);
    background[2].Init(HudTextures(), kImageFrameCorner, 0, 1, 1);
    background[2].SetScreenPos(0.0f, 0.5f);
    background[2].SetUVRect(0.0f, 1.0f, 1.0f, 0.0f);
    background[3].Init(HudTextures(), kImageFrameCorner, 0, 1, 1);
    background[3].SetScreenPos(0.5f, 0.5f);
    background[3].SetUVRect(1.0f, 1.0f, 0.0f, 0.0f);
    for (i = 0; i < 4; i++) {
        MenuItem* corner = &background[i];
        corner->SetSize(GetScreenWidthF() * 0.5f, GetScreenHeightF() * 0.5f);
        corner->SetLayer(0x7001);
    }

    cardPicture.Init(HudTextures(), kImageCard, 0, 1, 1);
    cardPicture.SetPivot(0.5f, 0.0f);
    cardPicture.SetScreenPos(0.5f, 0.325f);
    cardPicture.SetWidth(GetScreenWidthF() * 0.6f);
    cardPicture.SetHeight(GetScreenHeightF() * 0.5f);
    cardPicture.SetLayer(0x7001);

    // what the player has
    float columnWidth = 0.45454545f, ownedY = 0.22f, ownedSize = 1.2f, ownedHeight = 50.0f, ownedSpacing = -4.0f, labelX = 0.0f;
    LayoutEntry(&ownedIcon2, kImageIngredient0, ownedSize, columnWidth * 0.69f, ownedY,
                &ownedCount2, ownedHeight, ownedSpacing, labelX, 0.5f);
    LayoutEntry(&ownedIcon1, kImageIngredient1, ownedSize, columnWidth * 1.09f, ownedY,
                &ownedCount1, ownedHeight, ownedSpacing, labelX, 0.5f);
    LayoutEntry(&ownedIcon0, kImageIngredient2, ownedSize, columnWidth * 1.49f, ownedY,
                &ownedCount0, ownedHeight, ownedSpacing, labelX, 0.5f);
    // what the card needs
    float neededWidth = 0.22222222f, neededY = 0.55f, neededSize = 0.9f, neededHeight = 45.0f, neededSpacing = -3.0f;
    LayoutEntry(&neededIcon2, kImageIngredient0, neededSize, neededWidth * 1.4f, neededY,
                &neededCount2, neededHeight, neededSpacing, labelX, 0.5f);
    LayoutEntry(&neededIcon1, kImageIngredient1, neededSize, neededWidth * 2.25f, neededY,
                &neededCount1, neededHeight, neededSpacing, labelX, 0.5f);
    LayoutEntry(&neededIcon0, kImageIngredient2, neededSize, neededWidth * 3.1f, neededY,
                &neededCount0, neededHeight, neededSpacing, labelX, 0.5f);

    cardName.SetScreenPos(0.5f, neededY - 0.14f);
    CTextItem__SetTextStyle(&cardName, 32.0f, -1.0f, 0.0f, 0.0f, 0.0f);
    cardName.SetPivot(0.5f, 0.5f);
    cardName.EnableShadow();
    cardName.SetLayer(0x7006);
    cardName.SetJustify(0.5f);
    SetWrapWidth(&cardName, GetScreenWidthF() * 0.54f);
    SetText(&cardName, "Snowboard Air Time - One and Two Player");
    float descriptionY = 0.7f;
    cardDescription.SetScreenPos(0.5f, descriptionY);
    CTextItem__SetTextStyle(&cardDescription, 25.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    cardDescription.SetPivot(0.5f, 0.5f);
    cardDescription.EnableShadow();
    cardDescription.SetLayer(0x7008);
    cardDescription.SetJustify(0.5f);
    SetWrapWidth(&cardDescription, GetScreenWidthF() * 0.54f);

    float cardArrowY = 0.84f;
    prevArrow.Init(HudTextures(), kImageArrow, 0, 1, 1);
    prevArrow.UseImageSize();
    prevArrow.SetPivot(0.5f, 0.5f);
    prevArrow.SetScreenPos(0.25f, cardArrowY);
    prevArrow.SetRotation(-90.0f);
    prevArrow.SetLayer(0x7009);
    nextArrow.Init(HudTextures(), kImageArrow, 0, 1, 1);
    nextArrow.UseImageSize();
    nextArrow.SetPivot(0.5f, 0.5f);
    nextArrow.SetScreenPos(0.75f, cardArrowY);
    nextArrow.SetRotation(90.0f);
    nextArrow.SetLayer(0x7009);
    prevLabel.SetScreenPos(0.29f, cardArrowY);
    CTextItem__SetTextStyle(&prevLabel, 25.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    prevLabel.SetPivot(0.0f, 0.5f);
    prevLabel.EnableShadow();
    prevLabel.SetLayer(0x700A);
    SetText(&prevLabel, "Previous Card");
    nextLabel.SetScreenPos(0.71f, cardArrowY);
    CTextItem__SetTextStyle(&nextLabel, 25.0f, -2.0f, 0.0f, 0.0f, 0.0f);
    nextLabel.SetPivot(1.0f, 0.5f);
    nextLabel.EnableShadow();
    nextLabel.SetLayer(0x700A);
    SetText(&nextLabel, "Next Card");

    float one = 1.0f, edge = 0.1f, gap = 0.04f, buttonY = 0.9f, helpX = 0.43f;
    selectIcon.Init(MenuTextures(), kGadgetA, 0, 1, 1);
    selectIcon.UseImageSize();
    selectIcon.SetPivot(0.5f, 0.5f);
    selectIcon.SetScreenPos(edge, buttonY);
    selectIcon.SetLayer(0x700B);
    selectLabel.SetScreenPos(edge + gap, buttonY);
    CTextItem__SetTextStyle(&selectLabel, 40.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    selectLabel.SetPivot(0.0f, 0.5f);
    selectLabel.EnableShadow();
    selectLabel.SetLayer(0x700B);
    SetText(&selectLabel, "Mix");
    backIcon.Init(MenuTextures(), kGadgetY, 0, 1, 1);
    backIcon.UseImageSize();
    backIcon.SetPivot(0.5f, 0.5f);
    backIcon.SetScreenPos(one - edge, buttonY);
    backIcon.SetLayer(0x700B);
    backLabel.SetScreenPos(one - edge - gap, buttonY);
    CTextItem__SetTextStyle(&backLabel, 40.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    backLabel.SetPivot(one, 0.5f);
    backLabel.EnableShadow();
    backLabel.SetLayer(0x700B);
    SetText(&backLabel, "Back");
    helpIcon.Init(MenuTextures(), kGadgetX, 0, 1, 1);
    helpIcon.UseImageSize();
    helpIcon.SetPivot(0.5f, 0.5f);
    helpIcon.SetScreenPos(helpX, buttonY);
    helpIcon.SetLayer(0x700B);
    helpLabel.SetScreenPos(helpX + gap, buttonY);
    CTextItem__SetTextStyle(&helpLabel, 40.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    helpLabel.SetPivot(0.0f, 0.5f);
    helpLabel.EnableShadow();
    helpLabel.SetLayer(0x700B);
    SetText(&helpLabel, "Help");

    // the arrows around the chosen ingredient
    float x, y;
    upArrow.Init(HudTextures(), kImageArrow, 0, 1, 1);
    upArrow.UseImageSize();
    upArrow.SetPivot(0.5f, 0.5f);
    upArrow.SetScale(0.7f, 0.7f);
    upArrow.SetLayer(0x700B);
    neededIcon0.GetPos(&x, &y);
    upArrow.SetPos(x, y - kArrowDistance);
    downArrow.Init(HudTextures(), kImageArrow, 0, 1, 1);
    downArrow.UseImageSize();
    downArrow.Rotate(180.0f);
    downArrow.SetPivot(0.5f, 0.5f);
    downArrow.SetScale(0.7f, 0.7f);
    downArrow.SetLayer(0x700B);
    neededIcon0.GetPos(&x, &y);
    downArrow.SetPos(x, y + kArrowDistance);
    downArrow.SetRotation(180.0f);
    leftArrow.Init(HudTextures(), kImageArrow, 0, 1, 1);
    leftArrow.UseImageSize();
    leftArrow.Rotate(-90.0f);
    leftArrow.SetPivot(0.5f, 0.5f);
    leftArrow.SetScale(0.7f, 0.7f);
    leftArrow.SetLayer(0x700B);
    neededIcon0.GetPos(&x, &y);
    leftArrow.SetPos(x - kArrowDistance, y);
    leftArrow.SetRotation(270.0f);
    rightArrow.Init(HudTextures(), kImageArrow, 0, 1, 1);
    rightArrow.UseImageSize();
    rightArrow.Rotate(90.0f);
    rightArrow.SetPivot(0.5f, 0.5f);
    rightArrow.SetScale(0.7f, 0.7f);
    rightArrow.SetLayer(0x700B);
    neededIcon0.GetPos(&x, &y);
    rightArrow.SetPos(x + kArrowDistance, y);
    rightArrow.SetRotation(90.0f);

    mixedText.SetScreenPos(0.5f, 0.55f);
    CTextItem__SetTextStyle(&mixedText, 140.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    mixedText.SetPivot(0.5f, 0.5f);
    mixedText.SetLayer(0x7004);
    mixedText.SetAlpha(0.5f);
    SetText(&mixedText, "Mixed");
    mixedText.SetRotation(-30.0f);

    messageBack.Init(HudTextures(), kNoImage, 0, 1, 1);
    float messageWidth = GetScreenWidthF() * 0.5f;
    messageBack.SetSize(messageWidth, GetScreenHeightF() * 0.25f);
    messageBack.SetPivot(0.5f, 0.5f);
    messageBack.SetColor(0.0f, 0.0f, 0.0f, one);
    messageBack.SetScreenPos(0.5f, 0.52f);
    messageBack.SetLayer(0x700D);
    messageBack.HideSelf();
    message.SetScreenPos(0.5f, 0.52f);
    message.SetPivot(0.5f, 0.5f);
    CTextItem__SetTextStyle(&message, 25.0f, -2.0f, 0.0f, messageBack.GetWidth() * 0.9f, 25.0f);
    message.EnableShadow();
    message.SetLayer(0x700E);
    message.SetWrapWidth(GetScreenWidthF() * 0.46f);
    message.SetJustify(0.5f);
    message.HideSelf();
}

// Gives the message box its normal size back after the help text.
static inline void EndHelp(AlchemyCardMenu* menu)
{
    menu->helpShown = 0;
    float width = GetScreenWidthF() * 0.5f;
    menu->messageBack.SetSize(width, GetScreenHeightF() * 0.25f);
    menu->message.SetWrapWidth(GetScreenWidthF() * 0.46f);
    menu->helpLabel.SetText("Help");
    menu->helpLabel.SetLineHeight(40.0f);
}

// Closes the message or the help text. Returns whether no amounts are being chosen.
int AlchemyCardMenu::UpdateMessage()
{
    if (messageShown) {
        if (helpShown) EndHelp(this);
        CloseMessage(1);
    }
    return mixing ^ 1;
}

// Writes the numbers and texts, and shows the parts that belong to the selected card or to mixing by hand.
void AlchemyCardMenu::Refresh()
{
    if (!messageShown) CloseMessage(0);
    CAvatar* player = gWorld->GetPlayer(0);
    ownedCount0.SetText(CMenuItem__Printf("%d", (unsigned)player->inventory->slots[kItemVegetable].amount));
    ownedCount1.SetText(CMenuItem__Printf("%d", (unsigned)player->inventory->slots[kItemMineral].amount));
    ownedCount2.SetText(CMenuItem__Printf("%d", (unsigned)player->inventory->slots[kItemAnimal].amount));
    if (mixing) {
        mixedText.HideSelf();
        backLabel.SetText("Exit Card");
        backLabel.SetLineHeight(28.0f);
        cardName.HideSelf();
        cardDescription.HideSelf();
        unk_3484.HideSelf();
        selectLabel.SetText("Mix");
        neededCount2.SetText(CMenuItem__Printf("%d", amounts[0]));
        neededCount1.SetText(CMenuItem__Printf("%d", amounts[1]));
        neededCount0.SetText(CMenuItem__Printf("%d", amounts[2]));
        float x, y;
        const float inset = 25.0f;
        int chosen = ingredient;
        if (chosen == 0) neededIcon2.GetPos(&x, &y);
        else if (chosen == 1) neededIcon1.GetPos(&x, &y);
        else if (chosen == 2) neededIcon0.GetPos(&x, &y);
        upArrow.SetPos(x, y - kArrowDistance + inset);
        downArrow.SetPos(x, y + kArrowDistance - inset);
        leftArrow.SetPos(x - kArrowDistance + inset, y + 20.0f);
        rightArrow.SetPos(x + kArrowDistance - inset, y + 20.0f);
        upArrow.ShowSelf();
        downArrow.ShowSelf();
        leftArrow.ShowSelf();
        rightArrow.ShowSelf();
        backIcon.SetImage(kGadgetY, 0, 1, 1);
        return;
    }
    backLabel.SetText("Back");
    backLabel.SetLineHeight(40.0f);
    cardName.ShowSelf();
    cardDescription.ShowSelf();
    unk_3484.ShowSelf();
    upArrow.HideSelf();
    downArrow.HideSelf();
    leftArrow.HideSelf();
    rightArrow.HideSelf();
    backIcon.SetImage(kGadgetY, 0, 1, 1);
    if (!selection) {
        prevLabel.HideSelf();
        prevArrow.HideSelf();
        mixedText.HideSelf();
        cardName.SetText("Universal Card");
        cardDescription.SetText("Try your hand at mixing your own formula");
        selectLabel.SetText("Use");
        neededCount0.SetText("?");
        neededCount1.SetText("?");
        neededCount2.SetText("?");
        return;
    }
    selectLabel.SetText("Mix");
    if (gAlchemyCards[card].found) {
        neededCount0.SetText(CMenuItem__Printf("%d", gAlchemyCards[card].cost[0]));
        neededCount1.SetText(CMenuItem__Printf("%d", gAlchemyCards[card].cost[1]));
        neededCount2.SetText(CMenuItem__Printf("%d", gAlchemyCards[card].cost[2]));
    } else {
        neededCount0.SetText("?");
        neededCount1.SetText("?");
        neededCount2.SetText("?");
    }
    cardName.SetText(gAlchemyCards[card].name);
    cardDescription.SetText(gAlchemyCards[card].description);
    if (gAlchemyCards[card].mixed) mixedText.ShowSelf();
    else mixedText.HideSelf();
}

int AlchemyCardMenu::IsOpen() { return isOpen; }

void AlchemyCardMenu::LoadTextures(const char* name)
{
    ReleaseTextures();
    textures = (void*)dblLoad(name, 0, 0);
}

void AlchemyCardMenu::ReleaseTextures() { textures = 0; }

int AlchemyCardMenu::GetTextures() { return 0; }

void AlchemyCardMenu::PrevCard()
{
    selection--;
    nextArrow.ShowSelf();
    nextLabel.ShowSelf();
    if (selection < 0) {
        Sfx__Play2D("menu_error", 1.0f, 0, 0.0f);
        selection = 0;
    } else {
        if (selection == 0) {
            prevArrow.HideSelf();
            prevLabel.HideSelf();
        } else {
            prevArrow.ShowSelf();
            prevLabel.ShowSelf();
        }
        Sfx__Play2D("menu_left", 1.0f, 0, 0.0f);
    }
    FindSelectedCard();
    Refresh();
}

void AlchemyCardMenu::NextCard()
{
    prevArrow.ShowSelf();
    prevLabel.ShowSelf();
    selection++;
    if (selection > shownCount) {
        Sfx__Play2D("menu_error", 1.0f, 0, 0.0f);
        selection = shownCount;
    } else {
        if (selection == shownCount) {
            nextArrow.HideSelf();
            nextLabel.HideSelf();
        } else {
            nextArrow.ShowSelf();
            nextLabel.ShowSelf();
        }
        Sfx__Play2D("menu_right", 1.0f, 0, 0.0f);
    }
    FindSelectedCard();
    Refresh();
}

void AlchemyCardMenu::PrevIngredient()
{
    Sfx__Play2D("menu_left", 1.0f, 0, 0.0f);
    if (--ingredient < 0) ingredient = kIngredients - 1;
    Refresh();
}

void AlchemyCardMenu::NextIngredient()
{
    Sfx__Play2D("menu_right", 1.0f, 0, 0.0f);
    if (++ingredient > kIngredients - 1) ingredient = 0;
    Refresh();
}

void AlchemyCardMenu::AlchemyCardMenu_v119() {}

void AlchemyCardMenu::AlchemyCardMenu_v120() {}

void AlchemyCardMenu::AlchemyCardMenu_v121() {}

void AlchemyCardMenu::AlchemyCardMenu_v122() {}

int AlchemyCardMenu::GetOwnedCount(int ingredient)
{
    CAvatar* player = gWorld->GetPlayer(0);
    if (ingredient == 0) return (int)player->inventory->slots[kItemAnimal].amount;
    if (ingredient == 1) return (int)player->inventory->slots[kItemMineral].amount;
    if (ingredient == 2) return (int)player->inventory->slots[kItemVegetable].amount;
    return 0;
}

// Raises the amount of the chosen ingredient, up to what the player has.
void AlchemyCardMenu::OnUp()
{
    if (helpShown) return;
    if (messageShown) {
        CloseMessage(1);
        return;
    }
    if (!mixing) return;
    amounts[ingredient]++;
    int chosen = ingredient;
    if (amounts[chosen] > GetOwnedCount(chosen)) {
        amounts[ingredient] = GetOwnedCount(ingredient);
        Sfx__Play2D("menu_error", 1.0f, 0, 0.0f);
    } else {
        Sfx__Play2D("menu_up", 1.0f, 0, 0.0f);
    }
    Refresh();
}

// Lowers the amount of the chosen ingredient.
void AlchemyCardMenu::OnDown()
{
    if (helpShown) return;
    if (messageShown) {
        CloseMessage(1);
        return;
    }
    if (!mixing) return;
    amounts[ingredient]--;
    if (amounts[ingredient] < 0) {
        Sfx__Play2D("menu_error", 1.0f, 0, 0.0f);
        amounts[ingredient] = 0;
    } else {
        Sfx__Play2D("menu_down", 1.0f, 0, 0.0f);
    }
    Refresh();
}

void AlchemyCardMenu::OnLeft()
{
    if (helpShown) return;
    if (messageShown) {
        CloseMessage(1);
        return;
    }
    if (mixing) PrevIngredient();
    else PrevCard();
}

void AlchemyCardMenu::OnRight()
{
    if (helpShown) return;
    if (messageShown) {
        CloseMessage(1);
        return;
    }
    if (mixing) NextIngredient();
    else NextCard();
}

void AlchemyCardMenu::AlchemyCardMenu_v113() {}

// Closes the message or the help text, or else stops mixing by hand.
void AlchemyCardMenu::OnBack()
{
    if (messageShown) {
        if (helpShown) EndHelp(this);
        CloseMessage(1);
    } else if (mixing) {
        mixing = 0;
        nextArrow.ShowSelf();
        nextLabel.ShowSelf();
        Refresh();
    }
}

// Shows or closes the help text, which uses the message box in a larger size.
void AlchemyCardMenu::OnHelp()
{
    if (!helpShown) {
        if (messageShown) CloseMessage(1);
        helpShown = 1;
        float width = GetScreenWidthF() * 0.6f;
        messageBack.SetSize(width, GetScreenHeightF() * 0.7f);
        message.SetWrapWidth(GetScreenWidthF() * 0.56f);
        ShowMessage("Juju Potion Help\n\n"
                    "Collect Bugs, Fruits, and Crystals.  Find Recipe Cards that tell you what ingredients to mix.  "
                    "If you have enough ingredients, mix the card to unlock the item.  "
                    "Some secrets don't have recipe cards so you'll have to discover the recipe for yourself.\n\n"
                    "Good Luck!", 0);
        helpLabel.SetText("Cancel Help");
        helpLabel.SetLineHeight(28.0f);
    } else {
        helpShown = 0;
        float width = GetScreenWidthF() * 0.5f;
        messageBack.SetSize(width, GetScreenHeightF() * 0.25f);
        message.SetWrapWidth(GetScreenWidthF() * 0.46f);
        CloseMessage(1);
        helpLabel.SetText("Help");
        helpLabel.SetLineHeight(40.0f);
    }
}

// Mixes the selected card. The universal card first lets the player choose the amounts, starting with those of the
// last time as far as the player still has them.
void AlchemyCardMenu::OnSelect()
{
    if (helpShown) return;
    if (messageShown) {
        CloseMessage(1);
        return;
    }
    if (!selection) {
        if (mixing) {
            MixAmounts();
        } else {
            mixing = 1;
            prevArrow.HideSelf();
            nextArrow.HideSelf();
            prevLabel.HideSelf();
            nextLabel.HideSelf();
            for (int i = 0; i < kIngredients; i++)
                if (amounts[i] > GetOwnedCount(i)) amounts[i] = GetOwnedCount(i);
            Refresh();
        }
    } else {
        MixSelectedCard();
    }
}

// Does the player have the ingredients of the card?
int AlchemyCardMenu::CanMix(int card)
{
    CAvatar* player = gWorld->GetPlayer(0);
    int enough = 0;
    if (gAlchemyCards[card].cost[0] <= (unsigned)player->inventory->slots[kItemVegetable].amount)
        if (gAlchemyCards[card].cost[1] <= (unsigned)player->inventory->slots[kItemMineral].amount)
            if (gAlchemyCards[card].cost[2] <= (unsigned)player->inventory->slots[kItemAnimal].amount)
                enough = 1;
    return enough;
}

// Takes the ingredients from the player and unlocks the reward of the card.
void AlchemyCardMenu::Mix(int card, int sound)
{
    if (sound) Sfx__Play2D("menu_select", 1.0f, 0, 0.0f);
    CAvatar* player = gWorld->GetPlayer(0);
    AvatarInventory__UseItem(player->inventory, kItemVegetable, 0, (float)gAlchemyCards[card].cost[0]);
    AvatarInventory__UseItem(player->inventory, kItemMineral, 0, (float)gAlchemyCards[card].cost[1]);
    AvatarInventory__UseItem(player->inventory, kItemAnimal, 0, (float)gAlchemyCards[card].cost[2]);
    gAlchemyCards[card].mixed = 1;
    AlchemyCard__MarkFound(card);
    int reward = gAlchemyCards[card].reward;
    if (reward == kRewardOnePlayerGame) {
        if (gAlchemyCards[card].rewardId != -1) DinkyTemple__UnlockLevel(gAlchemyCards[card].rewardId, 1);
    } else if (reward == kRewardTwoPlayerGame) {
        if (gAlchemyCards[card].rewardId != -1) DinkyTemple__UnlockLevel(gAlchemyCards[card].rewardId, 0);
    } else if (reward == kRewardBothGames) {
        int level = gAlchemyCards[card].rewardId;
        if (level != -1) {
            DinkyTemple__UnlockLevel(level, 1);
            DinkyTemple__UnlockLevel(level, 0);
        }
    } else if (reward == kRewardCharacter) {
        DinkyTemple__UnlockCharacter(gAlchemyCards[card].rewardId);
    } else if (reward == kRewardFlag) {
        CPersistentData__SetInt(&gGame->persistentData, gAlchemyCards[card].rewardFlag, 1);
    } else if (reward == kRewardFlagWithEvent) {
        CPersistentData__SetInt(&gGame->persistentData, gAlchemyCards[card].rewardFlag, 1);
        CEventDispatcher__Send(&gEvents, 0x10150, (void*)gAlchemyCards[card].rewardId, 0, 0);
    }
    if (isOpen) Refresh();
}

// Mixes the selected card or says why that is not possible.
void AlchemyCardMenu::MixSelectedCard()
{
    int selected = card;
    if (gAlchemyCards[selected].mixed) {
        ShowMessage("This recipe has already been mixed.", 0);
    } else if (!gAlchemyCards[selected].found) {
        ShowMessage("You must find this card in the \"%s\" world to learn the recipe before you can mix it.",
                    gLevels[gAlchemyCards[selected].level].title);
    } else if (CanMix(selected)) {
        Sfx__Play2D("alchemy_mix", 1.0f, 0, 0.0f);
        Mix(card, 1);
    } else {
        ShowMessage("You do not have enough ingredients to mix this recipe.", 0);
    }
}

// Mixes the card whose recipe has the chosen amounts, found or not, or says why that is not possible.
void AlchemyCardMenu::MixAmounts()
{
    int match = -1;
    for (int i = 0; i < kAlchemyCards; i++) {
        if (amounts[2] == gAlchemyCards[i].cost[0] && amounts[1] == gAlchemyCards[i].cost[1] &&
            amounts[0] == gAlchemyCards[i].cost[2]) {
            match = i;
            break;
        }
    }
    if (match == -1) {
        ShowMessage("There is no recipe card that matches your recipe.", 0);
    } else if (gAlchemyCards[match].mixed) {
        ShowMessage("This recipe has already been mixed on card \"%s\".", gAlchemyCards[match].name);
    } else if (CanMix(match)) {
        Sfx__Play2D("alchemy_mix", 1.0f, 0, 0.0f);
        Mix(match, 1);
        NumberCards();
        ShowMessage("You just mixed the recipe for card \"%s\".", gAlchemyCards[match].name);
    } else {
        ShowMessage("You do not have enough ingredients to mix this recipe.", 0);
    }
}

// Shows a message for four seconds, unless there is one already.
void AlchemyCardMenu::ShowMessage(const char* format, const char* arg)
{
    if (messageShown) return;
    Sfx__Play2D("menu_error", 1.0f, 0, 0.0f);
    messageShown = 1;
    messageTime = 4.0f;
    messageBack.ShowSelf();
    message.DisableShadow();
    message.SetText(CMenuItem__Printf(format, arg));
    message.ShowSelf();
}

void AlchemyCardMenu::CloseMessage(int sound)
{
    if (sound) Sfx__Play2D("menu_select", 1.0f, 0, 0.0f);
    messageShown = 0;
    messageTime = 0.0f;
    messageBack.HideSelf();
    message.HideSelf();
}

// Closes the message when its time is over. The help text stays.
void AlchemyCardMenu::CountMessageDown(float dt)
{
    if (messageShown && !helpShown) {
        messageTime -= dt;
        if (messageTime <= 0.0f) CloseMessage(1);
    }
}
