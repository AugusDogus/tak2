#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Text {
    char pad[0x198];
    virtual ~Text();                                     // 0
    VS5(a)
    virtual void Refresh();                              // 6
    VS8(b) VS4(c)
    virtual void SetPos(float x, float y);               // 19
    VS3(d)
    virtual void SetScale(float x, float y);             // 23
    VS3(e)
    virtual void SetAnchor(float x, float y);            // 27
    VS4(f)
    virtual void SetColour(int r, int g, int b, int a);  // 32
    VS8(g) VS8(h) VS8(i) VS4(j)
    virtual void Init(int a, int b, int c, int d);       // 61
    VS8(k) VS8(l) VS8(m) VS8(n) VS8(o)
    virtual void SetText(const char* s);                 // 102
    VS8(p) VS1(q)
    virtual float Width();                               // 112
    VS8(r) VS3(s)
    virtual void SetFade(float v);                       // 124
    VS1(t)
    virtual void SetWrap(float w);                       // 126
};
struct Trick {
    char name[0x14];
    S32 kind;                            // +0x14: 0 = button combo, 5 = spin
    char pad18[0x68 - 0x18];
    S32 points;                          // +0x68
};
// one entry of the running combo: a trick and the rotation (degrees) while it lasted
struct Node {
    GP(Trick) trick;
    F32 weight;
    F32 x0, y0, z0;                      // +0x08 start
    F32 x, y, z;                         // +0x14 now
    S32 time;                            // +0x20
    GP(Node) next;                       // +0x24
};
struct Player { char pad0[0x60fc]; U32 screen; };
struct Owner { GP(Player) player; };
struct Tracker {
    char pad0[0x20];
    GP(Owner) owner;                     // +0x20
    char pad24[0x2c - 0x24];
    GP(Text) text;                       // +0x2c
    GP(Text) label;                      // +0x30
    F32 labelTime;                       // +0x34
    char pad38[0x4c - 0x38];
    S32 time;                            // +0x4c
    S32 good, great, best;               // +0x50 score limits of the multipliers 2, 3, 4
    char pad5c[0x164 - 0x5c];
    GP(Node) head;                       // +0x164
    char pad168[0x174 - 0x168];
    S32 total, record, feathers;         // +0x174
};
struct Result { U32 flags; S32 r[3]; S32 feathers; };
struct LevelRow { char pad0[0x20]; U32 flags; char pad24[0x34 - 0x24]; };
struct Level { S32 f0; S32 cur; };
struct World { char pad[0x3a0]; GP(Level) level; };
struct Options { char pad[0xf0]; S32 split; };
extern "C" {
extern char lbl_803C7328[], lbl_803C6F28[];      // scratch line, text of the combo
extern GP(char) lbl_80405198;                    // text shown when the combo is too long
extern S32 lbl_80405C5C;                         // combo text too long
extern LevelRow gLevels[];
extern GP(World) gWorld;
extern GP(Options) gGame;
void* Heap_New(unsigned);                     // new
void Heap_Delete(void*);                         // delete
void* fn_80190B8C(void*, int, unsigned);         // memset
void fn_80179680();                              // clear the text
float fn_801795D8(float from, float to);
int fn_80179630(int);                            // degrees to half turns
int fn_801795E0(int);                            // degrees to turns
void fn_8017969C(const char*);                   // append to the text
char* fn_80179750(int);                          // the text
int strlen(const char*);                    // strlen
char* fn_80179708();                             // random name for a huge combo
float fn_8017975C(float);                        // multiplier
int sprintf(char*, const char*, ...);        // sprintf
char* strcat(char*, const char*);           // strcat
char* strcpy(char*, const char*);           // strcpy
Text* CTextItem_ctor(void*);                        // text widget constructor
char* strcpy(char*, const char*);
}
static inline int IAbs(int x) { return (int)__builtin_fabs(x); }
static inline bool Split(Options* o)
{
    U32 f = gLevels[gWorld->level->cur].flags;
    bool r = false;
    if ((f & 0x10) || (o->split && (f & 0x40))) r = true;
    return r;
}
// Tally the score of one scripted combo (list at +0x164): accumulate per group the rotation about three axes, print the
// group's name pieces and bonus strings, compute the weighted total with the time bonus and show it in a text widget at
// +0x2c (commit != 0 adds the totals in +0x174/+0x178/+0x17c, landed selects the colour).
extern "C" int fn_801797C4(Tracker* s, int landed, int commit, Result* out)
{
    char* buf = lbl_803C7328;
    Node* n;
    Node* last = 0;
    int ox = 0, oy = 0, oz = 0;
    int score = 0;
    float base = 0.0f;
    fn_80179680();
    int total = 0;
    for (n = s->head; n; n = n->next) {
        if (n->trick && n->trick->kind == 5 && !(n->weight <= 0.0f)) {
            if (!n->next) {
                Node* t = (Node*)Heap_New(sizeof(Node));
                fn_80190B8C(t, 0, sizeof(Node));
                t->time = s->time;
                t->x0 = n->x;
                t->y0 = n->y;
                t->z0 = n->z;
                t->x = n->x;
                t->y = n->y;
                t->z = n->z;
                n->next = t;
                last = t;
            }
        } else {
            n->x0 = n->x;
            n->y0 = n->y;
            n->z0 = n->z;
        }
        if (commit) {
            n->x = 31337.0f;
            n->y = 31337.0f;
            n->z = 31337.0f;
        }
    }
    Node* end;
    for (Node* cur = s->head; cur; cur = end->next) {
        end = cur;
        while (end->next && (!end->trick || end->trick->kind != 5)) end = end->next;
        strcpy(buf, "");
        int sz = 0, sy = 0, sx = 0;
        n = cur;
        while (1) {
            int d = (int)fn_801795D8((float)ox, n->x0);
            sx += d;
            ox += d;
            d = (int)fn_801795D8((float)oy, n->y0);
            sy += d;
            oy += d;
            d = (int)fn_801795D8((float)oz, n->z0);
            sz += d;
            oz += d;
            if (n == end) break;
            n = n->next;
        }
        int count = 0;
        int ax = fn_80179630(sx);
        int ay = fn_80179630(sy);
        int az = fn_801795E0(sz) * 2;
        if (ax) count++;
        if (ay) count++;
        if (az) count++;
        int axis = -1;
        int half = 500;
        if (IAbs(ax) < half && ax) {
            half = IAbs(ax);
            axis = 0;
        }
        if (IAbs(ay) < half && ay) {
            half = IAbs(ay);
            axis = 1;
        }
        if (IAbs(az) < half && az) {
            half = IAbs(az);
            axis = 2;
        }
        if (axis == -1) half = 0;
        int any = 0;
        if (half) any = 1;
        for (n = cur; n; n = n->next) {
            if (n->trick && !(n->weight <= 0.0f)) any = 1;
            if (n == end) break;
        }
        if (any && cur != s->head) fn_8017969C(" + ");
        if ((cur->trick && cur->weight > 0.0f) || count) {
            if (count == 2) {
                if (half & 1) {
                    sprintf(buf, "%d + ", half * 180);
                    score += half * 100;
                    fn_8017969C(buf);
                    if (ay > 0) ay--;
                    else ay++;
                    half--;
                    if (half == 0) {
                        count--;
                        axis = 2;
                        half = IAbs(az);
                    }
                }
                if (count == 2) {
                    base += (float)half * 0.5f;
                    sprintf(buf, "Misty %d ", half * 180);
                    fn_8017969C(buf);
                    score += half * 400;
                    if (ax >= half) ax -= half;
                    if (ax <= -half) ax += half;
                    if (ay >= half) ay -= half;
                    if (ay <= -half) ay += half;
                    if (az >= half) az -= half;
                    if (az <= -half) az += half;
                    count = 0;
                    if (ax) {
                        axis = 0;
                        count++;
                        half = IAbs(ax);
                    }
                    if (ay) {
                        axis = 1;
                        count++;
                        half = IAbs(ay);
                    }
                    if (az) {
                        axis = 2;
                        count++;
                        half = IAbs(az);
                    }
                    if (count) fn_8017969C("+ ");
                }
            }
            if (count == 1) {
                base += (float)half * 0.5f;
                if (axis == 2) {
                    if (half > 1) {
                        strcpy(buf, "");
                        int back = az >= 0;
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
                fn_8017969C(buf);
            }
            int more = 0;
            int bonus = 1;
            for (n = cur; n; n = n->next) {
                if (n->trick && !(n->weight <= 0.0f)) {
                    if (n->trick->kind == 0) {
                        if (bonus > 0) {
                            base += 1.0f;
                            bonus--;
                        }
                    } else {
                        base += 1.0f;
                    }
                    score += (int)((float)n->trick->points * n->weight);
                    if (more) fn_8017969C(" + ");
                    fn_8017969C(n->trick->name);
                    more = 1;
                }
                if (n == end) break;
            }
        }
    }
    if (strlen(fn_80179750(commit))) {
        int feathers = s->time - s->head->time;
        delete s->text;
        s->text = CTextItem_ctor(Heap_New(0x1ec));
        if (!landed) s->text->SetColour(0xff, 0x20, 0x20, 0xff);
        else if (commit) s->text->SetColour(0x20, 0xff, 0x20, 0xff);
        else s->text->SetColour(0xff, 0xff, 0x20, 0xff);
        s->text->Init(1, 0xff, 2, 2);
        s->text->SetScale(0.7f, 0.7f);
        s->text->SetAnchor(0.5f, 0.5f);
        s->text->SetWrap(545.0f);
        if (Split(gGame)) s->text->SetPos(160.0f, (float)s->owner->player->screen * 240.0f + 160.0f);
        else s->text->SetPos(320.0f, (float)s->owner->player->screen * 240.0f + 160.0f);
        s->text->SetText(fn_80179750(commit));
        s->text->SetFade(0.5f);
        float width = s->text->Width();
        s->text->SetText("1\n2");
        if (!(width <= s->text->Width() + 5.0f)) lbl_80405C5C = 1;
        total = (int)((float)score * fn_8017975C((float)feathers * 0.25f + base));
        if (lbl_80405C5C) {
            if (commit) strcpy(lbl_803C6F28, fn_80179708());
            else strcpy(lbl_803C6F28, lbl_80405198);
        }
        if (feathers > 0) {
            int grade = 1;
            sprintf(buf, "\n%d + %d Feathers", total, feathers);
            strcat(lbl_803C6F28, buf);
            if (total >= s->best) grade = 4;
            else if (total >= s->great) grade = 3;
            else if (total >= s->good) grade = 2;
            if (grade > 1) {
                sprintf(buf, " (x %d)", grade);
                strcat(lbl_803C6F28, buf);
                if (commit) {
                    int extra = feathers * (grade - 1);
                    out->feathers = extra;
                    if (landed) s->feathers += extra;
                }
            }
        } else {
            sprintf(buf, "\n%d  ", total);
            strcat(lbl_803C6F28, buf);
        }
        s->text->SetText(fn_80179750(commit));
        s->text->Refresh();
        s->labelTime = 0.0f;
        delete s->label;
        s->label = 0;
    } else if (commit) {
        delete s->text;
        s->text = 0;
    }
    if (!commit && last) {
        Node* p = s->head;
        while (p && p->next != last) p = p->next;
        p->next = 0;
        Heap_Delete(last);
    }
    if (commit && landed) {
        if (total > s->record) s->record = total;
        s->total += total;
    }
    return total;
}
