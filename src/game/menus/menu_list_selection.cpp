// MenuList, second part: the message above the entries, moving the selection, options of single entries, the layout of
// the visible entries and the highlight of the selected one.
#define OWNS_802CED68
#include "game/functions.h"
#include "game/menu.h"

const int kListIcons = 2;       // icons of a MenuListEntry

// Child of MenuList::entries: its neighbours are entries too. Casting the result of EzNode::GetNext instead makes
// UpdateSprites compile differently.
struct MenuListNode : EzNode {
    virtual MenuListEntry* GetNext();
};

// The next entry of the list, null after the last one.
static inline MenuListEntry* NextEntry(MenuListEntry* entry) { return ((MenuListNode*)entry)->GetNext(); }

// Bits of a float. The layout compares and tests its lengths as integers, which gives the same order for positive ones.
static inline int FloatBits(float f)
{
    union {
        float f;
        int bits;
    } u;
    u.f = f;
    return u.bits;
}
static inline int FloatBits(const F32* f) { return *(const S32*)f; }

void MenuList::SetMessage(const char* text) { message.SetText(text); }

void MenuList::SetMessageColor(float r, float g, float b, float a) { message.SetColor(r, g, b, a); }

void MenuList::SetMessageStyle(float height, float spacing, float justify)
{
    message.SetLineHeight(height);
    message.SetSpacing(spacing);
    message.SetJustify(justify);
}

void MenuList::SetMessageShadow(int on, int alpha, int x, int y) { message.SetShadow(on, alpha, x, y); }

// Distances of the entries from the edges of the panel, 0: size of the border.
void MenuList::SetMargins(float left, float right, float top, float bottom)
{
    marginLeft = left;
    marginRight = right;
    marginTop = top;
    marginBottom = bottom;
}

// ---- Selection ----

// Does nothing if the list is empty.
void MenuList::SelectFirst()
{
    if (entries.GetFirstChild()) {
        previous = selected;
        selected = (MenuListEntry*)entries.GetFirstChild();
        SelectionChanged();
    }
}

// Goes from the last entry to the first.
void MenuList::SelectNext()
{
    previous = selected;
    if (selected) {
        MenuListEntry* next = NextEntry(selected);
        wrapped = 0;
        selected = next;
        if (next) goto done;
    }
    wrapped = 1;
    selected = (MenuListEntry*)entries.GetFirstChild();
done:
    SelectionChanged();
}

// Goes from the first entry to the last.
void MenuList::SelectPrev()
{
    previous = selected;
    if (selected) {
        MenuListEntry* prev = (MenuListEntry*)selected->GetPrev();
        wrapped = 0;
        selected = prev;
        if (prev) goto done;
    }
    wrapped = 1;
    selected = (MenuListEntry*)entries.GetFirstChild();
    while (selected) {
        if (!NextEntry(selected)) break;
        selected = NextEntry(selected);
    }
done:
    SelectionChanged();
}

void MenuList::SelectLast()
{
    previous = selected;
    if (!selected) selected = (MenuListEntry*)entries.GetFirstChild();
    while (selected) {
        if (!NextEntry(selected)) break;
        selected = NextEntry(selected);
    }
    SelectionChanged();
}

// f gets the id of the chosen entry and arg.
void MenuList::SetCallback(void (*f)(int id, void* arg), int arg)
{
    callback = f;
    unk_AAFC = arg;
}

// Selects nothing if no entry has the id.
void MenuList::SelectItem(int id)
{
    previous = selected;
    selected = (MenuListEntry*)entries.GetFirstChild();
    while (selected && selected->GetId() != id) selected = NextEntry(selected);
    SelectionChanged();
}

int MenuList::GetSelectedId()
{
    if (!selected) return 0;
    return selected->id;
}

void MenuList::MenuList_v145(int v) { unk_AA60 = v; }

int MenuList::MenuList_v146() { return unk_AA60; }

int MenuList::TakeChoice()
{
    int id = choice;
    choice = kNoMenuId;
    return id;
}

void MenuList::Choose(int id)
{
    choice = id;
    if (callback) callback(id, (void*)unk_AAFC);
}

// ---- Entries ----

MenuListEntry* MenuList::FindItem(int id)
{
    for (MenuListEntry* entry = (MenuListEntry*)entries.GetFirstChild(); entry; entry = NextEntry(entry))
        if (entry->GetId() == id) return entry;
    return 0;
}

void MenuList::SetColumnCount(int n) { columnCount = n; }

void MenuList::SetEntryGap(float g) { entryGap = g; }

void MenuList::SetItemIcons(int id, void* textures, int image0, int image1)
{
    MenuListEntry* entry = FindItem(id);
    if (!entry) return;
    entry->icons[0].Init(textures, image0, 0, 1, 1);
    if (image1 == -1) return;
    entry->icons[1].Init(textures, image1, 0, 1, 1);
}

void MenuList::SetItemIconScale(int id, float x, float y)
{
    MenuListEntry* entry = FindItem(id);
    if (!entry) return;
    for (int i = 0; i < kListIcons; i++) entry->icons[i].SetScale(x, y);
}

void MenuList::SetItemIconOffset(int id, float x, float y)
{
    MenuListEntry* entry = FindItem(id);
    if (!entry) return;
    for (int i = 0; i < kListIcons; i++) entry->icons[i].SetOffset(x, y);
}

// Moves the text and the icons.
void MenuList::SetItemOffset(int id, float x, float y)
{
    MenuListEntry* entry = FindItem(id);
    if (!entry) return;
    for (int i = 0; i < kListIcons; i++) entry->icons[i].SetOffset(x, y);
    entry->text.SetOffset(x, y);
}

// Turns the blue bar behind the selected entry on or off.
void MenuList::ShowHighlight(int on)
{
    showHighlight = on;
    if (on) {
        highlight.Init(lbl_803DC248.textures, kNoImage, 0, 1, 1);
        highlight.SetPivot(0.5f, 0.5f);
        highlight.SetSize(16.0f, 16.0f);
        highlight.SetPos(0.0f, 0.0f);
        highlight.SetLayer(-140);
        highlight.SetCornerOffset(1, 0.0f, highlight.props.height * 0.5f);
        highlight.SetCornerOffset(2, 0.0f, highlight.props.height * -0.5f);
        highlight.SetCornerColor(0, 0.306f, 0.486f, 0.627f, 0.8f);
        highlight.SetCornerColor(1, 0.306f, 0.486f, 0.627f, 0.8f);
        highlight.SetCornerColor(2, 0.129f, 0.231f, 0.424f, 0.8f);
        highlight.SetCornerColor(3, 0.129f, 0.231f, 0.424f, 0.8f);
    } else {
        highlight.Clear();
    }
}

void MenuList::SetCenterSelected(int on) { centerSelected = on; }

void MenuList::SetEntriesOffset(float y) { entriesOffset = y; }

// ---- Layout ----

// Places the message, the entries that fit below it (in columnCount columns), the scroll bar, the highlight and the
// button hints. The visible part moves so that the selected entry is in it; the other entries get alpha 0.
void MenuList::UpdateSprites()
{
    MenuPanel::UpdateSprites();
    if (!selected) SelectFirst();

    float titleHeight = frame.title.GetTextHeight();
    float left = marginLeft;
    float right = marginRight;
    float top = marginTop;
    float bottom = marginBottom;
    if (FloatBits(left) == 0) left = frame.GetBorderWidth();
    if (FloatBits(right) == 0) right = frame.GetBorderWidth();
    if (FloatBits(top) == 0) top = frame.GetBorderHeight();
    if (FloatBits(top) < FloatBits(titleHeight)) top = titleHeight;
    if (FloatBits(bottom) == 0) {
        bottom = frame.GetBorderHeight();
        float hintsHeight = hints.props.height;
        if (FloatBits(bottom) < FloatBits(hintsHeight)) bottom = hintsHeight;
    }
    float width = props.width - left - right;
    float height = props.height - top - bottom;

    // The message gets the room that the entries leave, but at least minVisible entries stay visible.
    message.SetPivot(0.5f, 0.5f);
    float x = left;
    message.SetMaxSize(0.0f, height);
    float rowHeight = entryHeight;
    float messageHeight = message.GetTextHeight();
    int count = entries.GetChildCount();
    float listHeight = rowHeight * (float)count;
    scrollBar.props.treeColor.a = 0.0f;
    if (FloatBits(messageHeight) > 0) {
        if (messageHeight > height) messageHeight = height;
        float rest = height - listHeight;
        if (messageHeight < rest) messageHeight = rest;
    }
    listHeight = height - messageHeight;
    if (count > 0) {
        int rows = minVisible;
        if (count < rows) rows = count;
        float minHeight = rowHeight * (float)rows;
        if (listHeight < minHeight) {
            listHeight = minHeight;
            messageHeight = height - listHeight;
        }
    }
    message.SetPivot(message.GetJustify(), 0.5f);
    message.SetPos(props.width * 0.5f, messageHeight * 0.5f + top);

    if (count > 0) {
        if (FloatBits(messageHeight) == 0) {
            listHeight = rowHeight * (float)count;
            if (listHeight > height) listHeight = height;
        }
        int visible = (int)(listHeight / rowHeight);
        listHeight = (float)visible * rowHeight;
        int index = selected->GetIndex();
        int first = firstVisible;
        int last = lastVisible;
        if (index < first) first = index;
        else if (index > last) first = index - visible + 1;
        if (centerSelected) first = index - visible / 2;
        else if (first < 0) first = 0;
        last = first + visible - 1;
        firstVisible = first;
        lastVisible = last;

        float y = props.height - bottom - listHeight + rowHeight * 0.5f;
        if (FloatBits(messageHeight) == 0) y = height * 0.5f + top - listHeight * 0.5f + rowHeight * 0.5f;
        if (first != 0 || last != count - 1) {
            scrollBar.props.height = listHeight;
            scrollBar.props.pos.y = y - rowHeight * 0.5f;
            scrollBar.SetRange(0, count - 1);
            scrollBar.SetValue(index);
            scrollBar.SetTreeColor(1.0f, 1.0f, 1.0f, 0.4f);
            scrollBar.SetPageSize(last - first);
        }

        MenuListEntry* entry = (MenuListEntry*)entries.GetFirstChild();
        if (first < 0) y -= rowHeight * (float)first;
        y += entriesOffset;
        if (count < columnCount) columnCount = count;
        int perColumn = count / columnCount;
        int row = -1;
        float columnTop = y;
        int longColumns = count % columnCount;      // these have one entry more
        float columnWidth = width / (float)columnCount + 20.0f;
        if (columnCount > 1) x = 0.0f;
        for (int i = 0; i < count; i++) {
            if (i < first || i > last) {
                entry->text.SetTreeColor(1.0f, 1.0f, 1.0f, 0.0f);
                for (int k = 0; k < kListIcons; k++) entry->icons[k].SetTreeColor(1.0f, 1.0f, 1.0f, 0.0f);
            } else {
                if (columnCount > 1) {
                    row++;
                    entryPivot = 0.0f;
                    int extra;
                    if (longColumns > 0) extra = 1;
                    else extra = 0;
                    if (row >= perColumn + extra) {
                        row = 0;
                        longColumns--;
                        y = columnTop;
                        x += columnWidth;
                    }
                }
                float nextY = y + rowHeight;
                entry->text.SetTreeColor(1.0f, 1.0f, 1.0f, 1.0f);
                for (int k = 0; k < kListIcons; k++) entry->icons[k].SetTreeColor(1.0f, 1.0f, 1.0f, 1.0f);
                entry->text.SetPivot(entryPivot, 0.5f);
                entry->text.SetLineHeight(rowHeight);
                entry->text.SetSpacing(entrySpacing);
                entry->text.SetShadow(entryShadow, entryShadowAlpha, entryShadowX, entryShadowY);
                if (entry->text.anims && !entry->text.anims->color.a.IsRunning())
                    entry->text.SetColor(entryColor.r, entryColor.g, entryColor.b, entryColor.a);
                entry->text.SetWrapWidth(entryWrapWidth);
                entry->text.SetMaxSize(width, 0.0f);
                entry->text.SetPos(width * entryPivot + x, y);

                // The icons are squares in a row, left of the text.
                if (entry->icons[0].props.textures) {
                    TextBounds bounds;
                    entry->text.GetTextBounds(&bounds);
                    int iconCount = 0;
                    for (int k = 0; k < kListIcons; k++)
                        if (entry->icons[k].props.textures) iconCount++;
                    if (iconCount > 0) {
                        for (int k = 0; k < iconCount; k++) {
                            entry->icons[k].SetPivot(0.5f, 0.5f);
                            entry->icons[k].SetSize(bounds.height, bounds.height);
                            entry->icons[k].SetShadow(1, 255, 2, 2);
                            entry->icons[k].SetPos(bounds.left - bounds.height * 0.5f - (float)(iconCount - 1) * bounds.height + bounds.height * (float)k,
                                                   bounds.top + bounds.height * 0.5f);
                            entry->icons[k].ShowSelf();
                        }
                    }
                }

                if (entry == selected) {
                    TextBounds bounds;
                    entry->text.GetTextBounds(&bounds);
                    if (FloatBits(&selectedColor.a) && entry->text.anims && !entry->text.anims->color.a.IsRunning())
                        entry->text.SetColor(selectedColor.r, selectedColor.g, selectedColor.b, selectedColor.a);
                    entry->text.AddChild(&highlight);
                    if (showHighlight) {
                        float barWidth = width - 12.0f;
                        if (columnCount > 1) {
                            highlight.SetPos(x, 0.0f);
                            highlight.SetSize(columnWidth, bounds.height * 0.55f);
                        } else {
                            highlight.SetPos(x, 0.0f);
                            highlight.SetSize(barWidth, bounds.height * 0.55f);
                        }
                        float edge = -(x + 12.0f + left + right) * 0.5f;
                        highlight.SetCornerOffset(0, edge, highlight.props.height * -0.28f);
                        highlight.SetCornerOffset(1, 0.0f, highlight.props.height * -0.28f);
                        highlight.SetCornerOffset(2, 0.0f, highlight.props.height * 0.28f);
                        highlight.SetCornerOffset(3, edge, highlight.props.height * 0.28f);
                        for (int k = 0; k < kListIcons; k++)
                            if (entry->icons[k].props.textures) highlight.Move(-entry->icons[k].props.width, 0.0f);
                    }
                }
                y = nextY + entryGap;
            }
            entry = ((MenuListNode*)entry)->GetNext();
        }
    }

    backFrame.HideBack();
    hints.SetSize(width, bottom);
    hints.SetPivot(0.5f, 0.5f);
    hints.SetPos(props.width * 0.5f, props.height - bottom * 0.5f);
}

// ---- Highlight of the selected entry ----

void MenuList::SelectionChanged()
{
    if (previous != selected) {
        if (previous) {
            OnItemDeselected();
            MenuList_v162();
        }
        if (selected) OnItemSelected();
    }
}

// Scales the selected entry to selectedScale at once and gives it selectedColor.
void MenuList::OnItemSelected()
{
    MenuListEntry* entry = selected;
    if (entry) {
        const Vec2f* scale = &selectedScale;
        entry->text.anims->scale.x.SetKey(0.0f, entry->text.props.scale.x);
        entry->text.anims->scale.x.SetKey(0.0f, scale->x);
        entry->text.anims->scale.x.SetEaseIn(1);
        entry->text.anims->scale.x.Restart(0);
        entry->text.anims->scale.y.SetKey(0.0f, entry->text.props.scale.y);
        entry->text.anims->scale.y.SetKey(0.0f, scale->y);
        entry->text.anims->scale.y.SetEaseIn(1);
        entry->text.anims->scale.y.Restart(0);
        entry->text.SetColor(selectedColor.r, selectedColor.g, selectedColor.b, selectedColor.a);
    }
}

// Gives the entry that was selected before its size and colour back.
void MenuList::OnItemDeselected()
{
    MenuListEntry* entry = previous;
    if (entry) {
        entry->text.anims->scale.x.SetKey(0.0f, entry->text.props.scale.x);
        entry->text.anims->scale.x.SetKey(0.0f, 1.0f);
        entry->text.anims->scale.x.SetEaseIn(1);
        entry->text.anims->scale.x.Restart(0);
        entry->text.anims->scale.y.SetKey(0.0f, entry->text.props.scale.y);
        entry->text.anims->scale.y.SetKey(0.0f, 1.0f);
        entry->text.anims->scale.y.SetEaseIn(1);
        entry->text.anims->scale.y.Restart(0);
        entry->text.SetColor(entryColor.r, entryColor.g, entryColor.b, entryColor.a);
    }
}

void MenuList::MenuList_v162() { MenuList_v163(); }

void MenuList::MenuList_v163() {}
