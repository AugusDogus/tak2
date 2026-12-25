// TextRow, a line of eight texts, and TextRowTree, a tree of such lines.
#define OWNS_802D4B74
#include "game/functions.h"
#include "game/menu.h"

TextRow::TextRow()
{
    for (int i = 0; i < 8; i++) root.AddChild(&columns[i]);
}

TextRow::~TextRow() {}

void TextRow::SetColumnText(int i, const char* s) { columns[i].SetText(s); }

const char* TextRow::GetColumnText(int i) { return columns[i].GetText(); }

void TextRow::SetId(int n) { id = n; }

int TextRow::GetId() { return id; }

TextRowTree::~TextRowTree()
{
    TextRowTree::DeleteRows();
}

// Deletes the rows beside and directly below the root; a row takes itself out of the list when it is deleted.
// Rows on deeper levels are not deleted.
void TextRowTree::DeleteRows()
{
    while (root.next) delete root.next;
    while (root.firstChild) delete root.firstChild;
}

void TextRowTree::Draw() {}

// Adds a row below the current one. Returns its id, one more than the last, or 0 if there is no memory.
int TextRowTree::AddRow(const char* text)
{
    TextRow* row = new TextRow;
    int result;
    if (!row) result = 0;
    else {
        lastId = lastId + 1;
        row->SetColumnText(0, text);
        row->SetId(lastId);
        row->SetParent(current);
        lastRow = row;
        result = lastId;
    }
    return result;
}

// The next rows go below the row added last.
TextRow* TextRowTree::EnterLastRow()
{
    TextRow* row = lastRow;
    if (row) current = row;
    return current;
}

// The next rows go beside the current one, unless it is the root.
void TextRowTree::LeaveRow()
{
    TextRow* row = current;
    if (row == &root) return;
    current = (TextRow*)row->parent;
}
