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

s32 play_sound();
s32 advance_triggered_object_state();
s32 noop_stub_8025B644();
extern s32 gObjectListHeads;

/**
 * Scans the object list belonging to the caller's actor (list index byte at +0x71) for type-0x14F
 * objects whose x coordinate is within the threshold of the actor's x. For each in-range object it
 * plays sound 0x1B7 at the object's position if its inner state is 1, then calls advance_triggered_object_state on it
 * to advance that inner state.
 */
void trigger_nearby_type_014f_objects(void *self) {
    f32 maxXDistance;
    void *otherMid;
    void *selfActor;
    void *object;

    noop_stub_8025B644();
    selfActor = M2C_FIELD(self, void **, 8);
    object = *(s32 *)*(s32 *)((M2C_FIELD(selfActor, s8 *, 0x71) * 4) + gObjectListHeads);
    if (object != NULL) {
        maxXDistance = *(f32 *)0x203318;
        do {
            if (M2C_FIELD(object, s16 *, 0x14) == 0x14F) {
                otherMid = M2C_FIELD(object, void **, 8);
                if (fabsf(M2C_FIELD(selfActor, f32 *, 0) - M2C_FIELD(otherMid, f32 *, 0)) < maxXDistance) {
                    if (*M2C_FIELD(otherMid, s32 **, 0x6C) == 1) {
                        play_sound(0x1B7, otherMid + 0x24, 0);
                    }
                    advance_triggered_object_state(object);
                }
            }
            object = M2C_FIELD(object, void **, 0);
        } while (object != NULL);
    }
}

