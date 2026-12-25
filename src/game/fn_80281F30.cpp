extern "C" int Bits__CountTrailingOnes16(unsigned x)
{
    int c = 0;
    for (int i = 0; i < 16; i++) {
        if (x & 1) c++;
        x >>= 1;
    }
    return c;
}
