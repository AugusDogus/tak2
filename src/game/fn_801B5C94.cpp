#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { void Collider__Destroy(void*, int); void CProtagonist__dtor(void*, int); extern char lbl_80379690[]; extern char CRigidBody__vtable[]; }
extern "C" void CRigidBody__dtor(char* o, int a) {
    F(char*, o, 0x190) = lbl_80379690;
    F(char*, o, 0x30) = CRigidBody__vtable;
    Collider__Destroy(o + 0x190, 0);
    CProtagonist__dtor(o, a);
}
