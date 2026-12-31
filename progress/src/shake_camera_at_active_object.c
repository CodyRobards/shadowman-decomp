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

void add_camera_shake(f32, void *, s32, s32);   /* extern */
extern s32 D_8007BE5C;

/* Behaviour state at object+0x6C: the byte at +8 is the active/direction
 * flag the rotating/spinning object behaviours keep there (dir in
 * update_rotating_actor's RotationCtl, active in update_spinning_object's
 * Spin_80251958); this helper only tests that it is nonzero. */
typedef struct {
    u8 pad00[8];
    u8 active;
} ShakeGateState51914;

/* Object driven by the rotating/spinning behaviours: world position at
 * +0x24 (the shake focus point), behaviour state pointer at +0x6C. */
typedef struct {
    u8 pad00[0x24];
    f32 position[3];
    u8 pad30[0x3C];
    ShakeGateState51914 *state;
} ShakeGateObject51914;

/* Entry handed through the actor/behaviour table: object at +8. */
typedef struct {
    u8 pad00[8];
    ShakeGateObject51914 *object;
} ShakeGateEntry51914;

/**
 * Shake the camera at an active object (behaviour-table helper sitting
 * between update_rotating_actor and update_spinning_object).
 *
 * When the object's behaviour-state byte at +8 is nonzero, shake the
 * camera at the object's world position (+0x24) with the ROM strength
 * constant at 0x203294, kind 2, and focus index D_8007BE5C (the camera
 * mode word) + 0x16, i.e. contact slot D_8007BE5C in add_camera_shake's
 * focus mapping. Does nothing while the byte is clear.
 */
void shake_camera_at_active_object(ShakeGateEntry51914 *entry) {
    ShakeGateObject51914 *object = entry->object;

    if (object->state->active != 0) {
        add_camera_shake(*(f32 *)0x203294, object->position, 2, D_8007BE5C + 0x16);
    }
}
