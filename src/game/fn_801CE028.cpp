extern "C" {
extern float lbl_8037B258[];
int Rand__Next(void*);
}
extern "C" float fn_801CE028(void* r)
{
    return (float)Rand__Next(r) * lbl_8037B258[0];
}
