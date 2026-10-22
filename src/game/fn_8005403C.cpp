extern "C" {
void fn_80054934(void*);
void fn_8005496C(void*);
}

// Reset a record's three lists and its state.
extern "C" void fn_8005403C(char* p) {
    fn_80054934(p + 0x200);
    fn_80054934(p + 0x20c);
    fn_80054934(p + 0x218);
    fn_8005496C(p);
}
