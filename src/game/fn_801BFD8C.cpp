#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_801C02A8(const char*);          // registered in-memory file
char* fn_801BF4E4(char*);                // stream ctor
char* fn_801BF5C4(const char*, int, int);    // new stream opened on a file
int fn_801C0280(char*, const char*);    // register
}
// Stream for name: an already registered one, or a new one over data (size bytes) or the file.
extern "C" char* fn_801BFD8C(const char* name, char* data, int size)
{
    char* m = fn_801C02A8(name);
    if (m) return m;
    char* s;
    if (data) {
        s = fn_801BF4E4((char*)operator new(0x20));
        F(char*, s, 0) = data;
        F(int, s, 0xc) = size;
        F(int, s, 4) = 0;
        F(int, s, 0x10) = 0;
    } else {
        s = fn_801BF5C4(name, 0, 0);
    }
    if (!s) return 0;
    fn_801C0280(s, name);
    return s;
}
