typedef struct { u32 w0, w1; } Gwords;
typedef union { Gwords words; s64 force; } Gfx;
typedef struct { s16 values[15]; } VideoConfig;
typedef struct { f32 x, y, z; } Vec3f;
typedef struct {
    s32 values[10];
} DebugStats;
typedef struct {
    char position[128];
    DebugStats stats;
    char timing[64];
} DebugFrame;
typedef struct {
    u8 pad[0x24];
    Vec3f pos;
    u8 pad2[0x41];
    s8 mode;
} DebugPlayer;

extern u32 sum_used_heap_block_sizes(void);
extern s32 count_heap_blocks(void);
extern void snapshot_heap_block_lists(void);
extern void copy_tlb_page_manager_stats(DebugStats *);
extern void convert_float_matrix_to_fixed(void *, void *);
extern void make_perspective_projection_matrix(f32 *, s16 *, f32, f32, f32, f32, f32);
extern void make_diagonal_scale_float_matrix(void *, f32, f32, f32);
extern void receive_message(void *, s32, s32);
extern s32 sprintf(char *, const char *, ...);
extern void *alloc_fixed_matrix(void);
extern void wait_for_pending_rsp_tasks(void);
extern void init_game_systems(void);
extern void begin_frame_display_lists(void);
extern void finish_frame_rsp_task(void);
extern void submit_frame_rsp_task(void);
extern void reset_frame_display_list_allocator(void);
extern void reset_display_nodes(void);
extern void build_node_display_list(void);
extern void reset_sprite_queue_state(void);
extern void render_sprite_queue(void);
extern void draw_string_at(void *, char *, s32, s32, s32, s32, s32, s32);
extern void draw_centered_text(void *, char *, s32, s32, s32, s32, s32);
extern void poll_controller_pads(void);
extern void throttle_frame_rate(s32);
extern void clear_screen_buffers(void);
extern void flush_pending_other_mode_l(s32);
extern void setup_framebuffers_and_video_mode(void);
extern void cleanup_stale_texture_table_entries(void);
extern void noop_stub_80230AA0(void);
extern void emit_pending_effect_mode_commands(void);
extern void noop_stub_80246710(void);

extern s32 D_1007A0;
extern const char D_200000[], D_20002C[], D_200038[];
extern VideoConfig gActionButtonPresets[], gActionButtonMap;
extern u8 D_80000326;
extern s32 gSystemFlags;
extern s32 gViewport, D_8002C120;
extern u16 gScreenWidth, gScreenHeight;
extern s32 gPendingRspTaskCount;
extern u8 gCurrentViewChanged, D_8002C1BD, D_8002C1BE;
extern s32 gFrameBufferIndex;
extern u8 gBackgroundTaskPending;
extern s32 gActiveModelId;
extern s32 D_80052760, gFrameTicks;
extern void (*gCurrentView)(void);
extern f32 D_80052780[16], gCurrentFadeValue, gNearClipPlane;
extern s32 gRspTaskDoneQueue;
extern Gfx *gDisplayListPosLayer0, *gDisplayListPos;
typedef struct { u8 pad0[0x40]; f32 proj[16]; u16 persp; u8 pad82[0x1806]; } FrameRenderData; extern FrameRenderData D_80053888[];
extern s32 gPendingOtherModeLMask;
extern Vec3f *gView;
extern s32 gCameraModeIndex;
extern DebugPlayer gCamera;

#define gCmd(pkt, a, b) { Gfx *cmd = (pkt); cmd->words.w0 = (a); cmd->words.w1 = (b); }

typedef struct MatrixHeader80 {
    u8 pad0[0x80];
    u16 m80;
} MatrixHeader80;

/**
 * The game's main loop, entered once from init_game_and_run_main_loop
 * and never returning. Each frame it begins a new display list, polls
 * the controllers, emits the viewport/scissor and projection commands
 * for the current framebuffer, calls the current view's draw function
 * (gCurrentView) and the node/sprite renderers, optionally prints the
 * heap/camera debug HUD (system flag 1) and TLB timing stats (flag
 * 0x10), finishes and submits the RSP task (waiting for pending tasks
 * instead when the view changed), and throttles the frame rate.
 */
void game_main_loop(void)
{
    DebugFrame debug;

    gNearClipPlane = 15.0f;
    gCurrentFadeValue = 20000.0f;
    gActionButtonMap = gActionButtonPresets[D_80000326];
    init_game_systems();
    setup_framebuffers_and_video_mode();
    snapshot_heap_block_lists();

    for (;;) {
        f32 aspect;
        MatrixHeader80 *matrix;
        void *fixedIdentity;

        begin_frame_display_lists();
        reset_frame_display_list_allocator();
        reset_sprite_queue_state();
        reset_display_nodes();
        poll_controller_pads();
        D_80052760 = 0;
        gPendingOtherModeLMask &= ~0x3F;

        gCmd(gDisplayListPosLayer0++, 0xDE000000, (uintptr_t)&D_8002C120);
        gCmd(gDisplayListPosLayer0++, 0xDC080008, (uintptr_t)&gViewport);
        gCmd(gDisplayListPosLayer0++, 0xED000000,
             (((s32)(gScreenWidth * (4.0f)) & 0xFFF) << 12) |
             ((s32)(gScreenHeight * (4.0f)) & 0xFFF));
        clear_screen_buffers();

        aspect = (f32)gScreenWidth / gScreenHeight;
        make_perspective_projection_matrix(D_80053888[gFrameBufferIndex].proj,
                      (s16 *)&D_80053888[gFrameBufferIndex].persp,
                      90.0f / aspect, aspect, gNearClipPlane, gCurrentFadeValue, 1.0f);
        convert_float_matrix_to_fixed(D_80053888[gFrameBufferIndex].proj, &D_80053888[gFrameBufferIndex]);

        gCmd(gDisplayListPosLayer0++, 0xDB0E0000, D_80053888[gFrameBufferIndex].persp);
        gCmd(gDisplayListPosLayer0++, 0xDA380007, (uintptr_t)&D_80053888[gFrameBufferIndex]);
        make_diagonal_scale_float_matrix(D_80052780, 1.0f, 1.0f, -1.0f);
        fixedIdentity = alloc_fixed_matrix();
        convert_float_matrix_to_fixed(D_80052780, fixedIdentity);

        gCmd(gDisplayListPosLayer0++, 0xDA380003, (uintptr_t)fixedIdentity);
        gCmd(gDisplayListPosLayer0++, 0xE3000A01, 0);
        gCmd(gDisplayListPosLayer0++, 0xD7000002, 0x80008000);
        gCmd(gDisplayListPosLayer0++, 0xFC121824, 0xFF33FFFF);
        gCmd(gDisplayListPosLayer0++, 0xE3001001, 0x8000);
        if (D_8002C1BE != 0) {
            gCmd(gDisplayListPosLayer0++, 0xE3001201, 0);
        }
        if (gCurrentView != NULL) {
            gCurrentView();
        }
        flush_pending_other_mode_l(0x3F);
        cleanup_stale_texture_table_entries();
        noop_stub_80230AA0();

        if (gSystemFlags & 1) {
            u32 heapUsedKb;
            s32 heapBlockCount;
            if (gCameraModeIndex == 2 || gCameraModeIndex == 5 || gCameraModeIndex == 4) {
                heapUsedKb = sum_used_heap_block_sizes() >> 10;
                heapBlockCount = count_heap_blocks();
                sprintf(debug.position, D_200000,
                             (s32)gView->x, (s32)gView->y, (s32)gView->z,
                             heapUsedKb, heapBlockCount, gActiveModelId, gFrameTicks);
            } else {
                heapUsedKb = sum_used_heap_block_sizes() >> 10;
                heapBlockCount = count_heap_blocks();
                sprintf(debug.position, D_200000,
                             (s32)gCamera.pos.x, (s32)gCamera.pos.y, (s32)gCamera.pos.z,
                             heapUsedKb, heapBlockCount, gCamera.mode, gFrameTicks);
            }
            if (gBackgroundTaskPending != 0) {
                sprintf(debug.position, D_20002C, debug.position);
            }
            draw_centered_text(&D_1007A0, debug.position, 0x14, 0xFF, 0xFF, 0xFF, 0xFF);
        }

        if (gSystemFlags & 0x400) {
            noop_stub_80246710();
        }
        if (gSystemFlags & 0x10) {
            copy_tlb_page_manager_stats(&debug.stats);
            sprintf(debug.timing, D_200038, debug.stats.values[2], debug.stats.values[1]);
            draw_string_at(&D_1007A0, debug.timing, 0x14, 0xB4, 0xFF, 0xFF, 0xFF, 0xFF);
        }
        if (D_8002C1BD != 0) {
            emit_pending_effect_mode_commands();
        }
        gCmd(gDisplayListPos++, 0xE7000000, 0);
        gCmd(gDisplayListPos++, 0xE3000C00, 0);
        gCmd(gDisplayListPos++, 0xE2001D00, 4);
        gCmd(gDisplayListPos++, 0xFC119623, 0xFF2FFFFF);
        build_node_display_list();
        render_sprite_queue();
        finish_frame_rsp_task();
        throttle_frame_rate(1);
        if (gPendingRspTaskCount > 0) {
            receive_message(&gRspTaskDoneQueue, 0, 1);
            gPendingRspTaskCount--;
        }
        if (gCurrentViewChanged != 0) {
            wait_for_pending_rsp_tasks();
        } else {
            throttle_frame_rate(2);
            submit_frame_rsp_task();
            gPendingRspTaskCount++;
        }
    }
}
