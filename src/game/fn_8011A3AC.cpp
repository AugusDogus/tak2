#include "port/types.h"
struct Row { S32 f0, power; GP(char) model; GP(char) anim1; GP(char) anim2; GP(char) anim3; S32 map; };
struct Key { S32 a, b; };
struct File { Key key; };
struct Model {
    char p0[0xc]; S32 fc; char p10[0x6c]; S32 f7c; char p80[0x30]; char fb0[0x18]; GP(char) owner; char pcc[0x34];
    GP(Model) self; char p104[4]; char f108[0x14]; char f11c[0x58]; S32 f174; char p178[0x30]; Key key; char p1b0[0x10];
    S32 f1c0; char p1c4[8];
};
struct Entry { S32 loaded; GP(Model) model; GP(char) skel; };
struct Models { GP(char) o; GP(char) dir; Entry e[17]; };
struct FileSys { GP(char) dir; };
extern "C" {
extern FileSys gDataPath[];             // file system (+0 current directory)
extern Row lbl_80376308[];               // model table (0x1c bytes per entry)
void fn_8011A2B4(char* out, const char* dir, const char* name);   // joins a directory and a file name
char* strcat(char*, const char*);   // strcat
char* strcpy(char*, const char*);   // strcpy
void* MemAlloc(int, int);             // allocate
int fn_801BD5C4(File*, Model*, char*, int);
int fn_801C035C(File*, char*);
File* Model__FindLoaded(char*);                // loaded file by name
int LoadContext__SetBasePath(FileSys*, const char* path);      // set the current directory
File* fn_801CB364(FileSys*, const char*, int, int);   // load a file
int LoadContext__LoadActorMotion(FileSys*, Model*, char*, char*, int, char*, int);
char* BoneChainSet__CreateFromModel(Model*);               // instance of a model record
void BoneChainSet__SetupAll(char*);
void fn_802B01AC(char*, float);
int AnimMixer__Create(int, int);
void* memset(void*, int, unsigned);
}
static inline void GetDir(char* d) { strcpy(d, gDataPath->dir); }
// Loads the model of held item `idx` for the player's item holder (s; +0 player, +4 player directory; three words per
// item at s+8: loaded flag, model, instance): the item table gives the model and three animation names, built per
// player kind by fn_8011A2B4; the model file is found or loaded from the root directory, a 0x1cc-byte model record
// is set up from it and its animations registered. The current directory is restored afterwards.
extern "C" void fn_8011A3AC(Models* s, int idx)
{
    PORT_TEMP0(char, saved[256]);
    s->e[idx].loaded = 1;
    GetDir(saved);
    LoadContext__SetBasePath(gDataPath, "");
    char model[256] = "";
    char anim1[256] = "";
    char anim2[256] = "";
    char anim3[256] = "";
    fn_8011A2B4(model, s->dir, lbl_80376308[idx].model);
    fn_8011A2B4(anim1, s->dir, lbl_80376308[idx].anim1);
    fn_8011A2B4(anim2, s->dir, lbl_80376308[idx].anim2);
    fn_8011A2B4(anim3, s->dir, lbl_80376308[idx].anim3);
    PORT_TEMP0(char, path[256]);
    strcpy(path, model);
    strcat(path, ".dbl");
    File* file = Model__FindLoaded(path);
    if (!file) {
        file = fn_801CB364(gDataPath, path, 0, 0);
        if (!file) {
            LoadContext__SetBasePath(gDataPath, saved);
            return;
        }
        fn_801C035C(file, path);
    }
    s->e[idx].model = (Model*)MemAlloc(sizeof(Model), 8);
    memset(s->e[idx].model, 0, sizeof(Model));
    fn_801BD5C4(file, s->e[idx].model, s->e[idx].model->fb0, 0);
    s->e[idx].model->key = file->key;
    s->e[idx].model->f1c0 = s->e[idx].model->f7c;
    s->e[idx].model->owner = s->o;
    s->e[idx].model->self = s->e[idx].model;
    if (s->e[idx].model->fc) s->e[idx].model->f174 = AnimMixer__Create(7, s->e[idx].model->fc);
    else s->e[idx].model->f174 = 0;
    s->e[idx].skel = BoneChainSet__CreateFromModel(s->e[idx].model);
    if (s->e[idx].skel) BoneChainSet__SetupAll(s->e[idx].skel);
    fn_802B01AC(s->e[idx].model->f108, 1.0f);
    fn_802B01AC(s->e[idx].model->f11c, 1.0f);
    LoadContext__LoadActorMotion(gDataPath, s->e[idx].model, anim1, anim2, 0xffff, anim3, 0xffff);
    LoadContext__SetBasePath(gDataPath, saved);
}
