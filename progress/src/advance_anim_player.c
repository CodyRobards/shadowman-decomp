/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK sample_anim_track(void *, f32, void *);         /* extern */
extern f32 gFrameDelta;

/**
 * Advances an animation player by one frame: its time (player+0xC) increases by rate (player+0x10) *
 * gFrameDelta, wraps by subtracting (track word at +8 minus 0x14) when it passes that length, then
 * samples the player's track (player+0x14) into the player at the truncated integer time.
 */
void advance_anim_player(void *player) {
    f32 newTime;
    f32 wrapLength;
    void *track;

    newTime = M2C_FIELD(player, f32 *, 0xC) + (M2C_FIELD(player, f32 *, 0x10) * gFrameDelta);
    track = M2C_FIELD(player, void **, 0x14);
    M2C_FIELD(player, f32 *, 0xC) = newTime;
    wrapLength = (f32) (M2C_FIELD(track, u16 *, 8) - 0x14);
    if (wrapLength < newTime) {
        M2C_FIELD(player, f32 *, 0xC) = (f32) (newTime - wrapLength);
    }
    sample_anim_track(track, (f32) (s32) M2C_FIELD(player, f32 *, 0xC), player);
}

