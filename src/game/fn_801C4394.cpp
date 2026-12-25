// Is c one of the characters of set?
extern "C" int String__IsCharInSet(int c, const char* set)
{
    for (; *set; set++)
        if ((signed char)*set == c) return 1;
    return 0;
}
