#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void Task__Kill(void*);     // stop task

// Stop the message task.
extern "C" void fn_8004573C(char* w) {
    if (F(void*, w, 0x4665c)) Task__Kill(F(void*, w, 0x4665c));
    F(void*, w, 0x4665c) = 0;
}
