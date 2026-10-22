#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_803C5D5C[];              // class info
extern char lbl_80373600[], lbl_8036E640[], lbl_8036A930[], lbl_8036A910[], lbl_8036A8E8[], lbl_8036A9D8[];   // vtables
extern char lbl_8036D610[], lbl_8036AB58[];
void fn_802500A0(char*, char*);          // base constructor
void fn_801CA3F4(char*);
void fn_8011C8FC(char*);
void fn_8016B2F4(char*, char*);          // state / power sub-object constructors (sub-object, player)
void fn_80146688(char*, char*);
void fn_80124430(char*, char*);
void fn_8014264C(char*, char*);
void fn_80152E44(char*, char*);
void fn_8012FB14(char*, char*);
void fn_80151720(char*, char*);
void fn_8014C13C(char*, char*);
void fn_80129B68(char*, char*);
void fn_8011E73C(char*, char*);
void fn_80003AF4(char*, char*);
void fn_80165AF4(char*, char*);
void fn_8011D7C0(char*, char*);
void fn_80119EF4(char*, char*);
void fn_801C9E10(char*, char*);
void fn_802D6D08(void*);
void fn_8011A85C(char*, char*);          // powers: set owner
void fn_80118F64(char*);
void* fn_801BB95C(int);                  // new[]
}
// growable pointer array {data, count, capacity, grow, zero-new, extra}: 8 slots, grow by 8
static inline void ArrayInit(char* a)
{
    F(GP(void), a, 0) = fn_801BB95C(0x20);
    F(S32, a, 0x14) = 0;
    F(S32, a, 0xc) = 8;
    F(S32, a, 0x4) = 0;
    F(S32, a, 0x8) = 8;
    F(S32, a, 0x10) = 0;
}
static inline void Fill(char* p, int from, int count, S32 v)
{
    for (int i = 0; i < count; i++)
        F(S32, p, from + i * 4) = v;
}
// Player constructor: base actor, message receiver (+0x190), the state and power sub-objects with the table of
// pointers to them (+0x40c..+0x438), two pointer arrays, HUD text, and the defaults of the player fields.
extern "C" char* fn_8010AC24(char* p, char* powers)
{
    fn_802500A0(p, lbl_803C5D5C);
    F(GP(char), p, 0x190) = lbl_80373600;
    fn_801CA3F4(p + 0x194);
    F(S32, p, 0x1bc) = 0;
    F(GP(char), p, 0x1c8) = lbl_8036E640;
    F(S32, p, 0x214) = 0;
    F(GP(char), p, 0x190) = lbl_8036A930;
    F(GP(char), p, 0x1ac) = lbl_8036A910;
    F(GP(char), p, 0x1c8) = lbl_8036A8E8;
    F(GP(char), p, 0x30) = lbl_8036A9D8;
    fn_8011C8FC(p + 0x22c);
    fn_8016B2F4(p + 0x43c, p);
    fn_80146688(p + 0x1154, p);
    fn_80124430(p + 0x13d8, p);
    fn_8014264C(p + 0x156c, p);
    fn_80152E44(p + 0x17c4, p);
    fn_8012FB14(p + 0x1938, p);
    fn_80151720(p + 0x43b4, p);
    fn_8014C13C(p + 0x4ad0, p);
    fn_80129B68(p + 0x50d4, p);
    fn_8011E73C(p + 0x5618, p);
    fn_80003AF4(p + 0x562c, p);
    fn_80165AF4(p + 0x5648, p);
    F(GP(char), p, 0x5bb0) = lbl_8036D610;
    F(S32, p, 0x5bac) = 0;
    F(GP(char), p, 0x5bb0) = lbl_8036AB58;
    F(S32, p, 0x5bb8) = 0;
    F(S32, p, 0x5bbc) = 0;
    F(S32, p, 0x5bb4) = 0;
    ArrayInit(p + 0x5be0);
    F(GP(char), p, 0x5bf8) = powers;
    fn_8011D7C0(p + 0x5bfc, p);
    fn_80119EF4(p + 0x5fe0, p);
    ArrayInit(p + 0x6378);
    fn_801C9E10(p + 0x6394, p);
    F(S32, p, 0x6528) = 0;
    F(S32, p, 0x652c) = 0;
    F(S32, p, 0x6530) = 0;
    fn_802D6D08(p + 0x6548);
    F(S32, p, 0x408) = 0;
    F(S32, p, 0x5ba0) = 0;
    F(S32, p, 0x5ba4) = 1;
    F(S32, p, 0x5ba8) = 0;
    F(GP(char), p, 0x420) = p + 0x17c4;
    F(GP(char), p, 0x424) = p + 0x156c;
    F(GP(char), p, 0x438) = p + 0x1938;
    F(GP(char), p, 0x428) = p + 0x4ad0;
    F(GP(char), p, 0x430) = p + 0x5648;
    F(GP(char), p, 0x434) = p + 0x13d8;
    F(GP(char), p, 0x41c) = p + 0x50d4;
    F(U8, p, 0x6326) = 0xff;
    F(U8, p, 0x6324) = 0xff;
    F(U8, p, 0x6325) = 0xff;
    F(GP(char), p, 0x42c) = p + 0x43b4;
    F(GP(char), p, 0x418) = p + 0x43c;
    F(GP(char), p, 0x414) = p + 0x1154;
    F(GP(char), p, 0x410) = p + 0x5618;
    F(GP(char), p, 0x40c) = p + 0x562c;
    fn_8011A85C(F(GP(char), p, 0x5bf8), p);
    F(S32, p, 0x1e0) = 1;
    F(GP(char), p, 0x98) = p + 0x190;
    F(S32, p, 0x228) = 0;
    F(S32, p, 0x5bc4) = 0;
    F(S32, p, 0x330) = 0;
    F(S32, p, 0x364) = 1;
    F(S32, p, 0x64b0) = 0;
    F(S32, p, 0x64b4) = 0;
    F(S32, p, 0x64d4) = 0;
    F(S32, p, 0x64d8) = 0;
    F(S32, p, 0x64dc) = 0;
    F(S32, p, 0x6364) = 0;
    F(S32, p, 0x64e0) = 0;
    F(S32, p, 0x1cc) = 0;
    F(S32, p, 0x6374) = 0;
    Fill(p, 0x3bc, 19, 0);
    F(S32, p, 0x20c) = 0;
    F(S32, p, 0x6100) = 0;
    for (int i = 0; i < 20; i++) {
        F(F32, p, 0x6190 + i * 0xc) = 0.0f;
        F(F32, p, 0x6194 + i * 0xc) = 0.0f;
        F(F32, p, 0x6198 + i * 0xc) = 0.0f;
        F(F32, p, 0x6280 + i * 4) = 0.0f;
        F(S32, p, 0x62d0 + i * 4) = 0;
    }
    F(F32, p, 0x6538) = 1.0f;
    F(S32, p, 0x636c) = 0;
    F(F32, p, 0x6370) = 0.0f;
    F(S32, p, 0x6524) = 0;
    F(F32, p, 0x6534) = 1.0f;
    F(F32, p, 0x653c) = 0.0f;
    Fill(p, 0x63d4, 24, -1);
    Fill(p, 0x6434, 3, -1);
    Fill(p, 0x6440, 16, -1);
    Fill(p, 0x6480, 12, -1);
    Fill(p, 0x63b0, 9, -1);
    F(S32, p, 0x1e8) = 0;
    F(S32, p, 0x24) = 0;
    F(S32, p, 0x6320) = 0;
    fn_80118F64(p);
    F(F32, p, 0x6540) = 0.0f;
    return p;
}
