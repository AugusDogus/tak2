// The assignment of the properties of a menu item.
#include "game/functions.h"
#include "game/text.h"
#include "game/unit.h"

// Two members that are copied at once.
struct LayerAndVisible {
    S32 layer, visible;
};

// Copies an array of four elements. Counting up gives other code.
template <class T> static inline void CopyArray(T* to, const T* from)
{
    for (int i = 3; i != -1; i--, to++, from++) *to = *from;
}

UNIT_INLINE MenuItemProps& MenuItemProps::operator=(const MenuItemProps& o)
{
    MenuItemImage::operator=(o);
    imageHeight = o.imageHeight;
    pos = o.pos;
    (MenuItemPoint&)width = (const MenuItemPoint&)o.width;
    scale = o.scale;
    pivot = o.pivot;
    offset = o.offset;
    rotation = o.rotation;
    color = o.color;
    treeColor = o.treeColor;
    CopyArray(corners, o.corners);
    CopyArray(clip, o.clip);
    (LayerAndVisible&)layer = (const LayerAndVisible&)o.layer;
    shadow = o.shadow;
    matrix = o.matrix;
    unk_160 = o.unk_160;
    return *this;
}
