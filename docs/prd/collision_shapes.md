# PRD: Avatar Collision Shapes (OBB + Sphere)

## Summary
Avatar collision shape vtable dispatch for OBB (oriented bounding box) and sphere primitives, including bounds computation, name queries, and destructor teardown.

## Context
- **Address range:** 0x801816FC..0x80181AD4
- **Cluster:** work_queue.json priority 1
- **Size:** 0x4D8 bytes, 6 functions
- **Source unit:** src/todo/text_801816FC.cpp
- **Subsystem:** collision

## Why this matters
- Both `fn_801816FC` and `fn_80181AE4` install `gAvatarCollisionShapeVtable` (0x8037FC10) and are referenced by constructor code at 0x800035E4, 0x80004034, 0x8000B330, 0x8000D068, 0x8000DDB8, and 0x80010ABC in `auto_01_800034A0_text.s`. These are foundational collision types used across gameplay.
- `AvatarCollisionObb_GetBounds` and `AvatarCollisionSphere_GetBounds` are the AABB projection entry points for the collision system; other gameplay code will call these for spatial queries.
- The collision vtable is shared across at least two shape types; understanding the teardown pattern is needed before decompiling the constructors and higher-level collision code.

## Scope

| Function | Address | Size | Type | Notes |
|----------|---------|------|------|-------|
| fn_801816FC | 0x801816FC | 536 (0x218) | destructor | OBB teardown. Installs gAvatarCollisionShapeVtable at +0x30, traverses subobjects at +0x40 and +0x48 (linked-list node removal), calls vtable dispatch with r4=2 then r4=3, frees with fn_801BB9E0 if bit 0 of flags |
| AvatarCollisionObb_GetBounds | 0x80181914 | 452 (0x1C4) | bounds | Computes OBB AABB. Loads rotation matrix rows from +0x5C/0x6C, builds 4x4 affine from abs(row) dot extent, projects center +/- extent onto each axis into output bounds struct |
| AvatarCollisionObb_GetName | 0x80181AD8 | 12 (0xC) | getter | Returns `gAvatarCollisionObbName` (0x8034B930) |
| fn_80181AE4 | 0x80181AE4 | 536 (0x218) | destructor | Sphere teardown. Identical structure to fn_801816FC (same linked-list removal + vtable install + free pattern) |
| AvatarCollisionSphere_GetBounds | 0x80181CFC | 172 (0xAC) | bounds | Sphere AABB from center at +0x60, radius at +0x6C (multiplied by 2.0 from lbl_80406F90). Output: center +/- radius into bounds struct |
| AvatarCollisionSphere_GetName | 0x80181DA8 | 12 (0xC) | getter | Returns `gAvatarCollisionSphereName` (0x8034B934) |

## Technical analysis

### Calling conventions
- Destructors: `(this, flags)` in r3/r4. If bit 0 of flags set, `fn_801BB9E0(this)` is called after teardown (placement-aware free pattern).
- GetBounds: `(this, out_bounds_struct)` in r3/r4. Returns 1 in r3.
- GetName: `(this)` in r3. Returns `const char*` from sda21-relative globals.

### Key data structures
- **gAvatarCollisionShapeVtable** (0x8037FC10, 0x50 bytes = 20 vtable slots): Shared vtable installed at `this + 0x30`. Contains `fn_8025678C`, `fn_80232DC8`, `fn_8025679C`, `fn_802567A4` among others.
- **Linked list node** at `this + 0x40`: 4-word node `{0x00: next_ptr?, 0x04: offset, 0x08: offset, 0x0C: field}` with vtable-like dispatch at `+0x10` (lha/lwz pattern for vtable call with r4=2 or 3).
- **Second linked list** at `this + 0x48`: Standard doubly-linked list `{head, next, prev}`; teardown unlinks then calls vtable dispatch on the detached node.
- **OBB fields**: +0x5C rotation matrix 3x3 (36 bytes), +0x6C center vector (3 floats + padding), +0x20 ptr to rotation rows.
- **Sphere fields**: +0x60 center (vec3), +0x6C radius (float, half-extent).

### Control flow patterns
- Destructors follow this sequence:
  1. Install `gAvatarCollisionShapeVtable` at +0x30
  2. If subobject at +0x40 is non-null: unlink from owner's list (two paths: head vs middle removal), call vtable slot with r4=2, call vtable slot with r4=3 if fallback
  3. If subobject at +0x48 is non-null: doubly-linked list unlink, call vtable on node, zero out node fields
  4. Free self with `fn_801BB9E0` if bit 0 of flags is set
- OBB bounds: builds 3x3 absolute-value rotation matrix, multiplies by extent vector, accumulates dot products into axis-aligned half-extents, stores min/max for each axis.

### Ghidra pseudocode — AvatarCollisionObb_GetBounds (representative)
```c
int AvatarCollisionObb_GetBounds(AvatarCollisionObb *this, Bounds *out) {
    float *rot = (float *)this->rotation_matrix;  // +0x20 ptr
    float center[3] = {this->position[0], this->position[1], this->position[2]};  // +0x6C
    // Row 0: compute half-extent along X
    float rx = fabsf(rot[6]);  // row0 col2
    float ry = fabsf(rot[0]);  // row0 col0
    float rz = fabsf(rot[3]);  // row0 col1
    float half_x = rx * center[0] + ry * center[1] + rz * center[2];
    out->min_x = center_from_sda - half_x;
    out->max_x = center_from_sda + half_x;
    // Row 1 + Row 2 follow same pattern for Y and Z axes...
    return 1;
}
```

### Ghidra pseudocode — AvatarCollisionSphere_GetBounds (representative)
```c
int AvatarCollisionSphere_GetBounds(AvatarCollisionSphere *this, Bounds *out) {
    out->type = 2;  // sphere type marker
    float radius = this->radius * 2.0f;  // +0x6C, scaled by lbl_80406F90
    float cx = this->center[0], cy = this->center[1], cz = this->center[2];
    // Min corner = center - radius on each axis
    out->min[0] = cx - radius;  out->max[0] = cx + radius;
    out->min[1] = cy - radius;  out->max[1] = cy + radius;
    out->min[2] = cz - radius;  out->max[2] = cz + radius;
    return 1;
}
```

### Ghidra pseudocode — fn_801816FC (OBB destructor, representative)
```c
void fn_801816FC(AvatarCollisionObb *this, int flags) {
    this->vtable[+0x30] = gAvatarCollisionShapeVtable;
    // Linked-list removal at +0x40
    ListNode *node = this->subobject_40;
    if (node) {
        if (node->field_00) {
            // vtable dispatch with r4=2
            ((void(*)(void*, int))(node->vtable_10 + offset))(node + vtable_offset, 2);
            // unlink from owner list...
        } else {
            // vtable dispatch with r4=3
            ((void(*)(void*, int))(node->vtable_10 + offset))(node + vtable_offset, 3);
        }
    }
    // Doubly-linked list removal at +0x48
    ListNode2 *list = this->subobject_48;
    if (list) {
        // unlink prev/next, call vtable, zero node...
    }
    if (flags & 1) fn_801BB9E0(this);
}
```

## Dependencies
- **Prerequisites:**
  - `fn_801BB9E0` (placement-aware free, already exists in other text segments)
  - `gAvatarCollisionShapeVtable` (0x8037FC10, rodata)
  - `gAvatarCollisionObbName` (0x8034B930, rodata)
  - `gAvatarCollisionSphereName` (0x8034B934, rodata)
  - `lbl_80406F90` (sphere radius scale factor = 2.0, sda21 data)
  - `lbl_803737A0` (0.0 constant used in OBB bounds, rodata)
- **Dependents:**
  - Constructor code at 0x800035E4, 0x80004034, 0x8000B330, 0x8000D068, 0x8000DDB8, 0x80010ABC (all in `auto_01_800034A0_text.s`) reference `gAvatarCollisionShapeVtable` and call these destructors
  - Higher-level collision query/pathfinding code will call GetBounds

## Acceptance criteria
- [ ] All 6 functions decompiled and matching
- [ ] Struct layouts for AvatarCollisionObb and AvatarCollisionSphere documented with known offsets
- [ ] Compiles with ninja
- [ ] Matching verified with objdiff where possible (especially the OBB bounds function which has significant floating-point math)
- [ ] No regressions in existing decomp

## Risks
- **Unknown struct layouts:** OBB object has fields at +0x20 (rotation ptr), +0x30 (vtable slot), +0x40 (linked list node), +0x48 (doubly-linked list), +0x5C (rotation matrix), +0x6C (center). Full extent of struct is unknown — the OBB GetBounds references at least 0x90 bytes of stack space suggesting significant intermediate computation.
- **Shared vtable:** The linked-list nodes at +0x40 and +0x48 use a vtable dispatch pattern (lha offset + lwz function ptr + blrl) that is identical between fn_801816FC and fn_80181AE4. The vtable slots being called (r4=2 and r4=3) are not yet identified.
- **fn_801816FC vs fn_80181AE4 near-clone:** These two destructors have identical logic. They may be separate instantiations for OBB vs Sphere, or they may be the same destructor compiled with different vtable addresses. Need constructor analysis to confirm which shape type each belongs to.
