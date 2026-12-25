extern "C" void FileStream__CloseSlot(void*);
extern "C" int fn_801B7F34(void* e) {
    if (!e) return 0;
    FileStream__CloseSlot(e);
    return 1;
}
