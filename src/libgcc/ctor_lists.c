/* The lists of the functions that construct and destroy the global objects, one of each kind for a source file that has any.
 * GCC puts them into the sections .ctors and .dtors; SN's linker made these two tables of them, in the order of the files.
 * The names are those of symbols.txt: tools/sn_sda.py gives them to the compiler's _GLOBAL_.I and _GLOBAL_.D functions. */
typedef void (*func_ptr)(void);

extern void LevelScripts__GlobalCtor_80006C98(void);
extern void BridgeAndCageScripts__GlobalCtor(void);
extern void ScriptNatives__GlobalCtor(void);
extern void ActorSearch__GlobalCtor(void);
extern void VoiceOverDB__StaticInit(void);
extern void GlobalCtor__GameMgrAndLayers(void);
extern void gEngineStatic__GlobalCtor(void);
extern void RigidBody__StaticInit(void);
extern void Runtime__InitGlobals(void);
extern void Sound__ConstructStatics(void);
extern void EngineGlobals__ConstructStatics(void);
extern void AttrReader__GlobalCtor(void);
extern void Quat__ConstructStatics(void);
extern void Cameras__GlobalCtor(void);
extern void Collide__StaticInit(void);
extern void MoviePlayer__ConstructGlobals(void);
extern void Actors__GlobalCtor(void);
extern void Sound__StaticInit(void);
extern void BezierPath__ConstructStatics(void);
extern void Renderer__ConstructGlobals(void);
extern void RendererShapes__GlobalCtor(void);
extern void DebugSession__ConstructStatics(void);
extern void GlobalCtor__DefaultFont(void);
extern void WorldEffects__ConstructStatics(void);
extern void Distort__ConstructStatics(void);
extern void VoiceOverDB__StaticDestroy(void);
extern void GlobalDtor__GameMgrAndLayers(void);
extern void gEngineStatic__GlobalDtor(void);
extern void RigidBody__StaticDestroy(void);
extern void Runtime__DestroyGlobals(void);
extern void Sound__DestroyStatics(void);
extern void EngineGlobals__DestroyStatics(void);
extern void AttrReader__GlobalDtor(void);
extern void Renderer__DestroyGlobals(void);
extern void DebugSession__DestroyStatics(void);
extern void GlobalDtor__DefaultFont(void);
extern void WorldEffects__DestroyStatics(void);
extern void Distort__DestroyStatics(void);

__attribute__((section(".ctordtor"))) const func_ptr __CTOR_LIST__[32] = {
    (func_ptr)-1,
    LevelScripts__GlobalCtor_80006C98,
    BridgeAndCageScripts__GlobalCtor,
    ScriptNatives__GlobalCtor,
    ActorSearch__GlobalCtor,
    VoiceOverDB__StaticInit,
    GlobalCtor__GameMgrAndLayers,
    gEngineStatic__GlobalCtor,
    RigidBody__StaticInit,
    Runtime__InitGlobals,
    Sound__ConstructStatics,
    EngineGlobals__ConstructStatics,
    AttrReader__GlobalCtor,
    Quat__ConstructStatics,
    Cameras__GlobalCtor,
    Collide__StaticInit,
    MoviePlayer__ConstructGlobals,
    Actors__GlobalCtor,
    Sound__StaticInit,
    BezierPath__ConstructStatics,
    Renderer__ConstructGlobals,
    RendererShapes__GlobalCtor,
    DebugSession__ConstructStatics,
    GlobalCtor__DefaultFont,
    WorldEffects__ConstructStatics,
    Distort__ConstructStatics,
    0
};

__attribute__((section(".ctordtor"))) const func_ptr __DTOR_LIST__[16] = {
    (func_ptr)-1,
    VoiceOverDB__StaticDestroy,
    GlobalDtor__GameMgrAndLayers,
    gEngineStatic__GlobalDtor,
    RigidBody__StaticDestroy,
    Runtime__DestroyGlobals,
    Sound__DestroyStatics,
    EngineGlobals__DestroyStatics,
    AttrReader__GlobalDtor,
    Renderer__DestroyGlobals,
    DebugSession__DestroyStatics,
    GlobalDtor__DefaultFont,
    WorldEffects__DestroyStatics,
    Distort__DestroyStatics,
    0
};
