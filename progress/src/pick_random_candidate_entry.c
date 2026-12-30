typedef struct { s32 pad0; f32 minR; f32 maxR; u8 mC; u8 lo; u8 hi; u8 padF; u16 a10; u16 a12; } E_D6F8;
typedef struct { u8 pad0[0x5A]; s16 m5A; u8 pad5C[0x24]; f32 m80; u8 pad84[0x1A]; s16 m9E; } G_D6F8;
s32 randomNext(void);
u8 is_angle_within_tolerance(f32, f32, f32);
extern G_D6F8 *gActor;
extern u8 *gBody;

#define OK_D6F8(e) ((e)->minR * (e)->minR <= gActor->m80 && gActor->m80 <= (e)->maxR * (e)->maxR \
    && (e)->lo <= t && t <= (e)->hi \
    && is_angle_within_tolerance(*(f32 *)(gBody + 0x1C), (e)->a10, (e)->a12))

E_D6F8 *pick_random_candidate_entry(u8 *arg0, E_D6F8 **arr, s32 n) {
    f32 t;
    u32 start;
    u32 i;
    E_D6F8 *e;

    t = (f32)gActor->m5A * *(f32 *)0x102040 / (f32)gActor->m9E;
    start = randomNext() % n;
    for (i = start; i < n; i++) {
        if (arg0[1] != 0 || arr[i]->mC != 0) {
            e = arr[i];
            if (OK_D6F8(e)) {
                return arr[i];
            }
        }
    }
    for (i = start; i != 0;) {
        i--;
        if (arg0[1] != 0 || arr[i]->mC != 0) {
            e = arr[i];
            if (OK_D6F8(e)) {
                return arr[i];
            }
        }
    }
    return NULL;
}
