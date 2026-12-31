extern void play_sound(s32, void *, s32);
extern f32 math_sin(f32);
/* Shared sway config: element [1] is the sway amplitude used when the
 * object's phase offset is 0. */
extern f32 D_8002DC50[];
extern s32 gSwayClock;

/* Behaviour state at object+0x6C: the vector captured on the first step
 * and the current sway direction (-1/+1). */
typedef struct {
    s32 initialized;
    f32 baseX, baseY, baseZ;
    s32 direction;
} SwayState;

/* Object driven by update_object_sway: the vector at +0x18 whose y
 * component sways, its position bytes at +0x24 (handed to play_sound),
 * behaviour state at +0x6C and the phase offset at +0x7A. */
typedef struct {
    u8 pad0[0x18];
    f32 x, y, z;
    u8 position[0x48];
    SwayState *state;
    u8 pad70[0xA];
    s16 phaseOffset;
} SwayObject;

/* Sway update (called through the behaviour table): captures the object's
 * vector at +0x18 once, then sets its y component to the captured base y
 * plus a sine over a 450-tick period of gSwayClock. With no phase offset
 * the amplitude is D_8002DC50[1]; otherwise the clock is shifted by the
 * phase offset and the offset itself is the amplitude. Whenever the sway
 * direction reverses, sound 0x18E plays at the object's position. */
void update_object_sway(u8 *entry) {
    SwayObject *obj = *(SwayObject **)(entry + 8);
    SwayState *state = obj->state;
    s32 period = 450;
    f32 drivenY;

    if (state->initialized == 0) {
        state->baseX = obj->x;
        state->baseY = obj->y;
        state->baseZ = obj->z;
        state->initialized = 1;
    }
    if (obj->phaseOffset == 0) {
        drivenY = state->baseY + math_sin((f32)((s32)gSwayClock % period) / (f32)period * *(f32 *)0x202E10) * D_8002DC50[1];
    } else {
        drivenY = state->baseY + math_sin((f32)((gSwayClock + obj->phaseOffset) % period) / (f32)period * *(f32 *)0x202E14) * (f32)obj->phaseOffset;
    }
    if (obj->y < drivenY) {
        if (state->direction == -1) play_sound(0x18E, obj->position, 0);
        state->direction = 1;
    } else {
        if (state->direction == 1) play_sound(0x18E, obj->position, 0);
        state->direction = -1;
    }
    obj->y = drivenY;
}
