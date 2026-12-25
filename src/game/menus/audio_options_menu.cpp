// The "Audio Setting" screen: construction and destruction.
#define OWNS_800476C8
#include "game/functions.h"
#include "game/menu.h"

AudioOptionsMenu::AudioOptionsMenu() {
    frame.AddChild(&list);
    frame.AddChild(&title);
    frame.AddChild(&stereo);
    frame.AddChild(&mono);
    int i;
    for (i = 0; i < 2; i++) {
        frame.AddChild(&rumbleBoxes[i]);
        frame.AddChild(&rumbleLabels[i]);
    }
    for (i = 0; i < kBars; i++) {
        frame.AddChild(&soundOff[i]);
        frame.AddChild(&soundOn[i]);
        frame.AddChild(&musicOn[i]);
        frame.AddChild(&musicOff[i]);
    }
}

AudioOptionsMenu::~AudioOptionsMenu() { ReleaseTextures(); }
