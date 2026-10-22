// ppcdiff-run: PPC_SEEDSTUB=1
struct Vec3f { float x, y, z; };
struct Name { const char* s; };
struct Quad { Vec3f v[4]; };
struct Batch {
    char pad[0x48];
    char** layers;                       // +0x48 one text layer per player
    int nLayers;                         // +0x4c
};
extern "C" {
extern Batch lbl_803D6F84;
extern char* lbl_803D6FCC;               // = lbl_803D6F84.layers
int fn_801BCFE4(void);                   // player count
void fn_8029F9D8(char*);                 // destroy layer
void fn_801BAC74(char*);                 // free
char* fn_801BA0CC(int, int);             // aligned alloc
const char** fn_801BCFFC(int);           // player name
char* fn_8029F2E4(int, int, int, int, Vec3f*, int, Name, int);   // create sprite  // in a5=12
float fn_801BD02C(int);                  // player text scale
int fn_8029F760(char*, int, Quad**, int, int);   // sprite buffers  // out a3=1
}
// ppcdiff-run: PPC_RET=fn_801BCFE4=2,fn_801BA0CC=0x92200000,fn_801BCFFC=0x92300000,fn_8029F2E4=0x92400000 PPC_RETFSEQ=fn_801BD02C=0x3f000000/0x3b000000 PPC_AFTER=fn_8029F760:a3+0=0x92500000 PPC_POKE=0x803D6FD0=1,0x803D6FCC=0x92100000,0x92100000=0x92110000,0x92100004=0x92120000,0x92300000=0x92310000
// ppcdiff-run: PPC_RET=fn_801BCFE4=2,fn_801BA0CC=0x92200000,fn_801BCFFC=0x92300000,fn_8029F2E4=0x92400000 PPC_RETFSEQ=fn_801BD02C=0x40000000/0x3e800000 PPC_AFTER=fn_8029F760:a3+0=0x92500000 PPC_POKE=0x803D6FD0=2,0x803D6FCC=0x92100000,0x92100000=0x92110000,0x92100004=0x92120000,0x92300000=0x92310000
// ppcdiff-run: PPC_RET=fn_801BCFE4=3,fn_801BA0CC=0x92200000,fn_801BCFFC=0x92300000,fn_8029F2E4=0x92400000 PPC_RETFSEQ=fn_801BD02C=0x3c000000/0x3f800000/0xbf800000 PPC_AFTER=fn_8029F760:a3+0=0x92500000 PPC_POKE=0x803D6FD0=0,0x803D6FCC=0x0,0x92100000=0x92110000,0x92100004=0x92120000,0x92300000=0x92310000
// ppcdiff-run: PPC_RET=fn_801BCFE4=0,fn_801BA0CC=0x92200000,fn_801BCFFC=0x92300000,fn_8029F2E4=0x92400000 PPC_RETFSEQ=fn_801BD02C=0x3f000000 PPC_AFTER=fn_8029F760:a3+0=0x92500000 PPC_POKE=0x803D6FD0=2,0x803D6FCC=0x92100000,0x92100000=0x92110000,0x92100004=0x92120000,0x92300000=0x92310000
// ppcdiff-plain: off random player/layer counts never finish (step limit) and the sprite query returns no quad; steered runs set both
// Keep one bar sprite per player (recreated when the count changes); its right edge follows the
// player value clamped to [0.005, 1].
extern "C" void fn_8029FC40(void)
{
    for (int k = 0; k < 4; k++) ;
    int n = fn_801BCFE4();
    Batch* b = &lbl_803D6F84;
    if (n != b->nLayers) {
        if (b->layers) {
            for (int i = 0; i < b->nLayers; i++) fn_8029F9D8(b->layers[i]);
            fn_801BAC74(lbl_803D6FCC);
        }
        b->nLayers = n;
        b->layers = (char**)fn_801BA0CC(n * 4, 8);
        Vec3f c[4];
        c[3].x = 0.13f;
        c[2].x = 0.14f;
        c[0].x = 0.13f;
        c[1].x = 0.14f;
        c[0].z = 0.0f;
        c[1].z = 0.0f;
        c[2].z = 0.0f;
        c[3].z = 0.0f;
        float y = 0.04f;
        for (int i = 0; i < n; i++) {
            c[0].y = y;
            c[1].y = y;
            c[3].y = y + 0.005f;
            c[2].y = y + 0.005f;
            y += 0.0124999993f;               // 0x3c4ccccc, one ulp below 0.0125f
            Name nm;
            nm.s = *fn_801BCFFC(i);
            b->layers[i] = fn_8029F2E4(0x12345678, 0, 0x8000, 0x20, c, 0, nm, -1);
        }
    }
    for (int i = 0; i < n; i++) {
        float s = fn_801BD02C(i);
        if (!(s >= 0.005f)) s = 0.005f;
        if (!(s <= 1.0f)) s = 1.0f;
        Quad* q;
        fn_8029F760(lbl_803D6F84.layers[i], 0, &q, 0, 0);
        float right = s * 0.8f + 0.13f;
        q->v[1].x = right;
        q->v[2].x = right;
    }
}
