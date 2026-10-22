extern "C" {
int fn_80080204(void*);
int fn_80084664(void*);
}
extern "C" int fn_8008020C(void* a) { return fn_80080204(a) + fn_80084664(a); }
