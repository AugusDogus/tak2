extern "C" {
extern int lbl_803D6E7C[];
int Database__FindObjectByType(int, int, int, int, int, int, int, int);
}
extern "C" int Database__FindInCurrentFile(int a, int b, int c)
{
    return Database__FindObjectByType(lbl_803D6E7C[0], a, b, 0, 0, 0, c, 0);
}
