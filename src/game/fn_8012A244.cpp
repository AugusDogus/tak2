#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int CAvatar_GetMount(char* p) {
    if (F(int, p, 0x53c)) return F(int, p, 0x538);
    return 0;
}
