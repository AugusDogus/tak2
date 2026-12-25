// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void Task__Exit(void);
void fn_80273A2C(void);
void fn_802739E4(int);
void fn_802739F8(int);
int fn_80275454(int, int);
int fn_80273FA0(void *, int, int, int);
void fn_80273A54(void);
extern GP(GP(void)) lbl_80405F20;
void Database__AsyncLoadTask(void) {
    void *temp_r30;
    int temp_r29;
    temp_r30 = *lbl_80405F20;
    fn_80273A2C();
    fn_802739E4(0x10);
    fn_802739F8(2);
    fn_80275454(PORT_F(S32, temp_r30, 0x100), PORT_F(S32, temp_r30, 0x104));
    temp_r29 = fn_80273FA0(temp_r30, PORT_F(S32, temp_r30, 0x10C), 0, 0);
    fn_80273A54();
    PORT_FNAT(void, (int, int), temp_r30, 0x110)(PORT_F(S32, temp_r30, 0x108), temp_r29);
    Task__Exit();
}
}
