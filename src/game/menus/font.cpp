// Font: bitmap fonts made of a glyph table (NAME.fnt) and a texture database (NAME.dbl), and the default font.
#include "game/functions.h"
#include "game/files.h"
#include "game/text.h"

extern "C" {
// With the types of functions.h the compiler converts the texture number and Load changes.
int File_OpenNamed(File* file, const char* name, int mode, int) asm("File__Open_801BF63C");
char* TextureSet_GetTexture(char* set, int i) asm("TextureSet__GetTexture");
unsigned Texture_GetWidth(char* texture) asm("TexBind__GetWidth");
unsigned Texture_GetHeight(char* texture) asm("TexBind__GetHeight");
}

Font gDefaultFont;

const float kFixedToFloat = 1.0f / 65536.0f;    // the metrics of a .fnt file are 16.16 fixed point

static inline char* Bytes(S16& v) { return (char*)&v; }

// The .fnt files are little-endian.
static inline void SwapBytes(S16& x) {
    S16 from = x;
    S16 to;
    char* s = Bytes(from);
    char* d = Bytes(to);
    d[0] = s[1];
    d[1] = s[0];
    x = to;
}

static inline void SwapBytes(S32& x) {
    S32 from = x;
    S32 to;
    char* s = (char*)&from;
    char* d = (char*)&to;
    d[0] = s[3];
    d[1] = s[2];
    d[2] = s[1];
    d[3] = s[0];
    x = to;
}

Font::Font() { textures = 0; }

Font::~Font() { Release(); }

extern "C" {

// Loads the default font.
void DefaultFont__Load(const char* name) { gDefaultFont.Load(name); }

// Releases the default font.
void DefaultFont__Release() { gDefaultFont.Release(); }

// The default font.
Font* DefaultFont__Get() { return &gDefaultFont; }

}

// Returns 1 if the texture was found. The old font is released first, also when the new one cannot be loaded.
int Font::Load(const char* name) {
    Release();
    File stream;
    File__Construct(&stream);
    if (!File_OpenNamed(&stream, CMenuItem__Printf("%s.fnt", name), File::kRead, 0)) {
        File__Close(&stream, 2);
        return 0;
    }
    FontFile* table = &file;
    File__Read(&stream, table, sizeof(FontFile));
    int loaded = 0;
    File__Release(&stream);
    int i;
    for (i = 0; i < 256; i++) {
        SwapBytes(file.glyphs[i].u0);
        SwapBytes(file.glyphs[i].v0);
        SwapBytes(file.glyphs[i].u1);
        SwapBytes(file.glyphs[i].v1);
        SwapBytes(file.glyphs[i].left);
        SwapBytes(file.glyphs[i].top);
        SwapBytes(file.glyphs[i].right);
        SwapBytes(file.glyphs[i].unk_14);
        SwapBytes(file.glyphs[i].advance);
    }
    SwapBytes(table->ascent);
    SwapBytes(table->unk_1C04[0]);
    SwapBytes(table->unk_1C04[1]);
    SwapBytes(table->unk_1C04[2]);
    SwapBytes(table->descent);
    textures = (void*)dblLoad(CMenuItem__Printf("%s.dbl", name), 0, 0);
    if (textures) {
        char* set = dblFindSection(0x82, "1000", (DatabaseFile*)textures, 0);
        if (!set) set = dblFindSection(0x86, "1000", (DatabaseFile*)textures, 0);
        if (set) {
            char* texture = TextureSet_GetTexture(set, 0);
            loaded = 1;
            textureWidth = Texture_GetWidth(texture);
            textureHeight = Texture_GetHeight(texture);
        }
    }
    // Centres the digits in the space of the zero.
    for (i = '0'; i <= '9'; i++) {
        int shift = (file.glyphs['0'].right - file.glyphs[i].right) >> 1;
        file.glyphs[i].left += shift;
        file.glyphs[i].advance += shift;
    }
    for (i = 0; i < 256; i++) {
        glyphs[i].u0 = file.glyphs[i].u0 / textureWidth;
        glyphs[i].u1 = file.glyphs[i].u1 / textureWidth;
        glyphs[i].v0 = file.glyphs[i].v0 / textureHeight;
        glyphs[i].v1 = file.glyphs[i].v1 / textureHeight;
        glyphs[i].left = file.glyphs[i].left * kFixedToFloat;
        glyphs[i].top = file.glyphs[i].top * kFixedToFloat;
        glyphs[i].right = file.glyphs[i].right * kFixedToFloat;
        glyphs[i].unk_1C = file.glyphs[i].unk_14 * kFixedToFloat;
        glyphs[i].advance = file.glyphs[i].advance * kFixedToFloat;
    }
    image = 0;
    ascent = file.ascent * kFixedToFloat;
    unk_4028[0] = file.unk_1C04[0] * kFixedToFloat;
    unk_4028[1] = file.unk_1C04[1] * kFixedToFloat;
    unk_4028[2] = file.unk_1C04[2] * kFixedToFloat;
    descent = file.descent * kFixedToFloat;
    File__Close(&stream, 2);
    return loaded;
}

void Font::Release() {
    if (textures) {
        Database__UnloadFile((DatabaseFile*)textures, 0);
        textures = 0;
    }
}

float Font::GetAscent() { return ascent; }

float Font::GetDescent() { return descent; }

// The functions named Dropped here and in the other files of the menus are not in the game: SN's linker dropped what
// nothing calls, but kept the constants. What their code did is a guess.
extern "C" float Font__Dropped1(Font* font, const char* text)
{
    float width = 0.0f;
    for (; *text; text++) width += font->glyphs[(U8)*text].advance;
    return width;
}

extern "C" float Font__Dropped2(Font* font, const char* text)
{
    float height = 0.0f;
    for (; *text; text++)
        if (height < font->glyphs[(U8)*text].top) height = font->glyphs[(U8)*text].top;
    return height;
}
