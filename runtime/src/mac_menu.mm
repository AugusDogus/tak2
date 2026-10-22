// mac_menu.mm - a small "Tak 2" menu in the macOS menu bar for the one-click app (Tak 2.app; tools/port/make_app.sh). Installed only when the
// launcher sets TAK2_APP_MENU=<saves folder>, so test and gate runs are unchanged. Items: fullscreen (Ctrl+Cmd+F), the original/enhanced picture
// toggle (Cmd+G, the same as F9), save/load state of the current slot (the keys F5/F8, Cmd+S/Cmd+L, Cmd+1..8 keep working in the game window),
// and opening the saves folder in Finder.
#import <Cocoa/Cocoa.h>
#import <QuartzCore/CAMetalLayer.h>
#import <Metal/Metal.h>
#import <objc/runtime.h>
#include <atomic>
#include <string>
#include "shell.h"

@interface Tak2MenuTarget : NSObject
@property(nonatomic, copy) NSString* savesDir;
@end

@implementation Tak2MenuTarget
- (void)fullscreen:(id)sender { shell::toggle_fullscreen(); }
- (void)picture:(id)sender { shell::toggle_picture(); }
- (void)lighting:(id)sender { shell::toggle_lighting(); }
- (void)saveState:(id)sender { shell::request_state(1); }
- (void)loadState:(id)sender { shell::request_state(2); }
- (void)openSaves:(id)sender {
    [[NSFileManager defaultManager] createDirectoryAtPath:self.savesDir withIntermediateDirectories:YES attributes:nil error:nil];
    [[NSWorkspace sharedWorkspace] openURL:[NSURL fileURLWithPath:self.savesDir isDirectory:YES]];
}
@end

static Tak2MenuTarget* g_target = nil;

static NSMenuItem* item(NSMenu* m, NSString* title, SEL action, NSString* key, NSEventModifierFlags mods) {
    NSMenuItem* it = [m addItemWithTitle:title action:action keyEquivalent:key];
    it.target = g_target; it.keyEquivalentModifierMask = mods;
    return it;
}

void mac_install_menu(const char* saves_dir) {
    @autoreleasepool {
        if (!NSApp || g_target) return;
        g_target = [Tak2MenuTarget new];
        g_target.savesDir = [NSString stringWithUTF8String:saves_dir];
        NSMenu* bar = [NSApp mainMenu];
        if (!bar) { bar = [NSMenu new]; [NSApp setMainMenu:bar]; }
        NSMenuItem* top = [bar addItemWithTitle:@"Game" action:nil keyEquivalent:@""];
        NSMenu* m = [[NSMenu alloc] initWithTitle:@"Game"];
        item(m, @"Toggle Fullscreen", @selector(fullscreen:), @"f", NSEventModifierFlagCommand | NSEventModifierFlagControl);
        item(m, @"Picture: Original / Enhanced (F9)", @selector(picture:), @"g", NSEventModifierFlagCommand);
        item(m, @"Lighting: Original / Per-pixel", @selector(lighting:), @"", 0);
        [m addItem:[NSMenuItem separatorItem]];
        item(m, @"Save State (F5, Cmd+S)", @selector(saveState:), @"", 0);
        item(m, @"Load State (F8, Cmd+L)", @selector(loadState:), @"", 0);
        [m addItem:[NSMenuItem separatorItem]];
        item(m, @"Open Saves Folder", @selector(openSaves:), @"", 0);
        top.submenu = m;
    }
}

// ---- frames that really reached the screen (2026-10-12): the player saw ~7.5 new pictures/s on a 120 Hz ProMotion display while the game handed
// 30/s to the renderer and nothing was dropped before Present. Every drawable Dawn takes from the CAMetalLayer gets a presented handler: Metal calls
// it when the drawable is on the glass (presentedTime > 0) or with presentedTime 0 when it was never shown. Counted here, printed in [present].
static std::atomic<int> g_shown{0}, g_never{0};
static id (*g_origNextDrawable)(id, SEL) = nullptr;
static id swz_nextDrawable(id self, SEL sel) {
    id d = g_origNextDrawable(self, sel);
    if (d) [(id<MTLDrawable>)d addPresentedHandler:^(id<MTLDrawable> dr) { if (dr.presentedTime > 0) g_shown++; else g_never++; }];
    return d;
}
void mac_count_drawables() {
    static bool done = false; if (done) return; done = true;
    Method m = class_getInstanceMethod([CAMetalLayer class], @selector(nextDrawable));
    if (m) g_origNextDrawable = (id (*)(id, SEL))method_setImplementation(m, (IMP)swz_nextDrawable);
}
int mac_drawables_shown() { return g_shown.load(); }
int mac_drawables_never_shown() { return g_never.load(); }
