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

void *acquire_and_remember_asset_entry();
extern char D_230EEC[];

/**
 * Returns the loaded anim-track data for animTrackId in archive: -1 when animTrackId is -1 (no track),
 * otherwise the word at +8 (the entry's loaded data) of the cached asset entry acquired with the
 * stream-record-table loader at D_230EEC. Callers pass the animation archive with track ids from
 * model/camera/effect records.
 */
s32 get_anim_track(s32 archive, s32 animTrackId) {
    s32 animTrackData;

    animTrackData = -1;
    if (animTrackId != -1) {
        animTrackData = M2C_FIELD(acquire_and_remember_asset_entry(archive, animTrackId, D_230EEC), s32 *, 8);
    }
    return animTrackData;
}

