// Headless x86-64 harness for the 007 TWINE recomp: null renderer that
// completes every display list at once, silent audio, no input. It logs
// what the game does so a boot hang can be found off the console.
#include <cstdio>
#include <cstring>
#include <cinttypes>
#include <atomic>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <mutex>
#include "librecomp/rsp.hpp"
#include "librecomp/game.hpp"
#include "librecomp/overlays.hpp"
#include "ultramodern/ultra64.h"
#include "ultramodern/ultramodern.hpp"
#include "ultramodern/renderer_context.hpp"
#include "ultramodern/events.hpp"
#include "ultramodern/input.hpp"
#include "ultramodern/error_handling.hpp"
#include "ultramodern/threads.hpp"

extern "C" void recomp_entrypoint(uint8_t* rdram, recomp_context* ctx);
extern RspUcodeFunc twine_audio_ucode;
void twine_register_overlays();
void twine_on_init(uint8_t* rdram, recomp_context* ctx);

std::atomic<int> g_dls{0}, g_aud{0}, g_vis{0}, g_under{0};
static std::atomic<size_t> g_audio_frames{0};

class NullCtx : public ultramodern::renderer::RendererContext {
public:
    NullCtx() { setup_result = ultramodern::renderer::SetupResult::Success; }
    bool valid() override { return true; }
    bool update_config(const ultramodern::renderer::GraphicsConfig&, const ultramodern::renderer::GraphicsConfig&) override { return true; }
    void enable_instant_present() override {}
    void send_dl(const OSTask*) override { g_dls++; }
    void send_dummy_workload(uint32_t) override {}
    void update_screen() override {}
    void shutdown() override {}
    uint32_t get_display_framerate() const override { return 60; }
    float get_resolution_scale() const override { return 1.0f; }
};
static uint8_t* g_rdram;
static uint32_t rd32(uint32_t a){ return *(uint32_t*)(g_rdram + (a - 0x80000000u)); }
std::unique_ptr<ultramodern::renderer::RendererContext> make_ctx(uint8_t* rd, ultramodern::renderer::WindowHandle, bool) {
    g_rdram = rd;
    return std::make_unique<NullCtx>();
}
RspUcodeFunc* get_ucode(const OSTask* task) {
    if (task->t.type == M_AUDTASK) { g_aud++; return twine_audio_ucode; }
    fprintf(stderr, "Unknown task: %" PRIu32 "\n", task->t.type);
    return nullptr;
}
static std::atomic<double> g_q{0};
static std::atomic<double> g_rate{22050};
static std::chrono::steady_clock::time_point g_t0 = std::chrono::steady_clock::now();
static double drained() {
    static double q = 0; static auto last = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();
    q -= std::chrono::duration<double>(now - last).count() * g_rate; last = now;
    if (q < 0) q = 0;
    return q;
}
static std::mutex g_qm; static double g_queued = 0; static auto g_last = std::chrono::steady_clock::now();
static void drain() { auto now = std::chrono::steady_clock::now(); g_queued -= std::chrono::duration<double>(now - g_last).count() * g_rate; g_last = now; if (g_queued < 0) { g_queued = 0; g_under++; } }
void q_samples(int16_t*, size_t n) { std::lock_guard l(g_qm); drain(); g_queued += n / 2; g_audio_frames += n / 2; }
size_t frames_rem() { std::lock_guard l(g_qm); drain(); return (size_t)g_queued; }
void set_freq(uint32_t f) { g_rate = f; fprintf(stderr, "audio freq %u\n", f); }
void poll() {}
bool get_in(int, uint16_t* b, float* x, float* y) { *b = 0; *x = 0; *y = 0; return true; }
void rumble(int, bool) {}
ultramodern::input::connected_device_info_t devinfo(int n) {
    ultramodern::input::connected_device_info_t i{};
    i.connected_device = n == 0 ? ultramodern::input::Device::Controller : ultramodern::input::Device::None;
    i.connected_pak = ultramodern::input::Pak::None;
    return i;
}
void* create_gfx() { return nullptr; }
ultramodern::renderer::WindowHandle create_window(void*) { return {}; }
void update_gfx(void*) {
    static auto last = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();
    if (now - last > std::chrono::seconds(1)) {
        last = now;
        fprintf(stderr, "STAT dl=%d aud=%d audio_frames=%zu underruns=%d\n", g_dls.load(), g_aud.load(), g_audio_frames.load(), g_under.load());
        if (g_rdram) {
            if (const char* e = getenv("DUMP")) {
                char buf[512]; strncpy(buf, e, sizeof buf - 1); buf[sizeof buf - 1] = 0;
                for (char* t = strtok(buf, ","); t; t = strtok(nullptr, ",")) {
                    uint32_t a = strtoul(t, nullptr, 16);
                    fprintf(stderr, "  %08X: %08X\n", a, rd32(a));
                }
            }
        }
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
}
void vi_cb() { g_vis++; }
void msgbox(const char* m) { fprintf(stderr, "MSGBOX: %s\n", m); }
std::string tname(const OSThread* t) { return "[Game] " + std::to_string(t->id); }

int main(int argc, char** argv) {
    recomp::register_config_path(std::filesystem::path(argc > 1 ? argv[1] : "."));
    recomp::GameEntry e{
        .rom_hash = 0x6b36908aa832e041ULL,
        .internal_name = "TWINE",
        .display_name = "007 The World Is Not Enough",
        .game_id = u8"007twine.n64.eu",
        .mod_game_id = "007twine",
        .save_type = recomp::SaveType::AllowAll,
        .thumbnail_bytes = {},
        .is_enabled = false,
        .decompression_routine = nullptr,
        .has_compressed_code = false,
        .entrypoint_address = (gpr)(int32_t)0x80000400,
        .entrypoint = recomp_entrypoint,
        .on_init_callback = twine_on_init,
    };
    recomp::register_game(e);
    twine_register_overlays();
    recomp::check_all_stored_roms();
    if (!recomp::is_rom_valid(u8"007twine.n64.eu")) { fprintf(stderr, "ROM not valid\n"); return 1; }

    recomp::Configuration cfg{};
    recomp::Version::from_string("1.0.0", cfg.project_version);
    cfg.rsp_callbacks.get_rsp_microcode = get_ucode;
    cfg.renderer_callbacks.create_render_context = make_ctx;
    cfg.audio_callbacks = {q_samples, frames_rem, set_freq};
    cfg.input_callbacks.poll_input = poll;
    cfg.input_callbacks.get_input = get_in;
    cfg.input_callbacks.set_rumble = rumble;
    cfg.input_callbacks.get_connected_device_info = devinfo;
    cfg.gfx_callbacks = {create_gfx, create_window, update_gfx};
    cfg.events_callbacks.vi_callback = vi_cb;
    cfg.error_handling_callbacks.message_box = msgbox;
    cfg.threads_callbacks.get_game_thread_name = tname;
    cfg.message_queue_control.requeue_timer = false;
    recomp::start_game(u8"007twine.n64.eu", "");
    recomp::start(cfg);
    return 0;
}
