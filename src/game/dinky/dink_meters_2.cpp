// DinkMeters: the health meters of the Dinky fights and the text that names the winner.
#include "game/functions.h"
#include "math/geom.h"
#include "game/effect.h"
#include "game/level.h"
#include "game/dinky_hud.h"
#include "game/world.h"

// Images of the texture database meters.dbl. The portraits of the characters are 4 to 11.
enum {
    kImageFrame = 0,
    kImageFill = 1,
    kImageThirdIcon = 2,
    kImageSecondIcon = 3,
    kImageFirstPortrait = 4,
    kImageFirstCell = 12
};

// How the quads of the meters are drawn.
enum {
    kMeterGroup = 0x8000,
    kMeterQuadFlags_DinkMeters2 = kQuadWhite | kQuadTintAlpha
};

static inline void SetCorners(Vec3f* corners, float left, float top, float right, float bottom) {
    corners[0].Set(left, top, 0.0f);
    corners[1].Set(right, top, 0.0f);
    corners[2].Set(right, bottom, 0.0f);
    corners[3].Set(left, bottom, 0.0f);
}

// Texture coordinates from the top left corner of an image.
static inline void SetTexCoords(Vec2f* uvs, float right, float bottom) {
    uvs[0].x = 0.0f; uvs[0].y = 0.0f;
    uvs[1].x = right; uvs[1].y = 0.0f;
    uvs[2].x = right; uvs[2].y = bottom;
    uvs[3].x = 0.0f; uvs[3].y = bottom;
}

extern "C" {

// The next four functions place a quad on a screen of 512 x 448 and give its corners as parts of the screen.

// The fill, 16 high and as long as the shown value.
void DinkMeters__GetFillQuad(DinkMeters* self, DinkMeter* meter, Vec3f* corners, Vec2f* uvs) {
    float u0 = meter->u0, u1 = meter->u1;
    float u = meter->shown * (u1 - u0) + u0;
    if (u < u0) u = u0;
    else if (u > u1) u = u1;
    float width = meter->width * u;
    float height = 16.0f;
    float left = meter->x;
    float right;
    if (meter->flip) right = left - width;
    else right = left + width;
    float top = height * 0.5f + meter->y;
    float bottom = top + height;
    left *= 1.0f / 512.0f;
    right *= 1.0f / 512.0f;
    top *= 1.0f / 448.0f;
    bottom *= 1.0f / 448.0f;
    SetCorners(corners, left, top, right, bottom);
    SetTexCoords(uvs, u, 1.0f);
}

// The frame.
void DinkMeters__GetFrameQuad(DinkMeters* self, DinkMeter* meter, Vec3f* corners, Vec2f* uvs) {
    float left = meter->x;
    float right;
    float width = meter->width;
    if (meter->flip) right = left - width;
    else right = left + width;
    float top = meter->y;
    float bottom = top + meter->height;
    left *= 1.0f / 512.0f;
    right *= 1.0f / 512.0f;
    top *= 1.0f / 448.0f;
    bottom *= 1.0f / 448.0f;
    SetCorners(corners, left, top, right, bottom);
    SetTexCoords(uvs, 1.0f, 1.0f);
}

// The icon, 32 wide, at the far end of the meter.
void DinkMeters__GetIconQuad(DinkMeters* self, DinkMeter* meter, Vec3f* corners, Vec2f* uvs) {
    float x = meter->x;
    float width = 32.0f;
    float left;
    if (meter->flip) left = x + (width * 0.75f - meter->width);
    else left = x + (meter->width - width * 0.75f);
    float right;
    if (meter->flip) right = left - width;
    else right = left + width;
    float top = meter->y;
    float bottom = top + meter->height;
    left *= 1.0f / 512.0f;
    right *= 1.0f / 512.0f;
    top *= 1.0f / 448.0f;
    bottom *= 1.0f / 448.0f;
    SetCorners(corners, left, top, right, bottom);
    SetTexCoords(uvs, 1.0f, 1.0f);
}

// Cell i of the row below the meter, 32 wide.
void DinkMeters__GetCellQuad(DinkMeters* self, DinkMeter* meter, Vec3f* corners, Vec2f* uvs, int i) {
    float x = 0.0f;
    float width = 32.0f;
    x = (float)i * width + meter->x;
    float right = x + width;
    float y = meter->height + meter->y;
    float bottom = y + meter->height;
    float left = x * (1.0f / 512.0f);
    right *= 1.0f / 512.0f;
    float top = y * (1.0f / 448.0f);
    bottom *= 1.0f / 448.0f;
    SetCorners(corners, left, top, right, bottom);
    SetTexCoords(uvs, 1.0f, 1.0f);
}

#ifdef WHOLE_UNIT
// Not in retail: its linker dropped what nothing calls, but kept the constants. The code is a guess: a line of text with the wins.
void DinkMeters__Dropped1(TextItem* text) {
    text->SetPivot(0.0f, 0.5f);
    text->SetPos(50.0f, 10.0f);
    CTextItem__SetTextStyle(text, 32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
}
void DinkMeters__Dropped2(TextItem* text, int wins) { CTextItem__SetText(text, CMenuItem__Printf("Wins:  %i", wins)); }
#endif

// Image with the portrait of the character that the player chose.
int DinkMeters__GetPortraitImage(int player) {
    switch (gGame->characters[player]) {
    case 1: return 4;
    case 2: return 8;
    case 5: return 5;
    case 3: return 7;
    case 4: return 6;
    case 6: return 10;
    case 7: return 9;
    case 8: return 11;
    }
    return kImageFirstPortrait;
}

// Makes the quads of the first meter only, for DinkMeters__ArenaStart.
void DinkMeters__CreateArena(DinkMeters* self) {
    EffectHandle__SelectTextureSet((int)self->textures);
    self->meters[0].x = 200.0f;
    self->meters[0].y = 30.0f;
    int portrait = DinkMeters__GetPortraitImage(0);
    Vec3f corners[4];
    Vec2f uvs[4];
    DinkMeter* meter = &self->meters[0];
    DinkMeters__GetFillQuad(self, meter, corners, uvs);
    self->meters[0].fill = (EffectHandle*)EffectHandle__Create(kImageFill, kMeterGroup, 0x2000, kMeterQuadFlags_DinkMeters2, corners, uvs, 0, -1);
    DinkMeters__GetFrameQuad(self, meter, corners, uvs);
    self->meters[0].frame = (EffectHandle*)EffectHandle__Create(kImageFrame, kMeterGroup, 0x2001, kMeterQuadFlags_DinkMeters2, corners, uvs, 0, -1);
    DinkMeters__GetIconQuad(self, meter, corners, uvs);
    self->meters[0].icon = (EffectHandle*)EffectHandle__Create(portrait, kMeterGroup, 0x2002, kMeterQuadFlags_DinkMeters2, corners, uvs, 0, -1);
    EffectHandle__SetAlpha((int)self->meters[0].fill, 0);
    EffectHandle__SetAlpha((int)self->meters[0].frame, 0x7F);
    EffectHandle__SetAlpha((int)self->meters[0].icon, 0x7F);
}

// Makes the quads of all meters, for DinkMeters__FightStart: two in a level for two players, otherwise three.
void DinkMeters__CreateFight(DinkMeters* self) {
    int count = 3;
    if (gGame->IsTwoPlayerLevel(gWorld->setup->level)) count = 2;
    EffectHandle__SelectTextureSet((int)self->textures);
    for (int i = 0; i < count; i++) {
        int icon = 0;
        switch (i) {
        case 0:
            icon = DinkMeters__GetPortraitImage(0);
            break;
        case 1:
            if (count == 2) icon = DinkMeters__GetPortraitImage(1);
            else icon = kImageSecondIcon;
            break;
        case 2:
            icon = kImageThirdIcon;
            break;
        }
        Vec3f corners[4];
        Vec2f uvs[4];
        DinkMeters__GetFillQuad(self, &self->meters[i], corners, uvs);
        self->meters[i].fill = (EffectHandle*)EffectHandle__Create(kImageFill, kMeterGroup, 0x2000, kMeterQuadFlags_DinkMeters2, corners, uvs, 0, -1);
        DinkMeters__GetFrameQuad(self, &self->meters[i], corners, uvs);
        self->meters[i].frame = (EffectHandle*)EffectHandle__Create(kImageFrame, kMeterGroup, 0x2001, kMeterQuadFlags_DinkMeters2, corners, uvs, 0, -1);
        DinkMeters__GetIconQuad(self, &self->meters[i], corners, uvs);
        self->meters[i].icon = (EffectHandle*)EffectHandle__Create(icon, kMeterGroup, 0x2002, kMeterQuadFlags_DinkMeters2, corners, uvs, 0, -1);
        EffectHandle__SetAlpha((int)self->meters[i].fill, 0);
        EffectHandle__SetAlpha((int)self->meters[i].frame, 0x7F);
        EffectHandle__SetAlpha((int)self->meters[i].icon, 0x7F);
    }
}

// Shows count cells of the given kind, at most four, below the meter of a player.
void DinkMeters__SetCells(DinkMeters* self, int count, int kind, int player) {
    if (count == self->cellCounts[player] && kind == self->cellKinds[player]) return;
    self->cellCounts[player] = count;
    self->cellKinds[player] = kind;
    int i;
    for (i = 0; i < 4; i++) {
        if (self->digits[player][i]) EffectHandle__Release((int)self->digits[player][i]);
    }
    EffectHandle__SelectTextureSet((int)self->textures);
    for (i = 0; i < count; i++) {
        Vec3f corners[4];
        Vec2f uvs[4];
        DinkMeters__GetCellQuad(self, &self->meters[player], corners, uvs, i);
        self->digits[player][i] = (EffectHandle*)EffectHandle__Create(kind + kImageFirstCell, kMeterGroup, 0x2000, kMeterQuadFlags_DinkMeters2, corners, uvs, 0, -1);
    }
}

// Moves the first meter towards its value, by at most 0.1. An empty meter is half transparent, without a fill.
void DinkMeters__UpdateArena(DinkMeters* self) {
    EffectHandle__SelectTextureSet((int)self->textures);
    float change = self->meters[0].value - self->meters[0].shown;
    if (Abs(change) < 1e-7f) return;
    float step = Min(0.1f, Abs(change));
    if (change >= 0.0f) self->meters[0].shown += step;
    else self->meters[0].shown -= step;
    Vec3f corners[4];
    Vec2f uvs[4];
    DinkMeters__GetFillQuad(self, &self->meters[0], corners, uvs);
    EffectHandle__Update((int)self->meters[0].fill, kMeterGroup, 0x2000, kMeterQuadFlags_DinkMeters2, corners, uvs, 0);
    if (self->meters[0].value > 0.0f) {
        EffectHandle__SetAlpha((int)self->meters[0].fill, 0xFF);
        EffectHandle__SetAlpha((int)self->meters[0].frame, 0xFF);
        EffectHandle__SetAlpha((int)self->meters[0].icon, 0xFF);
    } else {
        EffectHandle__SetAlpha((int)self->meters[0].fill, 0);
        EffectHandle__SetAlpha((int)self->meters[0].frame, 0x7F);
        EffectHandle__SetAlpha((int)self->meters[0].icon, 0x7F);
    }
}

// The same for all meters.
void DinkMeters__UpdateFight(DinkMeters* self) {
    int count = 3;
    if (gGame->IsTwoPlayerLevel(gWorld->setup->level)) count = 2;
    EffectHandle__SelectTextureSet((int)self->textures);
    for (int i = 0; i < count; i++) {
        float change = self->meters[i].value - self->meters[i].shown;
        if (Abs(change) < 1e-7f) continue;
        float step = Min(0.1f, Abs(change));
        if (change >= 0.0f) self->meters[i].shown += step;
        else self->meters[i].shown -= step;
        Vec3f corners[4];
        Vec2f uvs[4];
        DinkMeters__GetFillQuad(self, &self->meters[i], corners, uvs);
        EffectHandle__Update((int)self->meters[i].fill, kMeterGroup, 0x2000, kMeterQuadFlags_DinkMeters2, corners, uvs, 0);
        if (self->meters[i].value > 0.0f) {
            EffectHandle__SetAlpha((int)self->meters[i].fill, 0xFF);
            EffectHandle__SetAlpha((int)self->meters[i].frame, 0xFF);
            EffectHandle__SetAlpha((int)self->meters[i].icon, 0xFF);
        } else {
            EffectHandle__SetAlpha((int)self->meters[i].fill, 0);
            EffectHandle__SetAlpha((int)self->meters[i].frame, 0x7F);
            EffectHandle__SetAlpha((int)self->meters[i].icon, 0x7F);
        }
    }
}

// Prepares the two hidden lines of text in the middle of the screen.
void DinkMeters__CreateWhoWon_800F176C(DinkMeters* self) {
    self->title.SetShadow(1, 0xFF, 2, 2);
    self->title.SetColorRGBA8(0xFF, 0xFF, 0xFF, 0xFF);
    self->title.SetScale(1.5f, 1.5f);
    self->title.SetPivot(0.5f, 0.5f);
    self->title.SetPos(320.0f, 200.0f);
    CTextItem__SetTextStyle(&self->title, 32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    self->title.Hide();
    self->subtitle.SetShadow(1, 0xFF, 2, 2);
    self->subtitle.SetColorRGBA8(0xFF, 0xFF, 0xFF, 0xFF);
    self->subtitle.SetPivot(0.5f, 0.5f);
    self->subtitle.SetPos(320.0f, 240.0f);
    CTextItem__SetTextStyle(&self->subtitle, 32.0f, -2.0f, 0.5f, 0.0f, 0.0f);
    self->subtitle.Hide();
}

// Counts the win of a player, 1 or 2, and shows it, with the length of a winning streak below.
void DinkMeters__ShowWhoWon_800F18B4(DinkMeters* self, int player) {
    TextItem* title = &self->title;
    CWorld__CountResult(gWorld, player - 1);
    CTextItem__SetText(title, CMenuItem__Printf("Player %i wins", player));
    int streak = gWorld->numSameResults;
    if (streak > 1) {
        TextItem* subtitle = &self->subtitle;
        CTextItem__SetText(subtitle, CMenuItem__Printf("Player %i has won %i games in a row", player, streak));
        CMenuItem__Show(subtitle);
        CMenuItem__Draw(subtitle);
    }
    CMenuItem__Show(title);
    CMenuItem__Draw(title);
}

}
