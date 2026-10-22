#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_801C23E4(char*, const char*, const char*);   // save variables
// "save" command: save the selected element's variables.
extern "C" int fn_801C3E44(char* o, const char* cmd, const char* file)
{
    return fn_801C23E4(o, F(const char*, o, 0x10), file);
}
