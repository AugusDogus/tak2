// MenuItemAnimSet: the animators for all properties of a menu item, and what is done with all of them at once.
#define OWNS_802D04E0
#include "game/functions.h"
#include "game/text.h"

MenuItemAnimSet::MenuItemAnimSet()
{
}

MenuItemAnimSet::~MenuItemAnimSet()
{
}

// Every animator writes to its property of the item from now on.
void MenuItemAnimSet::Bind(MenuItem* item)
{
    if (!item) return;
    image.SetUIntTarget(&item->props.image);
    pos.x.SetTarget(&item->props.pos.x);
    pos.y.SetTarget(&item->props.pos.y);
    size.x.SetTarget(&item->props.width);
    size.y.SetTarget(&item->props.height);
    scale.x.SetTarget(&item->props.scale.x);
    scale.y.SetTarget(&item->props.scale.y);
    color.a.SetTarget(&item->props.color.a);
    color.r.SetTarget(&item->props.color.r);
    color.g.SetTarget(&item->props.color.g);
    color.b.SetTarget(&item->props.color.b);
    treeColor.a.SetTarget(&item->props.treeColor.a);
    treeColor.r.SetTarget(&item->props.treeColor.r);
    treeColor.g.SetTarget(&item->props.treeColor.g);
    treeColor.b.SetTarget(&item->props.treeColor.b);
    rotation.SetTarget(&item->props.rotation);
    pivot.x.SetTarget(&item->props.pivot.x);
    pivot.y.SetTarget(&item->props.pivot.y);
    offset.x.SetTarget(&item->props.offset.x);
    offset.y.SetTarget(&item->props.offset.y);
    for (int i = 0; i < 4; i++) {
        corners[i].x.SetTarget(&item->props.corners[i].x);
        corners[i].y.SetTarget(&item->props.corners[i].y);
        corners[i].r.SetTarget(&item->props.corners[i].r);
        corners[i].g.SetTarget(&item->props.corners[i].g);
        corners[i].b.SetTarget(&item->props.corners[i].b);
        corners[i].a.SetTarget(&item->props.corners[i].a);
        corners[i].u.SetTarget(&item->props.corners[i].u);
        corners[i].v.SetTarget(&item->props.corners[i].v);
        clip[i].x.SetTarget(&item->props.clip[i].x);
        clip[i].y.SetTarget(&item->props.clip[i].y);
    }
}

void MenuItemAnimSet::SetLayers(int layer)
{
    image.SetLayer(layer);
    pos.x.SetLayer(layer);
    pos.y.SetLayer(layer);
    size.x.SetLayer(layer);
    size.y.SetLayer(layer);
    scale.x.SetLayer(layer);
    scale.y.SetLayer(layer);
    color.a.SetLayer(layer);
    color.r.SetLayer(layer);
    color.g.SetLayer(layer);
    color.b.SetLayer(layer);
    treeColor.a.SetLayer(layer);
    treeColor.r.SetLayer(layer);
    treeColor.g.SetLayer(layer);
    treeColor.b.SetLayer(layer);
    rotation.SetLayer(layer);
    pivot.x.SetLayer(layer);
    pivot.y.SetLayer(layer);
    offset.x.SetLayer(layer);
    offset.y.SetLayer(layer);
    for (int i = 0; i < 4; i++) {
        corners[i].x.SetLayer(layer);
        corners[i].y.SetLayer(layer);
        corners[i].r.SetLayer(layer);
        corners[i].g.SetLayer(layer);
        corners[i].b.SetLayer(layer);
        corners[i].a.SetLayer(layer);
        corners[i].u.SetLayer(layer);
        corners[i].v.SetLayer(layer);
        clip[i].x.SetLayer(layer);
        clip[i].y.SetLayer(layer);
    }
}

void MenuItemAnimSet::RestartAll(int loop)
{
    image.Restart(loop);
    pos.x.Restart(loop);
    pos.y.Restart(loop);
    size.x.Restart(loop);
    size.y.Restart(loop);
    scale.x.Restart(loop);
    scale.y.Restart(loop);
    color.a.Restart(loop);
    color.r.Restart(loop);
    color.g.Restart(loop);
    color.b.Restart(loop);
    treeColor.a.Restart(loop);
    treeColor.r.Restart(loop);
    treeColor.g.Restart(loop);
    treeColor.b.Restart(loop);
    rotation.Restart(loop);
    pivot.x.Restart(loop);
    pivot.y.Restart(loop);
    offset.x.Restart(loop);
    offset.y.Restart(loop);
    for (int i = 0; i < 4; i++) {
        corners[i].x.Restart(loop);
        corners[i].y.Restart(loop);
        corners[i].r.Restart(loop);
        corners[i].g.Restart(loop);
        corners[i].b.Restart(loop);
        corners[i].a.Restart(loop);
        corners[i].u.Restart(loop);
        corners[i].v.Restart(loop);
        clip[i].x.Restart(loop);
        clip[i].y.Restart(loop);
    }
}

void MenuItemAnimSet::StartAll(int loop)
{
    image.Start(loop);
    pos.x.Start(loop);
    pos.y.Start(loop);
    size.x.Start(loop);
    size.y.Start(loop);
    scale.x.Start(loop);
    scale.y.Start(loop);
    color.a.Start(loop);
    color.r.Start(loop);
    color.g.Start(loop);
    color.b.Start(loop);
    treeColor.a.Start(loop);
    treeColor.r.Start(loop);
    treeColor.g.Start(loop);
    treeColor.b.Start(loop);
    rotation.Start(loop);
    pivot.x.Start(loop);
    pivot.y.Start(loop);
    offset.x.Start(loop);
    offset.y.Start(loop);
    for (int i = 0; i < 4; i++) {
        corners[i].x.Start(loop);
        corners[i].y.Start(loop);
        corners[i].r.Start(loop);
        corners[i].g.Start(loop);
        corners[i].b.Start(loop);
        corners[i].a.Start(loop);
        corners[i].u.Start(loop);
        corners[i].v.Start(loop);
        clip[i].x.Start(loop);
        clip[i].y.Start(loop);
    }
}

void MenuItemAnimSet::StopAll()
{
    image.Stop();
    pos.x.Stop();
    pos.y.Stop();
    size.x.Stop();
    size.y.Stop();
    scale.x.Stop();
    scale.y.Stop();
    color.a.Stop();
    color.r.Stop();
    color.g.Stop();
    color.b.Stop();
    treeColor.a.Stop();
    treeColor.r.Stop();
    treeColor.g.Stop();
    treeColor.b.Stop();
    rotation.Stop();
    pivot.x.Stop();
    pivot.y.Stop();
    offset.x.Stop();
    offset.y.Stop();
    for (int i = 0; i < 4; i++) {
        corners[i].x.Stop();
        corners[i].y.Stop();
        corners[i].r.Stop();
        corners[i].g.Stop();
        corners[i].b.Stop();
        corners[i].a.Stop();
        corners[i].u.Stop();
        corners[i].v.Stop();
        clip[i].x.Stop();
        clip[i].y.Stop();
    }
}

void MenuItemAnimSet::ClearAllKeys()
{
    image.ClearKeys();
    pos.x.ClearKeys();
    pos.y.ClearKeys();
    size.x.ClearKeys();
    size.y.ClearKeys();
    scale.x.ClearKeys();
    scale.y.ClearKeys();
    color.a.ClearKeys();
    color.r.ClearKeys();
    color.g.ClearKeys();
    color.b.ClearKeys();
    treeColor.a.ClearKeys();
    treeColor.r.ClearKeys();
    treeColor.g.ClearKeys();
    treeColor.b.ClearKeys();
    rotation.ClearKeys();
    pivot.x.ClearKeys();
    pivot.y.ClearKeys();
    offset.x.ClearKeys();
    offset.y.ClearKeys();
    for (int i = 0; i < 4; i++) {
        corners[i].x.ClearKeys();
        corners[i].y.ClearKeys();
        corners[i].r.ClearKeys();
        corners[i].g.ClearKeys();
        corners[i].b.ClearKeys();
        corners[i].a.ClearKeys();
        corners[i].u.ClearKeys();
        corners[i].v.ClearKeys();
        clip[i].x.ClearKeys();
        clip[i].y.ClearKeys();
    }
}
