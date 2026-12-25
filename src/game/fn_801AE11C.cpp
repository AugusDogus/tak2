extern "C" int MemoryCard__TranslateCardResult(int a, int b)
{
    switch (b) {
    case 0: return 0;
    case -3: return 1;
    case -2: return 10;
    case -5:
    case -128: return 6;
    case -6: return 3;
    case -13: return 9;
    case -4: return 2;
    default: return 1;
    }
}
