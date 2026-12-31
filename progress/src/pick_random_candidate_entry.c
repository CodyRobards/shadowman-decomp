typedef struct { s32 pad0; f32 minR; f32 maxR; u8 mC; u8 lo; u8 hi; u8 padF; u16 a10; u16 a12; } E_D6F8;
typedef struct { u8 pad0[0x5A]; s16 m5A; u8 pad5C[0x24]; f32 m80; u8 pad84[0x1A]; s16 m9E; } G_D6F8;
s32 random_next(void);
u8 is_angle_within_tolerance(f32, f32, f32);
extern G_D6F8 *gActor;
extern u8 *gBody;

#define OK_D6F8(e) ((e)->minR * (e)->minR <= gActor->m80 && gActor->m80 <= (e)->maxR * (e)->maxR \
    && (e)->lo <= t && t <= (e)->hi \
    && is_angle_within_tolerance(*(f32 *)(gBody + 0x1C), (e)->a10, (e)->a12))

/**
 * Picks a random qualifying entry from a candidate list (used by pick_weighted_candidate_entry):
 * starting at a random index and wrapping around, it returns the first entry whose squared-distance
 * range contains gActor->m80, whose lo..hi byte range contains the scaled value t, and whose angle arc
 * contains the body yaw at gBody+0x1C.
 */
E_D6F8 *pick_random_candidate_entry(u8 *arg0, E_D6F8 **candidates, s32 n) {
    f32 t;
    u32 startIndex;
    u32 index;
    E_D6F8 *e;

    t = (f32)gActor->m5A * *(f32 *)0x102040 / (f32)gActor->m9E;
    startIndex = random_next() % n;
    for (index = startIndex; index < n; index++) {
        if (arg0[1] != 0 || candidates[index]->mC != 0) {
            e = candidates[index];
            if (OK_D6F8(e)) {
                return candidates[index];
            }
        }
    }
    for (index = startIndex; index != 0;) {
        index--;
        if (arg0[1] != 0 || candidates[index]->mC != 0) {
            e = candidates[index];
            if (OK_D6F8(e)) {
                return candidates[index];
            }
        }
    }
    return NULL;
}
