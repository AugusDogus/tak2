// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1 PPC_RETSEQ=fn_80190C20=0/1/0
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9,a1+0x114=0,a1+0x20c=9,0x92600080=0x92610000,0x926100fc=0x92620000,0x92620004=8 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1,fn_801D5A28=0x92600000 PPC_RETSEQ=fn_80190C20=1/0/1/1
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9,a1+0x114=0,a1+0x20c=9,0x92600080=0x92610000,0x926100fc=0 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1,fn_801D5A28=0x92600000 PPC_RETSEQ=fn_80190C20=1/1/0/1/1
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1,fn_801D5A28=0 PPC_RETSEQ=fn_80190C20=1/1/1/0/1/1
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1 PPC_RETSEQ=fn_80190C20=1/1/1/1/1/1/1/1/0
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9,a1+0x114=0,a1+0x20c=9,0x92600080=0x92610000,0x926100fc=0x92620000,0x92620004=8 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1,fn_8003A998=1,fn_80038374=1,fn_801D5A28=0x92600000 PPC_RETSEQ=fn_80190C20=1/1/1/1/1/1/1/1/1
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9,a1+0x114=0,a1+0x20c=9,0x92600080=0x92610000,0x926100fc=0 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1,fn_8003A998=1,fn_80038374=1,fn_801D5A28=0x92600000 PPC_RETSEQ=fn_80190C20=1/1/1/1/1/1/1/1/1
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1,fn_8003A998=1,fn_80038374=1,fn_801D5A28=0 PPC_RETSEQ=fn_80190C20=1/1/1/1/1/1/1/1/1
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1 PPC_RETSEQ=fn_80190C20=1/1/1/1/0/1/1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1,fn_8003A998=1,fn_80038374=1,fn_80038530=0 PPC_RETSEQ=fn_80190C20=1/1/1/1/1/0/1
// ppcdiff-sweep: poke=a1+0x20c PPC_POKE=a1+0x114=0 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1,fn_8003A02C=1,fn_8003A0A0=1
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1 PPC_RETSEQ=fn_80190C20=0
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1 PPC_RETSEQ=fn_80190C20=1/0
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1 PPC_RETSEQ=fn_80190C20=1/1/0
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1 PPC_RETSEQ=fn_80190C20=1/1/1/0
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1 PPC_RETSEQ=fn_80190C20=1/1/1/1/0
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1 PPC_RETSEQ=fn_80190C20=1/1/1/1/1/0
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1 PPC_RETSEQ=fn_80190C20=1/1/1/1/1/1/0
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1 PPC_RETSEQ=fn_80190C20=1/1/1/1/1/1/1/0
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1,fn_80038374=1 PPC_RETSEQ=fn_80190C20=1/1/1/1/1/1/1/1
// ppcdiff-run: PPC_POKE=a1+0x114=0,a1+0x20c=9 PPC_ARGS=f1=1.0 PPC_AFTER=fn_8003A998:a1+0x114=0x47000000 PPC_RET=fn_8003A998=1 PPC_RETSEQ=fn_80038374=1/0
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D5340[];             // message dispatcher
extern char lbl_8034BB54[];             // "go"
extern char lbl_8034BB58[];             // "stop"
extern char lbl_8034BB60[];             // "explode"
extern char lbl_8034BB68[];             // "credits"
extern char lbl_8034BB70[];             // "levelgo"
extern char lbl_8034BB78[];             // "levelstop"
extern char lbl_8034BB84[];             // "all"
extern char lbl_8034BB88[];             // "level"
int fn_8003A998(char*);
int fn_80038374(char*, int, int, int);  // read next token of the given kind
int fn_80190C20(const char*, const char*);   // strcmp
char* fn_801D5A28(const char*);         // find object by name
void fn_8026F95C(void*, int, int);
void fn_801CA6EC(void*, int, void*, void*, void*);   // broadcast message
void fn_801CA81C(void*, int, void*, void*, void*);   // send message
void fn_80038370(char*);
int fn_80038530(char*);
}

// Command type 12 (message) per-frame update: send a named message (go, stop, explode, credits,
// levelgo, levelstop) to all objects, to the level, or to a named object.
extern "C" int fn_80037CC0(char* p, float t) {
    if (!(F(float, p, 0x114) > t)) {
        do {
            if (!fn_8003A998(p)) return 0;
            switch (F(int, p, 0x20c)) {
            case 9: {
                if (!fn_80038374(p, 0x2c, -1, -1)) return 0;
                char* name;
                int msg;
                if (!fn_80190C20(name = p + 0x1a8, lbl_8034BB54)) msg = 0x2000c;
                else if (!fn_80190C20(name, lbl_8034BB58)) msg = 0x2000d;
                else if (!fn_80190C20(name, lbl_8034BB60)) msg = 0x2010c;
                else if (!fn_80190C20(name, lbl_8034BB68)) msg = 0x8010f;
                else if (!fn_80190C20(name, lbl_8034BB70)) msg = 0x80149;
                else if (!fn_80190C20(name, lbl_8034BB78)) msg = 0x8014a;
                else return 0;
                if (!fn_80038374(p, 0xd, -1, -1)) return 0;
                if (!fn_80190C20(name, lbl_8034BB84)) {
                    fn_801CA6EC(lbl_803D5340, msg, 0, 0, 0);
                } else if ((unsigned)(msg - 0x80149) <= 1) {
                    fn_801CA6EC(lbl_803D5340, msg, 0, 0, 0);
                } else if (!fn_80190C20(name, lbl_8034BB88)) {
                    msg &= 0xffff;
                    fn_801CA6EC(lbl_803D5340, msg | 0x80000, 0, 0, 0);
                } else {
                    char* o = fn_801D5A28(name);
                    if (!o) return 0;
                    char* m = F(char*, o, 0x80);
                    char* a = F(char*, m, 0xfc);
                    if (a && (F(unsigned char, a, 0x4) & 8)) fn_8026F95C(m, 0, -1);
                    fn_801CA81C(lbl_803D5340, msg, 0, 0, o);
                }
                break;
            }
            default:
                fn_80038370(p);
                return 0;
            }
            if (!fn_80038530(p)) return 0;
        } while (F(float, p, 0x114) <= t);
    }
    return 1;
}
