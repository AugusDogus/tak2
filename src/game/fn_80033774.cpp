// Classify a sound-list line: '#' comment (0), 'G' group (1), 'T' (2), 'E'/'e' entry (3).
extern "C" int fn_80033774(void* self, char* s) {
    if (!s) return 0;
    for (int i = 0; s[i]; i++) {
        switch (s[i]) {
        case '#': return 0;
        case 'G': return 1;
        case 'T': return 2;
        case 'E':
        case 'e': return 3;
        }
    }
    return 0;
}
