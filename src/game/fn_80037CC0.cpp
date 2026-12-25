#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char gEvents[];             // message dispatcher
int fn_8003A998(char*);
int fn_80038374(char*, int, int, int);  // read next token of the given kind
int strcasecmp(const char*, const char*);   // strcmp
char* fn_801D5A28(const char*);         // find object by name
void fn_8026F95C(void*, int, int);
void CEventDispatcher_Send(void*, int, void*, void*, void*);   // broadcast message
void CEventDispatcher_SendTo(void*, int, void*, void*, void*);   // send message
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
                int msg;
                if (!strcasecmp(p + 0x1a8, "go")) msg = 0x2000c;
                else if (!strcasecmp(p + 0x1a8, "stop")) msg = 0x2000d;
                else if (!strcasecmp(p + 0x1a8, "explode")) msg = 0x2010c;
                else if (!strcasecmp(p + 0x1a8, "credits")) msg = 0x8010f;
                else if (!strcasecmp(p + 0x1a8, "levelgo")) msg = 0x80149;
                else if (!strcasecmp(p + 0x1a8, "levelstop")) msg = 0x8014a;
                else return 0;
                if (!fn_80038374(p, 0xd, -1, -1)) return 0;
                if (!strcasecmp(p + 0x1a8, "all")) {
                    CEventDispatcher_Send(gEvents, msg, 0, 0, 0);
                } else if ((unsigned)(msg - 0x80149) <= 1) {
                    CEventDispatcher_Send(gEvents, msg, 0, 0, 0);
                } else if (!strcasecmp(p + 0x1a8, "level")) {
                    msg &= 0xffff;
                    CEventDispatcher_Send(gEvents, msg | 0x80000, 0, 0, 0);
                } else {
                    char* o = fn_801D5A28(p + 0x1a8);
                    if (!o) return 0;
                    char* m = F(char*, o, 0x80);
                    char* a = F(char*, m, 0xfc);
                    if (a && (F(unsigned char, a, 0x4) & 8)) fn_8026F95C(m, 0, -1);
                    CEventDispatcher_SendTo(gEvents, msg, 0, 0, o);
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
