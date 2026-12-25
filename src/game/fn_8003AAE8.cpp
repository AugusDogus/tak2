extern "C" {
extern void* lbl_80404C38[];            // curve libraries
extern int lbl_80404E70;                // number of libraries
void* fn_8027342C(int);                 // first resource group of a type
void* fn_8027345C(void);                // next resource group
void* Database__FindObjectByType(void*, int, int, int, int, int, int, int);   // first resource of a type
void* fn_80273668(void);                // next resource
}

// Collect all curve libraries (resource type 0x92) from the loaded resource groups.
extern "C" void fn_8003AAE8(void) {
    lbl_80404E70 = 0;
    for (void* g = fn_8027342C(0xc); g; g = fn_8027345C())
        for (void* r = Database__FindObjectByType(g, 0x92, 0, 0, 0, 0, 0, 0); r; r = fn_80273668())
            lbl_80404C38[lbl_80404E70++] = r;
}
