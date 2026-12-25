// The score of the snowboard tricks: the text of a combo, its points, and the saved state of the tracker.
#define OWNS_801795D8
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/level.h"
#include "game/offset.h"
#include "game/text.h"
#include "game/world.h"

// AvatarTrick::kind
enum {
    TRICK_BUTTONS = 0,                  // lasts while its buttons are held
    TRICK_GRIND = 5                     // on a rail
};

struct AvatarTrick {
    char name[0x14];
    S32 kind;
    char unk_18[0x50];
    S32 points;                         // 0x68, per second
};

// A part of the running combo, an element of AvatarTrickTracker::holds: a trick, or only a rotation if trick is null.
struct TrickHold {
    GP(AvatarTrick) trick;
    F32 time;                           // seconds that the trick has lasted
    Vec3f start;                        // 0x08, rotation about the three axes in degrees, at the start and now
    Vec3f angles;                       // 0x14
    S32 feathers;                       // 0x20, AvatarTrickTracker::unk_4C at the start
    GP(TrickHold) next;                 // 0x24
};

// What the tracker reports to the board.
struct TrickResult {
    U32 flags;
    S32 trick;
    S32 score;
    F32 bounce;
    S32 feathers;                       // extra feathers for the multiplier
};

extern "C" {
extern char lbl_803C6F28[0x400];        // text of the combo
extern S32 lbl_80405C5C;                // the combo is too long for the screen
extern char lbl_803C7328[0x98];         // buffer for a piece of the text
extern char* lbl_803A36D8[];            // 14 remarks on a combo that is too long
extern char* lbl_80405198;              // "Sweet Juju!"
extern S32 lbl_80405F88;                // random seed

float TrickScore__Difference(float from, float to);
int TrickScore__DegreesToTurns(int degrees);
int TrickScore__DegreesToHalfTurns(int degrees);
void TrickText__Clear();
void TrickText__Append(const char* s);
char* TrickText__GetRandomRemark();
char* TrickText__Get(int final);
float TrickScore__GetFactor(float tricks);
int AvatarTrickTracker__GetSaveSize(AvatarTrickTracker* self);

float TrickScore__Difference(float from, float to) { return to - from; }

// Rounds degrees to whole turns.
int TrickScore__DegreesToTurns(int degrees)
{
    int turns;
    if (degrees < 0) turns = (degrees - 180) / 360;
    else turns = (degrees + 180) / 360;
    return turns;
}

// Rounds degrees to half turns.
int TrickScore__DegreesToHalfTurns(int degrees)
{
    int halfTurns;
    if (degrees < 0) halfTurns = (degrees - 90) / 180;
    else halfTurns = (degrees + 90) / 180;
    return halfTurns;
}

// Empties the text of the combo.
void TrickText__Clear()
{
    strcpy(lbl_803C6F28, "");
    lbl_80405C5C = 0;
}

// Appends to the text of the combo.
void TrickText__Append(const char* s)
{
    char* text = lbl_803C6F28;
    unsigned length = strlen(s);
    length += strlen(text);
    if (length > sizeof(lbl_803C6F28)) lbl_80405C5C = 1;
    if (!lbl_80405C5C) strcat(text, s);
}

// A random remark in place of a text that is too long.
char* TrickText__GetRandomRemark() { return lbl_803A36D8[Rand__RangeInt((int*)&lbl_80405F88, 1, 14) - 1]; }

// The text of the combo. The parameter is not used.
char* TrickText__Get(int final) { return lbl_803C6F28; }

// Factor of the score for the number of tricks in the combo.
float TrickScore__GetFactor(float tricks)
{
    if (tricks < 1.0f) {
        tricks += 0.5f;
    } else if (tricks < 6.0f) {
        tricks = (tricks - 1.0f) * 0.2f;
        tricks = tricks * 1.5f + 1.5f;
    } else {
        tricks *= 0.5f;
    }
    return tricks;
}
}

static inline int IAbs(int x) { return (int)__builtin_fabs(x); }

// Computes the score of the combo in self->holds and shows it with the names of its tricks; returns the score. A grind ends
// a group, and the rotation is counted for each group: about x and y in half turns, about z (the flips) in whole turns.
// final: the combo is over. landed: the points count, otherwise the text turns red.
extern "C" int AvatarTrickTracker__ScoreCombo(AvatarTrickTracker* self, int landed, int final, TrickResult* out)
{
    char* buf = lbl_803C7328;
    TrickHold* n;
    TrickHold* added = 0;
    int doneX = 0, doneY = 0, doneZ = 0;
    int score = 0;
    float tricks = 0.0f;
    TrickText__Clear();
    int total = 0;
    for (n = (TrickHold*)self->holds; n; n = n->next) {
        if (n->trick && n->trick->kind == TRICK_GRIND && n->time > 0.0f) {
            // The rotation after the grind, if nothing follows it yet.
            if (!n->next) {
                TrickHold* t = new TrickHold;
                memset(t, 0, sizeof(TrickHold));
                t->feathers = self->unk_4C;
                t->start.x = n->angles.x;
                t->start.y = n->angles.y;
                t->start.z = n->angles.z;
                t->angles.x = n->angles.x;
                t->angles.y = n->angles.y;
                t->angles.z = n->angles.z;
                n->next = t;
                added = t;
            }
        } else {
            n->start.x = n->angles.x;
            n->start.y = n->angles.y;
            n->start.z = n->angles.z;
        }
        if (final) {
            n->angles.x = 31337.0f;
            n->angles.y = 31337.0f;
            n->angles.z = 31337.0f;
        }
    }
    TrickHold* end;
    for (TrickHold* first = (TrickHold*)self->holds; first; first = end->next) {
        end = first;
        while (end->next && (!end->trick || end->trick->kind != TRICK_GRIND)) end = end->next;
        strcpy(buf, "");
        int sumZ = 0, sumY = 0, sumX = 0;
        n = first;
        while (1) {
            int d = (int)TrickScore__Difference((float)doneX, n->start.x);
            sumX += d;
            doneX += d;
            d = (int)TrickScore__Difference((float)doneY, n->start.y);
            sumY += d;
            doneY += d;
            d = (int)TrickScore__Difference((float)doneZ, n->start.z);
            sumZ += d;
            doneZ += d;
            if (n == end) break;
            n = n->next;
        }
        // Half turns about each axis, and the axis with the fewest of them.
        int count = 0;
        int x = TrickScore__DegreesToHalfTurns(sumX);
        int y = TrickScore__DegreesToHalfTurns(sumY);
        int z = TrickScore__DegreesToTurns(sumZ) * 2;
        if (x) count++;
        if (y) count++;
        if (z) count++;
        int axis = -1;
        int half = 500;
        if (IAbs(x) < half && x) {
            half = IAbs(x);
            axis = 0;
        }
        if (IAbs(y) < half && y) {
            half = IAbs(y);
            axis = 1;
        }
        if (IAbs(z) < half && z) {
            half = IAbs(z);
            axis = 2;
        }
        if (axis == -1) half = 0;
        int any = 0;
        if (half) any = 1;
        for (n = first; n; n = n->next) {
            if (n->trick && n->time > 0.0f) any = 1;
            if (n == end) break;
        }
        if (any && first != (TrickHold*)self->holds) TrickText__Append(" + ");
        if ((first->trick && first->time > 0.0f) || count) {
            if (count == 2) {
                // Turns about two axes at once: a "Misty", with an odd half turn on its own before it.
                if (half & 1) {
                    sprintf(buf, "%d + ", half * 180);
                    score += half * 100;
                    TrickText__Append(buf);
                    if (y > 0) y--;
                    else y++;
                    half--;
                    if (half == 0) {
                        count--;
                        axis = 2;
                        half = IAbs(z);
                    }
                }
                if (count == 2) {
                    tricks += (float)half * 0.5f;
                    sprintf(buf, "Misty %d ", half * 180);
                    TrickText__Append(buf);
                    score += half * 400;
                    if (x >= half) x -= half;
                    if (x <= -half) x += half;
                    if (y >= half) y -= half;
                    if (y <= -half) y += half;
                    if (z >= half) z -= half;
                    if (z <= -half) z += half;
                    count = 0;
                    if (x) {
                        axis = 0;
                        count++;
                        half = IAbs(x);
                    }
                    if (y) {
                        axis = 1;
                        count++;
                        half = IAbs(y);
                    }
                    if (z) {
                        axis = 2;
                        count++;
                        half = IAbs(z);
                    }
                    if (count) TrickText__Append("+ ");
                }
            }
            if (count == 1) {
                tricks += (float)half * 0.5f;
                if (axis == 2) {
                    if (half > 1) {
                        strcpy(buf, "");
                        int back = z >= 0;
                        if (half > 9) {
                            sprintf(buf, "Insane %d ", half * 180);
                            score += half * 800;
                        } else if (half > 7) {
                            strcpy(buf, "Quadruple ");
                            score += half * 600;
                        } else if (half > 5) {
                            strcpy(buf, "Triple ");
                            score += half * 500;
                        } else if (half > 3) {
                            strcpy(buf, "Double ");
                            score += half * 350;
                        } else {
                            score += half * 300;
                        }
                        if (back) strcat(buf, "Backflip ");
                        else strcat(buf, "Frontflip ");
                    }
                } else {
                    sprintf(buf, "%d ", half * 180);
                    score += half * 200;
                }
                TrickText__Append(buf);
            }
            // The tricks. Only the first one with buttons counts for the factor.
            int more = 0;
            int bonus = 1;
            for (n = first; n; n = n->next) {
                if (n->trick && n->time > 0.0f) {
                    if (n->trick->kind == TRICK_BUTTONS) {
                        if (bonus > 0) {
                            tricks += 1.0f;
                            bonus--;
                        }
                    } else {
                        tricks += 1.0f;
                    }
                    score += (int)((float)n->trick->points * n->time);
                    if (more) TrickText__Append(" + ");
                    TrickText__Append(n->trick->name);
                    more = 1;
                }
                if (n == end) break;
            }
        }
    }
    if (strlen(TrickText__Get(final))) {
        int feathers = self->unk_4C - ((TrickHold*)self->holds)->feathers;
        delete self->text;
        self->text = new TextItem;
        if (!landed) self->text->SetColorRGBA8(255, 32, 32, 255);
        else if (final) self->text->SetColorRGBA8(32, 255, 32, 255);
        else self->text->SetColorRGBA8(255, 255, 32, 255);
        self->text->SetShadow(1, 255, 2, 2);
        self->text->SetScale(0.7f, 0.7f);
        self->text->SetPivot(0.5f, 0.5f);
        self->text->SetWrapWidth(545.0f);
        if (gGame->IsTwoPlayerLevel(gWorld->setup->level))
            self->text->SetPos(160.0f, (float)(U32)self->owner->avatar->playerIndex * 240.0f + 160.0f);
        else self->text->SetPos(320.0f, (float)(U32)self->owner->avatar->playerIndex * 240.0f + 160.0f);
        self->text->SetText(TrickText__Get(final));
        self->text->SetJustify(0.5f);
        // More than two lines are too long.
        float height = self->text->GetTextHeight();
        self->text->SetText("1\n2");
        if (height > self->text->GetTextHeight() + 5.0f) lbl_80405C5C = 1;
        total = (int)((float)score * TrickScore__GetFactor((float)feathers * 0.25f + tricks));
        if (lbl_80405C5C) {
            if (final) strcpy(lbl_803C6F28, TrickText__GetRandomRemark());
            else strcpy(lbl_803C6F28, lbl_80405198);
        }
        if (feathers > 0) {
            int multiplier = 1;
            sprintf(buf, "\n%d + %d Feathers", total, feathers);
            strcat(lbl_803C6F28, buf);
            if (total >= self->multiplier4Score) multiplier = 4;
            else if (total >= self->multiplier3Score) multiplier = 3;
            else if (total >= self->multiplier2Score) multiplier = 2;
            if (multiplier > 1) {
                sprintf(buf, " (x %d)", multiplier);
                strcat(lbl_803C6F28, buf);
                if (final) {
                    int extra = feathers * (multiplier - 1);
                    out->feathers = extra;
                    if (landed) self->feathers += extra;
                }
            }
        } else {
            sprintf(buf, "\n%d  ", total);
            strcat(lbl_803C6F28, buf);
        }
        self->text->SetText(TrickText__Get(final));
        self->text->Draw();
        self->labelTime = 0.0f;
        delete self->label;
        self->label = 0;
    } else if (final) {
        delete self->text;
        self->text = 0;
    }
    if (!final && added) {
        TrickHold* p = (TrickHold*)self->holds;
        while (p && p->next != added) p = p->next;
        p->next = 0;
        delete added;
    }
    if (final && landed) {
        if (total > self->record) self->record = total;
        self->total += total;
    }
    return total;
}

// What the tracker writes into a saved game.
struct TrickTrackerRecord {
    struct Words { S32 a, b, c, d; };

    Vec3f angles;
    Vec3f unk_14;                       // 0x0C
    Words unk_38;                       // 0x18
    S32 unk_4C;                         // 0x28
    Vec3f unk_168;                      // 0x2C
    S32 total;                          // 0x38
    S32 record;
    S32 feathers;
};

extern "C" {
// Size of the save record in bytes.
int AvatarTrickTracker__GetSaveSize(AvatarTrickTracker* self) { return sizeof(TrickTrackerRecord); }

// Writes the record or, if save is 0, reads it.
void AvatarTrickTracker__Save(AvatarTrickTracker* self, TrickTrackerRecord* record, int save)
{
    AvatarTrickTracker__GetSaveSize(self);
    if (save) {
        record->angles.x = self->angles.x; record->angles.y = self->angles.y; record->angles.z = self->angles.z;
        record->unk_14.x = self->unk_14.x; record->unk_14.y = self->unk_14.y; record->unk_14.z = self->unk_14.z;
        record->unk_38 = OFF(TrickTrackerRecord::Words, self, 0x38);
        record->unk_4C = self->unk_4C;
        record->unk_168.x = self->unk_168; record->unk_168.y = self->unk_16C; record->unk_168.z = self->unk_170;
        record->total = self->total;
        record->record = self->record;
        record->feathers = self->feathers;
    } else {
        self->angles.x = record->angles.x; self->angles.y = record->angles.y; self->angles.z = record->angles.z;
        self->unk_14.x = record->unk_14.x; self->unk_14.y = record->unk_14.y; self->unk_14.z = record->unk_14.z;
        OFF(TrickTrackerRecord::Words, self, 0x38) = record->unk_38;
        self->unk_4C = record->unk_4C;
        self->unk_168 = record->unk_168.x; self->unk_16C = record->unk_168.y; self->unk_170 = record->unk_168.z;
        self->total = record->total;
        self->record = record->record;
        self->feathers = record->feathers;
    }
}
}
