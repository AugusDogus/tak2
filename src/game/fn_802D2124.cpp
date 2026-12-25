extern "C" {
extern char lbl_80389160[];
void fn_802D2C3C(void*);
void fn_802D259C(void*);
void Sphere__RemoveFromParent(void*);
void Heap_Delete(void*);
void CMenuItem_dtor(char* o, int flags)
{
    *(char**)(o + 0x198) = lbl_80389160;
    fn_802D2C3C(o);
    fn_802D259C(o);
    Sphere__RemoveFromParent(o);
    if (*(void**)(o + 4)) Sphere__RemoveFromParent(*(void**)(o + 4));
    if (flags & 1) Heap_Delete(o);
}
}
