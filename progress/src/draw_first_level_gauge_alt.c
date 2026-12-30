typedef struct { char pad[4]; char *q; } Q;
typedef struct { f32 x, y; char pad[8]; Q *q; char pad2[0x54]; s32 n; } S;
extern S gLevelGaugeState;
extern s32 gFrameBufferIndex;
extern char gLevelGaugeFrameBuffers[];
void func_802691D0(void);
void func_802692DC(void);
void draw_first_level_gauge1_segments_alt(void);
void queue_scaled_centered_sprite(f32, f32, s32, s32, char *, char *, s32);

s32 draw_first_level_gauge_alt(void) {
    func_802691D0();
    func_802692DC();
    draw_first_level_gauge1_segments_alt();
    queue_scaled_centered_sprite(gLevelGaugeState.x, gLevelGaugeState.y, 0x40, 0x40, gLevelGaugeState.q->q + 0x200, gLevelGaugeFrameBuffers + (gFrameBufferIndex << 9),
        (u8)({ u32 a; if (!(*(f32 *)0x20E1F4 <= gLevelGaugeState.n * *(f32 *)0x20E1F0)) a = (s32)(gLevelGaugeState.n * *(f32 *)0x20E1F0); else a = (s32)(gLevelGaugeState.n * *(f32 *)0x20E1F0 - *(f32 *)0x20E1F4) | 0x80000000; a; }));
    return 1;
}

