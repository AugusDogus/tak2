// The assignment of the properties of a menu item.
#include "game/functions.h"
#include "game/text.h"
#include "game/unit.h"

#ifndef WHOLE_UNIT       // there the compiler makes it
// Copies an array of four elements. Counting up gives other code.
template <class T> static inline void CopyArray(T* to, const T* from)
{
    for (int i = 3; i != -1; i--, to++, from++) *to = *from;
}

MenuItemProps& MenuItemProps::operator=(const MenuItemProps& o)
{
    MenuItemImage::operator=(o);
    imageHeight = o.imageHeight;
    pos = o.pos;
    size = o.size;
    scale = o.scale;
    pivot = o.pivot;
    offset = o.offset;
    rotation = o.rotation;
    color = o.color;
    treeColor = o.treeColor;
    CopyArray(corners, o.corners);
    CopyArray(clip, o.clip);
    state = o.state;
    shadow = o.shadow;
    matrix = o.matrix;
    unk_160 = o.unk_160;
    return *this;
}
#endif
