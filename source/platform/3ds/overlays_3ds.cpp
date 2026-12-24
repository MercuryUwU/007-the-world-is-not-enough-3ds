// 007 The World Is Not Enough's code overlays, for the 3DS.
//
// The game keeps a table of 16 overlays (ROM 0xC4318: bss start, bss end, ROM
// start, ROM end) that all run at 0x80118FB0, right after the main segment's
// .bss. 8004504C copies one in with the game's ROM read (8000B9A0: ram, rom,
// size, in 4 KB PI DMAs) and clears its .bss. The read is wrapped here: when
// it copied a whole overlay, the one it replaced goes and the new one's
// functions are registered for the main code's calls into 0x8011xxxx.
#include <cstdint>
#include <cstdio>
#include <iterator>

#include "recomp.h"
#include "funcs.h"
#include "librecomp/overlays.hpp"
#include "recomp_overlays.inl"

extern "C" void load_overlays(uint32_t rom, int32_t ram_addr, uint32_t size);
extern "C" void unload_overlays(int32_t ram_addr, uint32_t size);

namespace {
constexpr uint32_t kOverlayRam = 0x80118FB0;
constexpr size_t kFirstOverlaySection = 2;   // 0 main, 1 the cache routine kept in .data
int loaded_overlay = -1;
}

void twine_register_overlays() {
    recomp::overlays::register_overlays({section_table, num_sections, num_sections},
                                        {overlay_sections_by_index, std::size(overlay_sections_by_index)});
}

// At the entrypoint the runtime copied 1 MiB from ROM 0x1000, which also
// covers the overlays' ROM: only the main segment (and its .data routine)
// belong at those addresses.
namespace ultramodern { void set_vi_rate(uint32_t hz); void set_ai_paced(bool on); }

void twine_on_init(uint8_t* rdram, recomp_context*) {
    // The European ROM checks osTvType and stops at "not designed for use
    // in this market" unless it reports PAL (0); PAL also means 50 retraces
    // a second, the rate its game logic counts in.
    MEM_W((int32_t)0x80000300, 0) = 0;
    ultramodern::set_vi_rate(50);
    // Its audio thread queues one 192-frame buffer per AI interrupt.
    ultramodern::set_ai_paced(true);
    unload_overlays((int32_t)0x80000400, 0x100000);
    load_overlays(0x1000, (int32_t)0x80000400, 0xAC2B0);
    load_overlays(0xD05D0, (int32_t)0x800CF9D0, 0x1C);
    loaded_overlay = -1;
}

extern "C" void func_8000B9A0(uint8_t* rdram, recomp_context* ctx) {
    const uint32_t ram = (uint32_t)ctx->r4, rom = (uint32_t)ctx->r5, size = (uint32_t)ctx->r6;
    twine_original_rom_read(rdram, ctx);
    if (ram != kOverlayRam) return;
    for (size_t index = kFirstOverlaySection; index < num_sections; ++index) {
        const auto& section = section_table[index];
        if (section.rom_addr != rom || size < section.size) continue;
        if (loaded_overlay >= 0) {
            unload_overlays((int32_t)kOverlayRam, section_table[loaded_overlay].size);
        }
        load_overlays(rom, (int32_t)kOverlayRam, section.size);
        loaded_overlay = (int)index;
        std::fprintf(stderr, "TWINE_OVERLAY rom=%08X size=%08X\n", (unsigned)rom, (unsigned)size);
        return;
    }
}
