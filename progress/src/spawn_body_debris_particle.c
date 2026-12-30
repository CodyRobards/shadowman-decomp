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

s32 randomNext();                                /* extern */
M2C_UNK setMem(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
f32 randomOffset(f32);                             /* extern */
f32 randomScaled(f32);                             /* extern */
M2C_UNK spawn_debris_particle(M2C_UNK, M2C_UNK, f32 *, f32 *, s32 *, f32 *, f32, f32); /* extern */
M2C_UNK play_indexed_sound(f32 *, M2C_UNK);              /* extern */
extern void *gBody;

/**
 * Spawns a single debris particle (kind 0x1A) at the current actor body's position, lifted by a fixed
 * height offset, with random velocity and spin, zero initial rotation, and a random lifetime; then
 * plays the positional sound at table index 0x28.
 */
void spawn_body_debris_particle(void) {
    f32 position[3];
    f32 velocity[3];
    s32 rotation[3];
    f32 spinVelocity[3];
    char unusedBuffer[0x10];
    f32 spreadScale;
    f32 spinScale;

    setMem(unusedBuffer, 0, 0xC);
    position[0] = M2C_FIELD(gBody, f32 *, 0x24);
    spreadScale = *(f32 *)0x214BE4;
    position[1] = M2C_FIELD(gBody, f32 *, 0x28) + *(f32 *)0x214BE0;
    position[2] = M2C_FIELD(gBody, f32 *, 0x2C);
    velocity[0] = randomOffset(spreadScale);
    velocity[1] = randomScaled(*(f32 *)0x214BE8) + *(f32 *)0x214BEC;
    spinScale = *(f32 *)0x214BF0;
    velocity[2] = randomOffset(spreadScale);
    rotation[0] = 0;
    rotation[1] = 0;
    rotation[2] = 0;
    spinVelocity[0] = randomOffset(spinScale);
    spinVelocity[1] = randomOffset(spinScale);
    spinVelocity[2] = randomOffset(spinScale);
    spawn_debris_particle(0x1A, 0, position, velocity, rotation, spinVelocity, *(f32 *)0x214BF4, (f32) ((randomNext() % 450) + 0x352));
    play_indexed_sound(position, 0x28);
}

