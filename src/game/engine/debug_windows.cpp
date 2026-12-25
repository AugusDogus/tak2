// Debug output of the runtime: text windows on an 80 x 43 character screen, groups of windows of which one is shown,
// and a session that prints to a window and to a log file.
#include "game/functions.h"
#include "game/list.h"
#include "newlib/stdarg.h"

enum {
    kScreenColumns = 80,
    kScreenRows = 43,
    kCellShift = 1,                 // a character and its attribute per cell
    kCellBytes = 1 << kCellShift,
    kScreenStride = kScreenColumns * kCellBytes
};

// Attributes and characters of the PC text mode
enum {
    kAttributeGrey = 0x07,
    kAttributeWhite = 0x0F,
    kDarkShade = 0xB2
};

struct DebugCell {
    U8 character;
    U8 attribute;

    void Set(int c, int a) { character = c; attribute = a; }
};
SIZE_CHECK(DebugCell, kCellBytes);

// Clock rates of a 400 MHz timer. Nothing in this file reads them.
struct DebugClock {
    S32 ticksPerMillisecond;
    S32 ticksPerMicrosecond;
    F32 secondsPerTick;             // 0x08

    DebugClock();
};
SIZE_CHECK(DebugClock, 0xC);

// Target of the character output, for a platform class to derive from.
struct DebugConsole {
    S32 ready;
    GP(U8) cells;                   // 0x04, kScreenRows rows of kScreenColumns

    DebugConsole();                 // not in retail
    virtual ~DebugConsole() {}
    virtual void BeginUpdate() = 0;
    virtual void EndUpdate(int left, int top, int right, int bottom) = 0;     // the changed cells, both corners included

    void Fill(U8 character, U8 attribute);
};
SIZE_CHECK(DebugConsole, 0xC);

struct DebugRect {
    S32 left;
    S32 top;
    S32 right;                      // exclusive
    S32 bottom;                     // exclusive

    int Width() const { return right - left; }
    int Height() const { return bottom - top; }
};

// Text window. Its characters are on the screen while it is shown and in a buffer of its own while it is hidden.
struct DebugWindow {
    S32 frame;                      // index in debugFrames, -1: no frame
    char title[0x50];
    S32 titleLength;                // 0x54
    DebugRect rect;                 // 0x58, on the screen, without the frame
    S32 cursorX;                    // 0x68, screen coordinates
    S32 cursorY;
    S32 noScroll;                   // 0x70
    S32 open;                       // 0x74
    S32 tabSize;                    // 0x78
    GP(char) cells;                 // 0x7C, the screen or savedCells
    S32 stride;                     // 0x80, bytes per row of cells
    S32 hidden;                     // 0x84
    GP(char) savedCells;            // 0x88
    S32 savedStride;                // 0x8C
    S32 savedRows;                  // 0x90
    GP(DebugWindow) prev;           // 0x94
    GP(DebugWindow) next;           // 0x98

    ~DebugWindow();
    int Print(const char* text, int wrap, int attribute);
    void Clear(char character, S8 attribute);
    void Show();
    int Scroll(int rows);
    void Hide(int save);
    char* GetCellAddress(int x, int y);
    void DrawFrame();

    // Returns 0 if the window is full and does not scroll.
    int NewLine(int left, int lastRow)
    {
        cursorX = left;
        if (cursorY == lastRow) return Scroll(1);
        cursorY++;
        return 1;
    }
    void Put(const char* text, int count, int attribute)
    {
        char* p = GetCellAddress(cursorX, cursorY);
        S8 a = attribute;
        do {
            p[0] = *text++;
            p[1] = a;
            p += kCellBytes;
        } while (--count > 0);
        cursorX++;
    }
};
SIZE_CHECK(DebugWindow, 0x9C);
OFFSET_CHECK(DebugWindow, rect, 0x58);
OFFSET_CHECK(DebugWindow, savedCells, 0x88);

// Windows that are shown together.
struct DebugWindowGroup : List<DebugWindow> {
    GP(DebugWindowGroup) prev;      // 0x10
    GP(DebugWindowGroup) next;      // 0x14

    ~DebugWindowGroup();
    void SetVisible(int visible);   // also called without a group
    static void Release(DebugWindowGroup* group);
    static void Activate(DebugWindowGroup* group);
    static void ActivateNext();
};
SIZE_CHECK(DebugWindowGroup, 0x18);

struct DebugSession {
    GP(void) log;                   // FILE*
    S32 flushLog;                   // flush after every text
    GP(DebugWindowGroup) windows;   // 0x08, text goes to the first window

    DebugSession();
    ~DebugSession();
    void Close();
    void Printf(const char* format, ...);
    void VPrintf(const char* format, va_list args);
    char* Format(char* buffer, const char* format, va_list args);
};
SIZE_CHECK(DebugSession, 0xC);

// Characters of a window frame
struct DebugFrame {
    U8 topLeft;
    U8 top;
    U8 topRight;
    U8 left;
    U8 right;
    U8 bottomLeft;
    U8 bottom;
    U8 bottomRight;
    U8 titleLeft;
    U8 titleRight;
};

extern "C" {
char* __builtin_saveregs();                         // with this type va_start copies in place, without a call of memcpy
}

static DebugClock debugClock;
static DebugSession debugSession;
static List<DebugWindowGroup> debugWindowGroups(0);         // all groups
static DebugWindowGroup* shownDebugGroup = 0;               // the group that is shown
static DebugConsole* debugConsole = 0;
static char* debugScreenCells = 0;                          // cells of the screen

static inline void SetCell(char* p, char character, int attribute)
{
    S8 a = attribute;
    p[0] = character;
    p[1] = a;
}

static inline void BeginUpdate()
{
    if (debugConsole) debugConsole->BeginUpdate();
}
static inline void EndUpdate(int left, int top, int right, int bottom)
{
    if (debugConsole) debugConsole->EndUpdate(left, top, right, bottom);
}
static inline void EndScreenUpdate()
{
    if (debugConsole) debugConsole->EndUpdate(0, 0, kScreenColumns - 1, kScreenRows - 1);
}

DebugClock::DebugClock()
{
    ticksPerMillisecond = 400000;
    ticksPerMicrosecond = 400;
    secondsPerTick = 2.5e-9f;
}

// The functions named Dropped are not in retail: its linker dropped what nothing calls, but kept the constants and strings.
// They belonged to timers that count calls. What the code did is a guess.
float DebugClock__Dropped1(int ticks) { return (float)ticks * debugClock.secondsPerTick; }

void DebugClock__Dropped2(char* out, int width, int calls, const char* worst, const char* best, const char* average)
{
    sprintf(out, " (worst %s)", worst);
    sprintf(out, " (best %s)", best);
    strcat(out, ": ");
    sprintf(out, " (calls %*d)", width, calls);
    sprintf(out, " (calls %d)", calls);
    sprintf(out, " (avg %s)", average);
    strcat(out, "                  ");
}

void DebugClock__Dropped3(char* out, int width, int time)
{
    sprintf(out, "%*d cs", width, time);
    sprintf(out, "%*d \346s", width, time);
    sprintf(out, "%*.2f s", width, (float)time);
    sprintf(out, "%*d ms", width, time);
    sprintf(out, "%d cs", time);
    sprintf(out, "%d \346s", time);
    sprintf(out, "%4.2f s", (float)time);
    sprintf(out, "%d ms", time);
    sprintf(out, "%3d ms", time);
    sprintf(out, "%3d \346s", time);
}

void DebugClock__Dropped4(int ticks, F32* seconds, F32* milliseconds)
{
    *milliseconds = (float)ticks * 1000.0f;
    *seconds = (float)ticks * 0.001f;
}

DebugConsole::DebugConsole()
{
    ready = 0;
    cells = 0;
}

DebugSession::DebugSession()
{
    log = 0;
    windows = 0;
}

DebugSession::~DebugSession() { Close(); }

void DebugSession::Close()
{
    Printf("Debug session closed.\n");
    if (log) {
        fclose(log);
        log = 0;
    }
    if (windows) {
        DebugWindowGroup::Release(windows);
        windows = 0;
    }
}

void DebugSession::Printf(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    VPrintf(format, args);
}

// The formatted text must fit into 256 bytes.
void DebugSession::VPrintf(const char* format, va_list args)
{
    char text[0x100];
    Format(text, format, args);
    if (windows) windows->head->Print(text, 1, kAttributeGrey);
    if (log) {
        fputs(text, log);
        if (flushLog) fflush(log);
    }
}

char* DebugSession::Format(char* buffer, const char* format, va_list args)
{
    vsprintf(buffer, format, args);
    return buffer;
}

// Dropped by the linker of the original like the functions above; only the strings are known.
void DebugSession__Dropped(DebugSession* session, const char* name, int calls, int time)
{
    if (calls == 0) session->Printf("%s was not called.\n", name);
    else if (calls == 1) session->Printf("%s spent %4.2fs in 1 call.\n", name, (float)time);
    else session->Printf("%s s[ent %4.2fs in %d calls.  Average: %4.4fs\n", name, (float)time, calls, (float)time / calls);
}

// Single line, double line, double line at the top only.
static const DebugFrame* debugFrames[3] = {
    (const DebugFrame*)"\332\304\277\263\263\300\304\331\264\303",
    (const DebugFrame*)"\311\315\273\272\272\310\315\274\265\306",
    (const DebugFrame*)"\325\315\270\263\263\300\304\331\265\306"
};

DebugWindowGroup::~DebugWindowGroup() {}

// Takes a group out of the list of all groups, which does not own it: nothing deletes it. If it is the one that is shown,
// the next one is shown first.
void DebugWindowGroup::Release(DebugWindowGroup* group)
{
    if (group) {
        if (group == shownDebugGroup) ActivateNext();
        debugWindowGroups.Delete(group);
    }
}

// Shows a group in place of the current one.
void DebugWindowGroup::Activate(DebugWindowGroup* group)
{
    DebugWindowGroup* current = shownDebugGroup;
    if (group == current) return;
    current->SetVisible(0);
    if (debugConsole) debugConsole->Fill(kDarkShade, kAttributeGrey);
    shownDebugGroup = group;
    group->SetVisible(1);
}

// Shows the group after the current one, or the first one after the last.
void DebugWindowGroup::ActivateNext()
{
    DebugWindowGroup* group = shownDebugGroup;
    if (group) {
        group = shownDebugGroup->next;
        if (!group) group = debugWindowGroups.head;
    } else {
        group = debugWindowGroups.head;
    }
    Activate(group);
}

void DebugWindowGroup::SetVisible(int visible)
{
    if (!this) return;
    for (DebugWindow* window = head; window; window = window->next) {
        if (visible) window->Show();
        else window->Hide(1);
    }
}

void DebugConsole::Fill(U8 character, U8 attribute)
{
    if (!ready) return;
    for (int i = 0; i < kScreenStride * kScreenRows; i += kCellBytes) {
        cells[i] = character;
        cells[i + 1] = attribute;
    }
}

DebugWindow::~DebugWindow() { delete[] savedCells; }

// Writes text at the cursor. Handles \r, \n and \t (tabSize blanks). At the right border it continues in the next row
// if wrap is set, else the rest of the row is lost. Returns 0 only if the window is not open.
int DebugWindow::Print(const char* text, int wrap, int attribute)
{
    if (!open) return 0;
    int lastRow = rect.bottom - 1;
    int left = rect.left;
    int right = rect.right;
    BeginUpdate();
    int startX = cursorX;
    int startY = cursorY;
    for (; *text; text++) {
        S8 c = *text;
        if (c == '\r') {
            cursorX = left;
        } else if (c == '\n') {
            if (!NewLine(left, lastRow)) break;
        } else if (c == '\t') {
            for (int i = 0; i++ < tabSize && cursorX < right;) {
                Put(" ", 1, attribute);
                if (cursorX == right && wrap) {
                    if (!NewLine(left, lastRow)) break;
                }
            }
        } else if (cursorX < right) {
            Put(text, 1, attribute);
            if (cursorX == right && wrap) {
                if (!NewLine(left, lastRow)) break;
            }
        }
    }
    if (startY == cursorY) EndUpdate(startX, cursorY, cursorX, cursorY);
    else EndUpdate(0, startY, kScreenColumns, cursorY);
    return 1;
}

// Fills the window with one character and puts the cursor in the top left corner.
void DebugWindow::Clear(char character, S8 attribute)
{
    if (open) {
        int column = rect.left;
        int row = rect.top;
        int skip = stride - (rect.Width() << kCellShift);
        int x = column;
        int y = row;
        if (hidden) {
            x = 0;
            y = 0;
        }
        char* p = cells + (x << kCellShift) + y * stride;
        BeginUpdate();
        for (; row < rect.bottom; row++) {
            for (column = 0; column < rect.Width(); column++) {
                SetCell(p, character, attribute);
                p += kCellBytes;
            }
            p += skip;
        }
        EndScreenUpdate();
        cursorX = rect.left;
        cursorY = rect.top;
    }
}

// Copies the saved characters to the screen and draws the frame.
void DebugWindow::Show()
{
    if (open && hidden) {
        BeginUpdate();
        char* to = debugScreenCells + (rect.left << kCellShift) + rect.top * kScreenStride;
        char* from = savedCells;
        for (int i = 0; i < savedRows; i++) {
            memcpy(to, from, savedStride);
            to += kScreenStride;
            from += savedStride;
        }
        stride = kScreenStride;
        hidden = 0;
        cells = debugScreenCells;
        DrawFrame();
        EndScreenUpdate();
    }
}

// Moves the text up and clears the rows below it. Returns 0 if the window is not open or does not scroll.
int DebugWindow::Scroll(int rows)
{
    if (!open || noScroll) return 0;
    int column = rect.left;
    int row = rect.top;
    int rowBytes = rect.Width() << kCellShift;
    int firstFree = rect.bottom - rows;
    int step = stride * rows;
    int x = column;
    int y = row;
    if (hidden) {
        x = 0;
        y = 0;
    }
    char* p = cells + (x << kCellShift) + y * stride;
    BeginUpdate();
    if (firstFree <= rect.top) {
        Clear(' ', kAttributeGrey);
    } else {
        for (; row < firstFree; row++) {
            memcpy(p, p + step, rowBytes);
            p += step;
        }
        // The column is not reset, so only the first of these rows is cleared.
        for (; row < rect.bottom; row++) {
            for (; column < rect.right; column++) {
                p[0] = ' ';
                p[1] = kAttributeGrey;
                p += kCellBytes;
            }
        }
    }
    EndScreenUpdate();
    return 1;
}

// Output goes to the buffer of the window from now on. With save set, the buffer gets the characters on the screen.
void DebugWindow::Hide(int save)
{
    if (!hidden) {
        if (save) {
            char* from = debugScreenCells + (rect.left << kCellShift) + rect.top * kScreenStride;
            char* to = savedCells;
            for (int i = 0; i < savedRows; i++) {
                memcpy(to, from, savedStride);
                from += kScreenStride;
                to += savedStride;
            }
        }
        cells = savedCells;
        stride = savedStride;
        hidden = 1;
    }
}

// x and y are screen coordinates.
inline char* DebugWindow::GetCellAddress(int x, int y)
{
    if (hidden) {
        x -= rect.left;
        y -= rect.top;
    }
    return cells + (x << kCellShift) + y * stride;
}

// Draws the frame around the window, with the title in its top row.
inline void DebugWindow::DrawFrame()
{
    if (!open) return;
    if (hidden) return;
    DebugRect& r = rect;
    int width = r.Width();
    char* row = cells + ((rect.left - 1) << kCellShift);
    DebugCell* cell = (DebugCell*)(row + (rect.top - 1) * kScreenStride);
    int skip = stride - ((width + 2) << kCellShift);
    int titleSpace = width - 4;
    if (frame == -1) return;
    BeginUpdate();
    cell->Set(debugFrames[frame]->topLeft, kAttributeWhite);
    cell++;
    if (titleLength > 0 && titleSpace > 0) {
        cell->Set(debugFrames[frame]->titleLeft, kAttributeWhite);
        cell++;
        cell->Set(' ', kAttributeWhite);
        cell++;
        int i;
        int count;
        if (titleLength < titleSpace) count = titleLength;
        else count = titleSpace;
        for (i = 0; i < count; i++) {
            cell->Set(title[i], kAttributeWhite);
            cell++;
        }
        cell->Set(' ', kAttributeWhite);
        cell++;
        cell->Set(debugFrames[frame]->titleRight, kAttributeWhite);
        cell++;
        count = titleSpace - titleLength;
        for (i = 0; i < count; i++) {
            cell->Set(debugFrames[frame]->top, kAttributeWhite);
            cell++;
        }
    } else {
        for (int i = 0; i < width; i++) {
            cell->Set(debugFrames[frame]->top, kAttributeWhite);
            cell++;
        }
    }
    cell->Set(debugFrames[frame]->topRight, kAttributeWhite);
    cell++;
    cell = (DebugCell*)((char*)cell + skip);
    for (int y = 0; y < rect.Height(); y++) {
        cell->Set(debugFrames[frame]->left, kAttributeWhite);
        cell = (DebugCell*)((char*)cell + ((width + 1) << kCellShift));
        cell->Set(debugFrames[frame]->right, kAttributeWhite);
        cell++;
        cell = (DebugCell*)((char*)cell + skip);
    }
    cell->Set(debugFrames[frame]->bottomLeft, kAttributeWhite);
    cell++;
    for (int i = 0; i < width; i++) {
        cell->Set(debugFrames[frame]->bottom, kAttributeWhite);
        cell++;
    }
    cell->Set(debugFrames[frame]->bottomRight, kAttributeWhite);
    cell++;
    EndScreenUpdate();
}
