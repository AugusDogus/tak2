extern "C" { extern char lbl_803D6F18[]; extern char lbl_803D6F0C[]; void SList__Remove(void*, void*); void SList__PushFront(void*, void*); }
extern "C" void fn_8028BBF4(void* a) { SList__Remove(lbl_803D6F18, a); SList__PushFront(lbl_803D6F0C, a); }
