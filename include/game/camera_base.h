#ifndef GAME_CAMERA_BASE_H
#define GAME_CAMERA_BASE_H
// The base class of the cameras: the original defines it long before the others, as the order of the vtables of the game unit shows.
#include "port/types.h"
#include "game/check.h"

struct Mtx44;

// Base of every camera, a node in the ring of a CameraStack. Descriptive name.
class Camera {
public:
    GP(Camera) next;
    GP(Camera) prev;
    S32 id;                               // CameraType
    // vtable pointer at 0xC

    Camera() { next = 0; prev = 0; id = 0; }
    virtual ~Camera() {}                 // slot 0, 0x80005654
    virtual void ComputeMatrix(Mtx44* out) {}  // slot 1, 0x80005688: writes the view matrix (original name)
    virtual void OnActivate() {}         // slot 2, 0x80005610: called when the camera becomes the current one
    virtual void LoadSettings() {}         // slot 3, 0x80005614: called when the camera is added, loads its settings
    virtual int GetType() { return id; }// slot 4, 0x80005618: the type id

    void SetId(int n) { id = n; }
    // Links n in after this node.
    void Insert(Camera* n)
    {
        Camera* nx = next;
        next = n;
        n->prev = this;
        n->next = nx;
        if (nx) {
            nx->prev = n;
        } else {
            n->next = this;
            prev = n;
        }
    }
};
SIZE_CHECK(Camera, 0x10);

#endif
