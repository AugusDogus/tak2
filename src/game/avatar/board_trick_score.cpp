// The score of the snowboard tricks: the text of a combo, its points, and the saved state of the tracker.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/level.h"
#include "game/snowboard.h"
#include "game/text.h"
#include "game/world.h"
#include "game/inline/helpers.h"

extern "C" {
char gTrickText[0x400];                 // text of the combo
S32 gTrickTextTooLong;                  // the combo is too long for the screen
char gTrickTextPiece[0x80];             // buffer for a piece of the text

// Remarks in place of the text of a combo that is too long.
const char* kTrickRemarks[14] = {
    "I don't even have the words to describe\nthat combo, it was so big.",
    "YOU, yes YOU, YOU are the man.\nEr...the boy.  Er...the Tak.",
    "Could you go bigger next time?\nA million trick combo just isn't enough.",
    "Sorry, I lost count",
    "That should be illegal!",
    "You landed that?",
    "You've got to be kidding...",
    "and they said it couldn't be done...",
    "Chairman of the Board!",
    "Feeling dizzy?",
    "Do not try that at home",
    "spec-Tak-ular!",
    "Where's my camera?",
    "Can I have your autograph?"
};
const char* kTrickRemarkRunning = "Sweet Juju!";  // while the combo still runs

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
    strcpy(gTrickText, "");
    gTrickTextTooLong = 0;
}

// Appends to the text of the combo.
void TrickText__Append(const char* s)
{
    char* text = gTrickText;
    unsigned length = strlen(s);
    length += strlen(text);
    if (length > sizeof(gTrickText)) gTrickTextTooLong = 1;
    if (!gTrickTextTooLong) strcat(text, s);
}

// A random remark in place of a text that is too long.
const char* TrickText__GetRandomRemark() { return kTrickRemarks[Rand__RangeInt((int*)&gRandom.seed, 1, 14) - 1]; }

// The text of the combo. The parameter is not used.
char* TrickText__Get(int final) { return gTrickText; }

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

// Computes the score of the combo in self->holds and shows it with the names of its tricks; returns the score. A grind ends
// a group, and the rotation is counted for each group: about x and y in half turns, about z (the flips) in whole turns.
// final: the combo is over. landed: the points count, otherwise the text turns red.
extern "C" int AvatarTrickTracker__ScoreCombo(AvatarTrickTracker* self, int landed, int final, TrickResult* out)
{
    char* buf = gTrickTextPiece;
    TrickHold* n;
    TrickHold* added = 0;
    int doneX = 0, doneY = 0, doneZ = 0;
    int score = 0;
    float tricks = 0.0f;
    TrickText__Clear();
    int total = 0;
    for (n = (TrickHold*)self->holds; n; n = n->next) {
        if (n->trick && n->trick->kind == TRICK_RAIL && n->time > 0.0f) {
            // The rotation after the grind, if nothing follows it yet.
            if (!n->next) {
                TrickHold* t = new TrickHold;
                memset(t, 0, sizeof(TrickHold));
                t->feathers = self->feathersCollected;
                t->from.x = n->to.x;
                t->from.y = n->to.y;
                t->from.z = n->to.z;
                t->to.x = n->to.x;
                t->to.y = n->to.y;
                t->to.z = n->to.z;
                n->next = t;
                added = t;
            }
        } else {
            n->from.x = n->to.x;
            n->from.y = n->to.y;
            n->from.z = n->to.z;
        }
        if (final) {
            n->to.x = 31337.0f;
            n->to.y = 31337.0f;
            n->to.z = 31337.0f;
        }
    }
    TrickHold* end;
    for (TrickHold* first = (TrickHold*)self->holds; first; first = end->next) {
        end = first;
        while (end->next && (!end->trick || end->trick->kind != TRICK_RAIL)) end = end->next;
        strcpy(buf, "");
        int sumZ = 0, sumY = 0, sumX = 0;
        n = first;
        while (1) {
            int d = (int)TrickScore__Difference((float)doneX, n->from.x);
            sumX += d;
            doneX += d;
            d = (int)TrickScore__Difference((float)doneY, n->from.y);
            sumY += d;
            doneY += d;
            d = (int)TrickScore__Difference((float)doneZ, n->from.z);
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
                    if (n->trick->kind == TRICK_GRAB) {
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
        int feathers = self->feathersCollected - ((TrickHold*)self->holds)->feathers;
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
        if (height > self->text->GetTextHeight() + 5.0f) gTrickTextTooLong = 1;
        total = (int)((float)score * TrickScore__GetFactor((float)feathers * 0.25f + tricks));
        if (gTrickTextTooLong) {
            if (final) strcpy(gTrickText, TrickText__GetRandomRemark());
            else strcpy(gTrickText, kTrickRemarkRunning);
        }
        if (feathers > 0) {
            int multiplier = 1;
            sprintf(buf, "\n%d + %d Feathers", total, feathers);
            strcat(gTrickText, buf);
            if (total >= self->multiplier4Score) multiplier = 4;
            else if (total >= self->multiplier3Score) multiplier = 3;
            else if (total >= self->multiplier2Score) multiplier = 2;
            if (multiplier > 1) {
                sprintf(buf, " (x %d)", multiplier);
                strcat(gTrickText, buf);
                if (final) {
                    int extra = feathers * (multiplier - 1);
                    out->feathers = extra;
                    if (landed) self->feathers += extra;
                }
            }
        } else {
            sprintf(buf, "\n%d  ", total);
            strcat(gTrickText, buf);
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
    Vec3f goalAngles;                       // 0x0C
    Words unk_38;                       // 0x18
    S32 feathersCollected;                         // 0x28
    Vec3f lastTurn;                      // 0x2C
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
        record->goalAngles.x = self->goalAngles.x; record->goalAngles.y = self->goalAngles.y; record->goalAngles.z = self->goalAngles.z;
        record->unk_38 = *(TrickTrackerRecord::Words*)&self->rotation;
        record->feathersCollected = self->feathersCollected;
        record->lastTurn.x = self->lastTurn.x; record->lastTurn.y = self->lastTurn.y; record->lastTurn.z = self->lastTurn.z;
        record->total = self->total;
        record->record = self->record;
        record->feathers = self->feathers;
    } else {
        self->angles.x = record->angles.x; self->angles.y = record->angles.y; self->angles.z = record->angles.z;
        self->goalAngles.x = record->goalAngles.x; self->goalAngles.y = record->goalAngles.y; self->goalAngles.z = record->goalAngles.z;
        *(TrickTrackerRecord::Words*)&self->rotation = record->unk_38;
        self->feathersCollected = record->feathersCollected;
        self->lastTurn.x = record->lastTurn.x; self->lastTurn.y = record->lastTurn.y; self->lastTurn.z = record->lastTurn.z;
        self->total = record->total;
        self->record = record->record;
        self->feathers = record->feathers;
    }
}
}
