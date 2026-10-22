#ifndef GAME_ALLOC_H
#define GAME_ALLOC_H
// g++ 2.95 lowers new / new[] / delete / delete[] to __builtin_new, __builtin_vec_new,
// __builtin_delete and __builtin_vec_delete. In this game those are fn_801BB8D8, fn_801BB95C,
// fn_801BB9E0 and fn_801BBA44; config/G2FE78/ldscript.lcf defines the aliases (verified by the
// DOL hash). Plain new/delete expressions can therefore be used directly.
#endif
