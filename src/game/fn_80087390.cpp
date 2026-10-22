extern "C" {
int fn_80087388(void*);
int fn_801E3F90(void*);
}
extern "C" int fn_80087390(void* a) { return fn_80087388(a) + fn_801E3F90(a); }
