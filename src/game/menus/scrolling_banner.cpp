// The joke credits that scroll in at the bottom of a running level and out again.
#define OWNS_800554B4
#include "game/functions.h"
#include "game/engine.h"
#include "game/text.h"
#include "game/world.h"

extern "C" void ScrollingBanner__Stop(ScrollingBanner* self);

ScrollingBanner::ScrollingBanner() {
    active = 0;
    text = 0;
    showTime = 0.0f;
    hideTime = 0.0f;
    y = 0.0f;
    height = 0.0f;
}

// Destructor of ScrollingBanner, which the class does not declare.
extern "C" void ScrollingBanner__dtor(ScrollingBanner* self, int flags) {
    ScrollingBanner__Stop(self);
    if (flags & 1) delete (void*)self;
}

// Starts the banner: it appears after 40 seconds and goes down again 13 seconds later.
extern "C" void ScrollingBanner__Start(ScrollingBanner* self) {
    if (!self->text) self->text = new TextItem;
    self->y = 0.01f;
    self->text->SetColorRGBA8(0xFF, 0xFF, 0xFF, 0xFF);
    self->text->SetScale(0.8f, 0.8f);
    self->text->SetPivot(0.5f, 0.0f);
    self->text->SetPos(GetScreenWidthF() * 0.5f, GetScreenHeightF() - self->y);
    self->text->SetJustify(0.0f);
    self->text->SetText(
        "            Tak 2:Staff of Dreams\n"
        "\n"
        "                        STAFF\n"
        "                    (of Dreams)\n"
        "\n"
        "Producer.................LeGrand Juju\n"
        "Director..................Jerry Shamanham\n"
        "Mr Tak's Thwark.....Mostly Wood\n"
        "Mr Lok's Hair by.....Ravenous Monkeys\n"
        "Sheep Shearing.......SlickYarns Ltd.\n"
        "Swirl Supervisor......I.M. Dizzy\n"
        "Grip........................Rick\n"
        "Get A Grip..............I'm Trying!\n"
        "Blue Giraffe............Not Pictured\n"
        "Squirrel Trainer.......Petty Bucktooth\n"
        "Woodie Polish..........Cedar Chops\n"
        "Craft Services.........Bugs N' Stuff\n"
        "Pirates say..............Dar har yar\n"
        "In Game Pirates.......None");
    self->text->Draw();
    self->height = self->text->GetLineHeight();
    self->showTime = gTime.time + 40.233f;
    self->hideTime = gTime.time + 53.33f;
    self->active = 1;
}

// Removes the banner.
extern "C" void ScrollingBanner__Stop(ScrollingBanner* self) {
    self->active = 0;
    delete self->text;
    self->text = 0;
}

// Moves the banner, up at 35 and down at 250 pixels per second, and removes it when it is off the screen.
extern "C" void ScrollingBanner__Update(ScrollingBanner* self, float dt) {
    if (!self->active) return;
    float y = self->y;
    if (y <= 0.0f) {
        ScrollingBanner__Stop(self);
        return;
    }
    if (gTime.time > self->hideTime) {
        self->y = y - dt * 250.0f;
    } else {
        if (gTime.time <= self->showTime) return;
        self->y = dt * 35.0f + y;
    }
    self->text->SetPos(GetScreenWidthF() * 0.5f, GetScreenHeightF() - self->y);
    self->text->Draw();
}
