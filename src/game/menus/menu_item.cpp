// MenuItem, the base of every widget: the tree of items, the size of the menu screen, the list of items to draw,
// texture and position.
#define OWNS_802D04E0
#include "game/functions.h"
#include "game/files.h"
#include "game/gfx.h"
#include "game/text.h"
#include "game/texture.h"

extern "C" {
extern S32 lbl_803A96D8[16];            // one number per frame, the newest first; nothing but zeros is stored

TextureSet* FindTextures(int type, const char* name, void* textures, int) asm("dblFindSection");
int TextureWidth(U16 id) asm("TexBind__GetWidth");
int TextureHeight(U16 id) asm("TexBind__GetHeight");
}

const int kTextureRotated = 8;          // flag of a texture that is stored turned by 90 degrees
const int kNoImageSize = 64;

// One part of an image that is made of several textures, TextureSet::palettes points to them.
struct ImagePart {
    U16 unk_00, unk_02;
    U16 x, y;
    U16 texture;
    U16 width, height;
    U16 last;                           // index of the last part, in the first part of an image
};
SIZE_CHECK(ImagePart, 0x10);

// The properties as words, to copy them without the assignment of MenuItemProps.
struct MenuItemPropsWords {
    S32 words[sizeof(MenuItemProps) / 4];
};

// Bit test, so -0 counts as not zero.
static inline int IsZero(const F32& f) { return *(const S32*)&f == 0; }

MenuItem::MenuItem()
{
    treeReleased = 1;
    parent = 0;
    firstChild = 0;
    next = 0;
    prev = 0;
    props.textureSet = 0;
    props.textures = 0;
    props.image = 0;
    props.imageWidth = 0;
    props.imageHeight = 0;
    props.unk_160 = 0;
    anims = 0;
    sprites.textureSet = 0;
    sprites.textures = 0;
    sprites.image = 0;
    sprites.quads = 0;
    sprites.count = 0;
    sprites.shadowQuads = 0;
    sprites.shadowCount = 0;
    nextQueued = 0;
    queued = 0;
    MenuItem::Reset();
}

// Only the first child is taken out of the tree, the others keep a pointer to this item.
MenuItem::~MenuItem()
{
    MenuItem::UnqueueDraw();
    MenuItem::Clear();
    RemoveFromParent();
    if (firstChild) firstChild->RemoveFromParent();
}

// ---- Tree ----

void MenuItem::SetParent(MenuItem* p)
{
    RemoveFromParent();
    if (p) p->AddChild(this);
}

int MenuItem::HasNoSprites()
{
    return !sprites.count && !sprites.shadowCount;
}

void MenuItem::MarkParentsUnreleased()
{
    if (parent) {
        parent->treeReleased = 0;
        parent->MarkParentsUnreleased();
    }
}

// Appends the child to the list of children.
void MenuItem::AddChild(MenuItem* child)
{
    if (!child || child == this) return;
    child->RemoveFromParent();
    if (treeReleased) {
        int released = 0;
        if (child->treeReleased) {
            if (child->HasNoSprites()) released = 1;
        }
        treeReleased = released;
        if (!released) MarkParentsUnreleased();
    }
    if (!firstChild) {
        firstChild = child;
    } else {
        MenuItem* last = firstChild;
        while (last->next) last = last->next;
        last->next = child;
        child->prev = last;
    }
    child->parent = this;
}

void MenuItem::RemoveFromParent()
{
    MenuItem* p = parent;
    if (p && p->firstChild == this) p->firstChild = next;
    if (next) next->prev = prev;
    if (prev) prev->next = next;
    parent = 0;
    next = 0;
    prev = 0;
}

int MenuItem::CountChildren()
{
    int count = 0;
    for (MenuItem* c = firstChild; c; c = c->next) count++;
    return count;
}

// ---- Size of the menu screen ----

// Sets the size of the screen that the menus see, 0: the size of the real one.
extern "C" void SetMenuScreenSize(float width, float height)
{
    gScreenWidthOverride = width;
    gScreenHeightOverride = height;
}

extern "C" float GetScreenWidthF()
{
    float w = gScreenWidthOverride;
    if (w == 0.0f) return (float)gScreenWidth.width;
    return w;
}

extern "C" float GetScreenHeightF()
{
    float h = gScreenHeightOverride;
    if (h == 0.0f) return (float)gScreenWidth.height;
    return h;
}

// ---- Items queued for drawing ----

// Draws the queued items and empties the queue.
extern "C" void MenuItem__DrawQueued()
{
    MenuItem* item = lbl_80406380;
    for (int i = 15; i > 0; i--) lbl_803A96D8[i] = lbl_803A96D8[i - 1];
    for (; item; item = item->nextQueued) {
        item->queued = 0;
        item->DrawSelf();
    }
    lbl_803A96D8[0] = 0;
    lbl_80406380 = 0;
    lbl_80406384 = 0;
}

// Empties the queue without drawing.
extern "C" void MenuItem__ClearDrawQueue()
{
    for (MenuItem* item = lbl_80406380; item; item = item->nextQueued) item->queued = 0;
    lbl_80406380 = 0;
    lbl_80406384 = 0;
}

// ---- Setup ----

void MenuItem::Init(void* textures, U32 image, int a, int b, int c)
{
    SetTexture(textures, image, a, b, c);
    MenuItem_v94();
}

// Copies the properties only: no children, animators or screen quads.
void MenuItem::CopyProperties(const MenuItem* from)
{
    if (!from) return;
    *(MenuItemPropsWords*)&props = *(const MenuItemPropsWords*)&from->props;
}

void MenuItem::Clear()
{
    SetTexture(0, 0, 0, 1, 1);
    ReleaseSprites();
    DestroyAnimSet();
}

void MenuItem::ClearTree()
{
    Clear();
    for (MenuItem* c = firstChild; c; c = c->next) c->ClearTree();
}

// An opaque white item at (0, 0) in the size of its image, with a shadow that is switched off.
void MenuItem::Reset()
{
    SetPos(0.0f, 0.0f);
    SetSize((float)props.imageWidth, (float)props.imageHeight);
    SetRotation(0.0f);
    SetPivot(0.0f, 0.0f);
    SetOffset(0.0f, 0.0f);
    SetScale(1.0f, 1.0f);
    SetColor(1.0f, 1.0f, 1.0f, 1.0f);
    SetTreeColor(1.0f, 1.0f, 1.0f, 1.0f);
    SetCornerColor(0, 1.0f, 1.0f, 1.0f, 1.0f);
    SetCornerColor(1, 1.0f, 1.0f, 1.0f, 1.0f);
    SetCornerColor(2, 1.0f, 1.0f, 1.0f, 1.0f);
    SetCornerColor(3, 1.0f, 1.0f, 1.0f, 1.0f);
    SetCornerOffset(0, 0.0f, 0.0f);
    SetCornerOffset(1, 0.0f, 0.0f);
    SetCornerOffset(2, 0.0f, 0.0f);
    SetCornerOffset(3, 0.0f, 0.0f);
    SetCornerUV(0, 0.0f, 0.0f);
    SetCornerUV(1, 1.0f, 0.0f);
    SetCornerUV(2, 1.0f, 1.0f);
    SetCornerUV(3, 0.0f, 1.0f);
    SetClipRect(0.0f, 0.0f, 1.0f, 1.0f);
    SetShadow(0, 255, 2, 2);
    SetLayer(0);
    ShowSelf();
}

// ---- Drawing ----

// Queues the item and its children. An item without children that is hidden or transparent only gives its screen quads
// back, and a transparent treeColor does that for the whole subtree.
void MenuItem::Draw()
{
    Update();
    if (!firstChild && (IsZero(props.color.a) || !props.visible)) {
        ReleaseSprites();
    } else if (IsZero(props.treeColor.a)) {
        ReleaseTreeSprites();
    } else {
        QueueDraw();
        for (MenuItem* c = firstChild; c; c = c->next) c->Draw();
    }
}

void MenuItem::DrawSelf()
{
    if ((!props.visible || props.color.a == 0.0f) && !firstChild) {
        ReleaseSprites();
    } else {
        MenuItem_v98();
        UpdateMatrix();
        UpdateSprites();
    }
}

// Appends the item to the queue that MenuItem__DrawQueued draws.
void MenuItem::QueueDraw()
{
    if (queued) return;
    if (!lbl_80406380) lbl_80406380 = this;
    if (lbl_80406384) lbl_80406384->nextQueued = this;
    lbl_80406384 = this;
    nextQueued = 0;
    queued = 1;
}

// Takes the item out of the queue, but `queued` stays set.
void MenuItem::UnqueueDraw()
{
    if (!queued) return;
    MenuItem* first = lbl_80406380;
    if (first == this) {
        if (lbl_80406384 == this) {
            lbl_80406384 = 0;
            lbl_80406380 = 0;
        } else {
            lbl_80406380 = nextQueued;
        }
        return;
    }
    MenuItem* before = first;
    for (;;) {
        if (before->nextQueued == this) break;
        before = before->nextQueued;
        if (!before) return;
    }
    if (lbl_80406384 == this) lbl_80406384 = before;
    before->nextQueued = nextQueued;
}

void MenuItem::ReleaseSprites()
{
    DeleteSprites();
    DeleteShadowSprites();
}

void MenuItem::ReleaseTreeSprites()
{
    ReleaseSprites();
    if (treeReleased == 0) {
        for (MenuItem* c = firstChild; c; c = c->next) c->ReleaseTreeSprites();
        treeReleased = 1;
    }
}

void MenuItem::MenuItem_v13()
{
}

// ---- Texture ----

void MenuItem::ClearTexture()
{
    SetTexture(0, 0, 0, 1, 1);
}

// Chooses an image of a texture database, kNoImage for a plain colour, and measures it. An image of several parts is as
// large as the rectangle around them.
void MenuItem::SetTexture(void* textures, U32 image, int, int, int)
{
    if (textures) {
        if (props.textures != textures) {
            props.textureSet = FindTextures(kChunkTextures, "1000", textures, 0);
            if (!props.textureSet) props.textureSet = FindTextures(kChunkTextures86, "1000", textures, 0);
        }
    }
    if (!textures) {
        props.textureSet = 0;
        props.textures = 0;
        props.image = 0;
    }
    TextureSet* set = props.textureSet;
    if (!set) return;
    if (image != kNoImage) image %= (U32)set->count;
    if (props.textures == textures && props.image == image) return;
    int h = 0;
    props.textures = textures;
    props.image = image;
    int w = 0;
    props.imageWidth = h;
    props.imageHeight = h;
    if (image == kNoImage) {
        props.imageWidth = kNoImageSize;
        props.imageHeight = kNoImageSize;
        return;
    }
    if (!set->paletteCount) {
        U16 id = TextureSet__GetTexture(set, image);
        if (TexBind__TestFlags(id, kTextureRotated)) {
            props.imageWidth = TextureHeight(id);
            props.imageHeight = TextureWidth(id);
        } else {
            props.imageWidth = TextureWidth(id);
            props.imageHeight = TextureHeight(id);
        }
        return;
    }
    // The sum of integers keeps the operands of the add in this order.
    ImagePart* parts = (ImagePart*)(image * sizeof(ImagePart) + (int)set->palettes);
    for (int i = 0; i <= parts->last; i++) {
        S16 right = parts[i].width + parts[i].x;
        S16 bottom = parts[i].height + parts[i].y;
        if (w < right) w = right;
        if (h < bottom) h = bottom;
    }
    props.imageWidth = w;
    props.imageHeight = h;
}

// Another image of the same database.
void MenuItem::SetImage(U32 image, int a, int b, int c)
{
    SetTexture(props.textures, image, a, b, c);
}

// ---- Position ----

void MenuItem::SetPos(float x, float y)
{
    props.pos.x = x;
    props.pos.y = y;
}

void MenuItem::GetPos(F32* x, F32* y)
{
    *x = props.pos.x;
    *y = props.pos.y;
}

void MenuItem::SetScreenPos(float x, float y)
{
    SetPos(x * GetScreenWidthF(), y * GetScreenHeightF());
}
