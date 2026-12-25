extern "C" {
char* strcpy(char* d, const char* s);
int strlen(const char* s);
char* strcat(char* d, const char* s);
extern char lbl_80389ED8[];
}
extern "C" void Water__JoinPath(char* a, char* b, char* c) {
    strcpy(c, a);
    int n = strlen(c);
    if (n > 0 && c[n - 1] != 0x5c) strcat(c, lbl_80389ED8);
    strcat(c, b);
}
