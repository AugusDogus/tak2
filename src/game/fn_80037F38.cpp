#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_8003A998(char*);
int fn_8003A0A0(char*);
int fn_8003A27C(char*);
int fn_8003A328(char*);
void fn_8003A534(char*, int);
void fn_80038370(char*);
int fn_80038530(char*);
void fn_80039688(char*, float);
void fn_800399C8(char*);
}

// Command type 11 per-frame update: run the due script commands.
extern "C" int fn_80037F38(char* p, float t) {
    while (F(float, p, 0x114) <= t) {
        if (!fn_8003A998(p)) return 0;
        switch (F(int, p, 0x20c)) {
        case 5:
            if (!fn_8003A0A0(p)) return 0;
            break;
        case 6:
            if (!fn_8003A27C(p)) return 0;
            break;
        case 8:
            if (!fn_8003A328(p)) return 0;
            break;
        case 10:
            fn_8003A534(p, 0);
            break;
        case 11:
            fn_8003A534(p, 1);
            break;
        default:
            fn_80038370(p);
            return 0;
        }
        if (!fn_80038530(p)) return 0;
    }
    fn_80039688(p, t);
    fn_800399C8(p);
    return 1;
}
