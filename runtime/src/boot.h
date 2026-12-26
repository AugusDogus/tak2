// boot.h - everything main_trace does to get from files on disk to a CPU ready to run the DOL, as one object for the windowed shell.
// (main_trace keeps its own copy so the trace checks stay exactly as verified; the two must be kept in step.)
#pragma once
#include "disc.h"
#include "dol.h"
#include "gx_fifo.h"
#include "os_hle.h"
#include <map>
#include <string>

struct Game {
    GuestMem mem; Cpu cpu{mem}; Dol dol; Disc disc; OsHle os{cpu, mem};
    bool have_disc = false;
    // native_gx: run the SDK's own GX/GD code in the interpreter (set before init) and decode its FIFO output into `gx`
    bool native_gx = false, native_ax = false; GxFifo gx;
    // env = build/port/env (funcs.tsv, stubs.tsv, syms.tsv from tools/port/export_env.py)
    void init(const std::string& dolp, const std::string& envd, const std::string& isop);
    // the console's reset, after a run that ended with os.reset_request: memory, processor and OS as init left them, so the next run starts the game again
    void reset();
    // run on the calling thread until `steps` instructions or the stop flag; returns a status string ("steps", "stopped", "HALT: ...")
    std::string run(u64 steps);
private:
    std::string dolp_;
    void power_on();   // what the console's boot leaves in memory and registers for the DOL's entry point
};
