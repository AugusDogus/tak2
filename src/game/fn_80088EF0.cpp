extern "C" {
extern char gAttrReader[];
extern char gDataPath[];
char* fn_801E1F28(char*);
int fn_801CBA50(char*, char*, int, int);
}
// Load the config file named by the current instance settings, if any.
extern "C" void EnvLoad_SoundField(void)
{
    char* s = fn_801E1F28(gAttrReader);
    if (s) fn_801CBA50(gDataPath, s, 0, 0);
}
