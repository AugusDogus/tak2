// RE target scaffold for the top-priority unnamed text cluster.
//
// Address range: 0x801816FC..0x80182EF8
//
// Early observations from build/G2FE78/asm/todo/text_801816FC.s:
// - fn_801816FC and fn_80181AE4 look like closely related destructors or teardown
//   helpers. Both install gAvatarCollisionShapeVtable and optionally free `this`.
// - AvatarCollisionObb_GetBounds and AvatarCollisionSphere_GetBounds compute AABB-like
//   extents for OBB and sphere data respectively.
// - The tiny helpers at 0x80181DB4..0x80181DE0 are not collision-specific; callers in
//   save/menu code use them as a generic three-slot selector state block.
// - Constructor and string tracing now tie 0x80181E00..0x80181F2C to the unlockables
//   menu path: one entry/item object, a menu-state object, and the larger screen object.
// - The later branch at 0x80182028 resolves into the audio settings screen path, so this
//   unit is a mix of collision, frontend selector helpers, unlockables UI, and options UI.
// - 0x80182134/0x80182154 are now bounded as the small memory-card problem dialog family:
//   wrong-device, no-card, corrupted-card, damaged-card, and missing-save prompts all
//   route through the same state-driven initializer at 0x80046824.
// - 0x801820DC/0x801821A8 are the sibling file-op screen family used for delete/format
//   and broader memory-card management flows rather than the single warning dialog.
// - Constructor-side tracing now pins the corresponding vtables as
//   gMemoryCardProblemDialogVtable (0x80370C60), gMemoryCardFileOpScreenVtable
//   (0x80371128), and shared gMemoryCardScreenBaseVtable (0x803715E8).
// - The unresolved 0x8003CA9C/0x80043BDC/0x80043D10 owner chain is now at least bounded
//   semantically: branch 0x80053444 builds a chooser over startup-logo ids
//   ("thq", "nick", "avlogo", "BinkLogo") before instantiating the 0x3914-sized screen.
// - The later 0x801821C8 helper is a behavior toggle, not a destructor: it flips the
//   subobject at `this + 0x4E2C` and mirrors the enabled state into `this + 0x6B10`.
// - The separate 0x8036EB30 family is still intentionally named conservatively as
//   gFrontendState34Vtable: constructor 0x800586EC only proves that it is allocated
//   when global frontend state 0x34 is active, with child widgets at +0x14F0/+0x168C.
//   Its first local behavior/helper is now FrontendState34_SetWidgetEnabled and its
//   local destructor is FrontendState34_Destroy.
// - 0x80182290 tears down a tiny shared object family with vtable 0x8037F4F8 that also
//   appears in the generic engine code around 0x802165EC; its semantic type is still open.
// - The following tiny wrapper dtors remain intentionally address-tagged rather than
//   overfit: UiObject8037F4F8_Destroy, UiObject8036EAB8_Destroy,
//   UiObject8036EA80_Destroy, UiObject8036EA28Leaf_Destroy,
//   UiObject8036EA28_Destroy, UiObject8036E9B0_Destroy, UiObject8036E940_Destroy,
//   UiObject8036E908_Destroy, UiObject8036E8D0_Destroy, UiObject8036E898_Destroy,
//   and UiObject8036E860_Destroy.
