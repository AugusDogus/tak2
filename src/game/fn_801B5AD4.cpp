struct I3 { int a, b, c; };
extern "C" void fn_801B5A18(void*, char*, char***, int*);
struct S { char pad[4]; I3* grid; int n1, n2; char** p1; char** p2;
    int Add(char* str, int which) {
        if (which) fn_801B5A18(this, str, &p1, &n1);
        else fn_801B5A18(this, str, &p2, &n2);
        I3* ng = (I3*)new char[n1 * n2 * 12];
        int rows = n1, cols = n2;
        if (which) rows = rows - 1; else cols = cols - 1;
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++) ng[i * n2 + j] = grid[i * cols + j];
        if (grid) delete[] grid;
        grid = ng;
        return 1;
    }
};
extern "C" int fn_801B5AD4(S* s, char* str, int which) { return s->Add(str, which); }
