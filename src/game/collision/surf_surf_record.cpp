// SurfSurfRecord, the bounce and the slide of every pair of surface types (tables\SurfSurf.tbd), and its editor side, a table
// of cells that is kept in a .var file.
#include "game/functions.h"
#include "game/rigid_body.h"
#include "game/surface_pairs.h"
#include "game/inline/record_table.h"
#include "game/inline/surf_surf.h"

SurfSurfRecord gSurfSurfRecord;
template char* RecordTable<SurfacePair>::directory;

SurfSurfRecord::SurfSurfRecord() { properties = 0; }

SurfSurfRecord::~SurfSurfRecord() { SurfSurfRecord::FreeCells(); }

extern "C" {
// What happens between two surface types, 0 if the table has no such pair.
SurfacePair* SurfSurf__GetPairCell(SurfSurfRecord* self, int a, int b)
{
    int pair = self->table->GetPair(a, b);
    if (pair >= 0) return self->properties + pair;
    return 0;
}
}

void SurfSurfRecord::AllocateCells(int count)
{
    if (properties) delete[] properties;
    properties = new SurfacePair[count];
    for (int i = 0; i < count; i++) {
        properties[i].collisionType = 0;
        properties[i].cor = 0.0f;
        properties[i].cog = 1.0f;
    }
}

int SurfSurfRecord::ReadProperty(const char* name, int pair)
{
    char text[80];
    int type;
    float cor;
    float cog;
    if (!strcasecmp(name, "collisionType")) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%d", &type) == 1) {
            properties[pair].collisionType = type;
            return 1;
        }
    } else if (!strcasecmp(name, "cor")) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &cor) == 1) {
            properties[pair].cor = cor;
            return 1;
        }
    } else if (!strcasecmp(name, "cog")) {
        if (TableSet__ReadToken(table, text, sizeof(text)) > 0 && sscanf(text, "%f", &cog) == 1) {
            properties[pair].cog = cog;
            return 1;
        }
    }
    return 0;
}

void SurfSurfRecord::WriteProperties(int pair)
{
    char text[80];
    sprintf(text, "collisionType %d", properties[pair].collisionType);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "cor %f", properties[pair].cor);
    TableFile__WriteToken(table, text, strlen(text));
    sprintf(text, "cog %f", properties[pair].cog);
    TableFile__WriteToken(table, text, strlen(text));
}

void SurfSurfRecord::FreeCells()
{
    if (properties) delete[] properties;
    properties = 0;
}

// Gives the editor side the size and copies of the names of the pair table. SurfSurf__FreeNames frees them.
extern "C" void SurfSurf__CopyNames(SurfSurfRecord* self) { CopyPairNames(self); }

extern "C" void SurfSurf__FreeNames(SurfSurfRecord* self)
{
    self->RecordTable<SurfacePair>::FreeNames();
    self->RecordTable<SurfacePair>::FreeCells();
}

void SurfSurfRecord::OnFirstChange() {}

// The original copies the values only to its own stack: `out` stays unchanged.
void SurfSurfRecord::GetCellOf(int row, int column, SurfacePair* out)
{
    int pair = PairMap(this)->GetCompactPairIndex(row, column);
    if (pair >= 0) {
        SurfacePair cell;
        cell.collisionType = properties[pair].collisionType;
        cell.cor = properties[pair].cor;
        cell.cog = properties[pair].cog;
    }
}

void SurfSurfRecord::SetCellOf(int row, int column, const SurfacePair* v)
{
    int pair = PairMap(this)->GetCompactPairIndex(row, column);
    if (pair < 0) return;
    properties[pair].collisionType = v->collisionType;
    properties[pair].cor = v->cor;
    properties[pair].cog = v->cog;
}

int SurfSurfRecord::AddName(const char* name, int isRow) { return 1; }

// Writes the whole pair table, not only this record, to "tables/<name without extension>.tbd".
int SurfSurfRecord::Save(const char* name)
{
    char path[100];
    strcpy(path, "tables/");
    strcat(path, name);
    for (int i = 0; path[i]; i++) {
        if (path[i] == '.') {
            path[i] = 0;
            break;
        }
    }
    strcat(path, ".tbd");
    TableSet__Save(table, path);
    return 1;
}
