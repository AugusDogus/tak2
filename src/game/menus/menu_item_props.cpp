// The assignment of the properties of a menu item.
#define OWNS_8018770C
#include "game/functions.h"
#include "game/text.h"

// The corners and the clip points have an assignment of their own: the arrays are then copied element by element.
struct CornerCopy {
    MenuItemVertex vertex;
    CornerCopy& operator=(const CornerCopy& o) { vertex = o.vertex; return *this; }
};
struct ClipCopy {
    MenuItemPoint point;
    ClipCopy& operator=(const ClipCopy& o) { point = o.point; return *this; }
};

// MenuItemProps with its members in groups, each of which is copied as a whole.
struct MenuItemPropsGroups {
    struct Image {
        TextureSet* textureSet;
        void* textures;
        U32 image;
        S32 width;
    } image;
    S32 imageHeight;                        // 0x10
    Vec2f pos;
    MenuItemPoint size;                     // 0x1C
    Vec2f scale;
    Vec2f pivot;
    Vec2f offset;
    F32 rotation;                           // 0x3C
    MenuItemColor color;
    MenuItemColor treeColor;
    struct Corners {
        CornerCopy items[4];
    } corners;                              // 0x60
    struct Clip {
        ClipCopy items[4];
    } clip;                                 // 0xE0
    struct Order {
        S32 layer;
        S32 visible;
    } order;                                // 0x100
    struct Shadow {
        S32 on;
        U8 alpha;
        S8 x, y;
        char unk_07;
    } shadow;                               // 0x108
    Mtx44 matrix;                           // 0x110
    S32 unk_150;
};
SIZE_CHECK(MenuItemPropsGroups, sizeof(MenuItemProps));

MenuItemProps& MenuItemProps::operator=(const MenuItemProps& o)
{
    MenuItemPropsGroups& to = (MenuItemPropsGroups&)*this;
    const MenuItemPropsGroups& from = (const MenuItemPropsGroups&)o;
    to.image = from.image;
    to.imageHeight = from.imageHeight;
    to.pos = from.pos;
    to.size = from.size;
    to.scale = from.scale;
    to.pivot = from.pivot;
    to.offset = from.offset;
    to.rotation = from.rotation;
    to.color = from.color;
    to.treeColor = from.treeColor;
    to.corners = from.corners;
    to.clip = from.clip;
    to.order = from.order;
    to.shadow = from.shadow;
    to.matrix = from.matrix;
    to.unk_150 = from.unk_150;
    return *this;
}
