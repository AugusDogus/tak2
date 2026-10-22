#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_8003A998(char*);
int fn_8003A0A0(char*);
int fn_8003A3F8(char*);
void fn_80038370(char*);
int fn_80038530(char*);
void fn_80039688(char*, float);
}

// Command type 9 per-frame update: run the due script commands.
extern "C" int fn_80037A74(char* p, float t) {
    while (F(float, p, 0x114) <= t) {
        if (!fn_8003A998(p)) return 0;
        switch (F(int, p, 0x20c)) {
        case 13:
            if (!fn_8003A3F8(p)) return 0;
            break;
        case 5:
            if (!fn_8003A0A0(p)) return 0;
            break;
        default:
            fn_80038370(p);
            return 0;
        }
        if (!fn_80038530(p)) return 0;
    }
    fn_80039688(p, t);
    return 1;
}
