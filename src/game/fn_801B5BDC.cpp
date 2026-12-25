// ppcdiff-run: PPC_ARGS=a1=1,a2=0xffff
// ppcdiff-run: PPC_ARGS=a1=0,a2=0xffff
// ppcdiff-run: PPC_ARGS=a1=1,a2=0xfffe
#include "math/vec.h"
extern "C" { extern Vec3f lbl_803D3C40; extern Vec3f lbl_803D3C4C; extern char lbl_803D3C58[]; void fn_801B4934(void*); void fn_801B499C(void*, int); }
extern "C" void fn_801B5BDC(int a, int b) {
    if (b == 0xffff) {
        if (a) {
            
            lbl_803D3C40.x = 0.0f; 
            
            lbl_803D3C40.y = -1.0f;
            lbl_803D3C40.z = 0.0f; lbl_803D3C4C.x = 0.0f; lbl_803D3C4C.y = -9.8100004196167f;
            lbl_803D3C4C.z = 0.0f;
            fn_801B4934(lbl_803D3C58);
        } else {
            fn_801B499C(lbl_803D3C58, 2);
        }
    }
}
