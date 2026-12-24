// Host functions 007 The World Is Not Enough's 3DS build provides beyond the
// runtime's. The recompilation is the original game only (no patches), so
// there is no desktop API behind these.
#include <cstdint>
#include "recomp.h"

extern "C" void recomp_syscall_handler(uint8_t*, recomp_context*, int32_t) {}

// libultra internals the recompiler leaves to the runtime (its ignored list)
// that some of the game's linked-in libultra still calls:
// - The retrace code at 80007F84 applies the VI context itself right after
//   osViSwapBuffer; the runtime's osViSwapBuffer already took the frame.
extern "C" void __osViSwapContext_recomp(uint8_t*, recomp_context*) {}
// - The Controller Pak / Game Boy Pak paths: no pak is reported, so these
//   answer PFS_ERR_NOPACK (1) like an empty port.
extern "C" void __osContRamRead_recomp(uint8_t*, recomp_context* ctx) { ctx->r2 = 1; }
extern "C" void __osContRamWrite_recomp(uint8_t*, recomp_context* ctx) { ctx->r2 = 1; }
extern "C" void __osPfsSelectBank_recomp(uint8_t*, recomp_context* ctx) { ctx->r2 = 1; }
extern "C" void __osPfsGetStatus_recomp(uint8_t*, recomp_context* ctx) { ctx->r2 = 1; }
