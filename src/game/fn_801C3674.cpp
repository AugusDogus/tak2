extern "C" int fn_801C21FC(void*, const char*);   // run command file
// "exec" command.
extern "C" int fn_801C3674(void* o, const char* cmd, const char* file)
{
    return fn_801C21FC(o, file);
}
