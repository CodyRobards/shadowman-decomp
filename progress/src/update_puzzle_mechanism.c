typedef struct { f32 x, y, z; } PuzzleVec;
typedef struct { u8 pad0[0x18]; f32 rot; u8 pad1C[8]; PuzzleVec pos; } PuzzleModel;
typedef struct {
    u8 pad0[4];
    s32 index;
    u8 pad8[0xC];
    PuzzleModel *platform;
    PuzzleModel *arm1;
    PuzzleModel *lever;
    PuzzleModel *arm2;
    u8 pad24[0x20];
    f32 angle;
    f32 speed;
} PuzzleState;
f64 sqrt(f64);
f64 asin(f64);
f64 cos(f64);
f64 sin(f64);
u32 random_next(void);
s32 play_sound(s32, PuzzleVec *, s32);
void spawn_effect_particle_full(PuzzleVec *, PuzzleVec *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
extern const PuzzleVec D_2035C8;
extern f32 gFrameDelta;

/**
 * Animates a puzzle's lift mechanism from the puzzle's current angle. It swings the lever by up to
 * +/-30 degrees, turns that into radians and works out both arms from the resulting triangle — arm1
 * on a 1085-unit link, arm2 on a 974-unit link whose tilt is mirrored for puzzle index 2 and up —
 * then hangs the platform 663 units below arm2. While the angle is in the back half of the cycle it
 * throws effects past the platform (otherwise, on a random frame, high beside arm1), and it plays a
 * rumble as the angle passes pi, the wrap at 0, and 3pi/2.
 */
void update_puzzle_mechanism(PuzzleState *state) {
    PuzzleModel *lever;
    f32 ang;
    f32 c;
    f32 s;
    f32 d;
    f32 armRot;
    PuzzleVec pos;
    PuzzleVec vel;
    PuzzleVec pos2;

    lever = state->lever;
    lever->rot = sin(state->angle) * 30.0;
    ang = lever->rot * 0.017453294f;
    c = cos(ang) * 728.0;
    s = sin(ang) * -728.0;
    d = 728.0f;
    d -= c;
    armRot = asin(d * 0.000921659f) * -57.29577791868204;
    state->arm1->rot = armRot;
    state->arm1->pos.y = state->lever->pos.y + s - (f32) sqrt(1177225.0f - (d *= d));
    c = cos(ang) * 1016.0;
    s = sin(ang) * 1016.0;
    state->arm2->rot = state->index >= 2 ? asin((843.0f - c) * 0.0010266941f) * -57.29577791868204
                                         : asin((843.0f - c) * 0.0010266941f) * 57.29577791868204;
    c = 1016.0f - c;
    d = -(f32) sqrt(948676.0f - c * c);
    state->arm2->pos.y = state->lever->pos.y + s + d;
    state->platform->pos.y = state->arm2->pos.y - 663.0f;
    {
        s32 rnd;
        s32 rnd2;
        vel = D_2035C8;
        rnd = random_next();
        if (state->angle > 1.5707964f && state->angle < 4.712389f) {
            if (rnd & 1) {
                pos.x = state->platform->pos.x + 128.0f;
                vel.x = 5.0f;
            } else {
                pos.x = state->platform->pos.x - 128.0f;
                vel.x = -5.0f;
            }
            pos.y = 640.0f;
            pos.z = state->platform->pos.z + (rnd & 0x1FF) - 256.0f;
            spawn_effect_particle_full(&pos, &vel, 0.98f, 16.0f, 60.0f, 0x1C, (s32) random_next() % 3, 0xFF, 0xFF, 0xFF, 2);
        } else if (rnd & 0x400) {
            vel.z = state->index >= 2 ? 8.0f : -8.0f;
            pos.x = (rnd & 0x7F) + state->arm1->pos.x - 64.0f;
            pos.y = 1792.0f;
            rnd2 = random_next() & 0x7F;
            pos.z = state->index >= 2 ? rnd2 - 0x81A : rnd2 + 0x4E7;
            spawn_effect_particle_full(&pos, &vel, 0.98f, 16.0f, 60.0f, 0x1C, (s32) random_next() % 3, 0xFF, 0xFF, 0xFF, 2);
        }
        if (state->angle > 3.1415927f && state->angle - state->speed * gFrameDelta < 3.1415927f) {
            pos.x = state->platform->pos.x;
            pos.y = 640.0f;
            pos.z = state->platform->pos.z;
            play_sound(0x190, &pos, 0);
        }
    }
    if (state->angle - state->speed * gFrameDelta < 0.0f) {
        pos2.x = state->arm1->pos.x;
        pos2.y = 1792.0f;
        pos2.z = state->index >= 2 ? -2010.0f : 1319.0f;
        play_sound(0x190, &pos2, 0);
    }
    if (state->angle > 4.712389f && state->angle - state->speed * gFrameDelta < 4.712389f) {
        play_sound(0x1A3, &state->arm2->pos, 0);
    }
}
