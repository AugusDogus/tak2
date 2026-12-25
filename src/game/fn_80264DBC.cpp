extern "C" { void AmbientMixer__StopVoices(void*); int AmbientTrack__Reset(void*); }
extern "C" void fn_80264DBC(char* p) { AmbientMixer__StopVoices(p); AmbientTrack__Reset(p + 0x70); }
