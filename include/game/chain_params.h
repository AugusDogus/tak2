#ifndef GAME_CHAIN_PARAMS_H
#define GAME_CHAIN_PARAMS_H
// The tuning table of a bone chain. The class name is descriptive.
#include "game/chain.h"
#include "game/check.h"
#include "game/variables.h"

// Values of a dangling chain. While ChainVars::chain is set, Register binds the fields of that chain instead of these.
class DynamicBoneChainParams : public TuningTable {
public:
    ChainVars values;         // 0x24

    ChainVars* Settings() { return &values; }

    virtual ~DynamicBoneChainParams();                              // slot 0, 0x8025A31C
    virtual void HandleEvent(int id, void* data, CActor* sender);   // slot 1, 0x8025A948
    virtual void Register();                                        // slot 2, 0x8025A364
    virtual int GetDataSize();                                      // slot 3, 0x8025A94C
};
SIZE_CHECK(DynamicBoneChainParams, 0x7C);

#endif
