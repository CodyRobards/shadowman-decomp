typedef struct { f32 x, y, z; } Vec;
typedef struct { f32 m[3][3]; Vec t; } Mtx43;
typedef struct { u8 r, g, b, a; } Color;
typedef struct {
    s32 phase[256];
    s32 speed[256];
    Vec velocity[256];
    Vec rotation[256];
    Vec origin;
    s32 field200C;
    s32 age;
    s32 count;
} EffectState;
typedef struct { u8 pad00[0x24]; Vec pos; } Instance;
extern void *gLoadedObject;
extern Color effectColor;
extern Instance gCamera;
void *acquire_object(s32);
void normalize_vec(Vec *);
void angles_to_matrix(Vec *, Mtx43 *);
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, void *);

/**
 * Advances the particle effect one frame: while the effect is still growing (state->age below maxAge)
 * it draws sprites along four lines running from positions[] toward state->origin, and once grown it
 * keeps drawing them at a size that shrinks as state->count counts down. It then draws the rotating
 * burst of particles that orbit the camera. Returns without drawing anything if the sprite object
 * (0x17) is not loaded.
 */
void update_effect_particles(EffectState *state, Vec *positions, s32 maxAge, s32 count)
{
    Vec offset;
    Vec delta;
    Vec point;
    Vec velocity;
    Mtx43 matrix;
    s32 i, k;

    gLoadedObject = acquire_object(0x17);
    if (gLoadedObject == 0) return;
    if (state->age < maxAge) {
        for (k = 0; k < 4; k++) {
            delta.x = (state->origin.x - positions[k].x) * 0.001953125f;
            delta.y = (state->origin.y - positions[k].y) * 0.001953125f;
            delta.z = (state->origin.z - positions[k].z) * 0.001953125f;
            offset = delta;
            normalize_vec(&offset);
            offset.x *= state->age;
            offset.y *= state->age;
            offset.z *= state->age;
            for (i = count - 1; i >= 0; i--) {
                point = positions[k];
                point.x += delta.x * state->phase[i] - offset.x;
                point.y += delta.y * state->phase[i] - offset.y;
                point.z += delta.z * state->phase[i] - offset.z;
                state->phase[i] = (state->phase[i] + state->speed[i]) & 0x1FF;
                if (gLoadedObject != 0)
                    spawn_sprite(point.x, point.y, point.z, 32.0f, 32.0f, 1.0f, effectColor.r, effectColor.g, effectColor.b, effectColor.a, gLoadedObject);
            }
        }
    } else if (state->count > 192) {
        s32 size = (state->count - 192) / 2;
        for (k = 0; k < 4; k++) {
            delta.x = (state->origin.x - positions[k].x) * 0.001953125f;
            delta.y = (state->origin.y - positions[k].y) * 0.001953125f;
            delta.z = (state->origin.z - positions[k].z) * 0.001953125f;
            offset = delta;
            normalize_vec(&offset);
            offset.x *= state->age;
            offset.y *= state->age;
            offset.z *= state->age;
            for (i = count - 1; i >= 0; i--) {
                point.x = positions[k].x + delta.x * state->phase[i] - offset.x;
                point.y = positions[k].y + delta.y * state->phase[i] - offset.y;
                point.z = positions[k].z + delta.z * state->phase[i] - offset.z;
                state->phase[i] = (state->phase[i] + state->speed[i]) & 0x1FF;
                if (gLoadedObject != 0)
                    spawn_sprite(point.x, point.y, point.z, size, size, 1.0f, effectColor.r, effectColor.g, effectColor.b, effectColor.a, gLoadedObject);
            }
        }
    }
    for (i = 0; i < state->count; i++) {
        angles_to_matrix(&state->rotation[i], &matrix);
        state->rotation[i].x += 2.0f;
        state->rotation[i].y += 8.0f;
        state->rotation[i].z += 4.0f;
        velocity = state->velocity[i];
        velocity.x *= state->age;
        velocity.y *= state->age;
        velocity.z *= state->age;
        point.x = velocity.x * matrix.m[0][0] + velocity.y * matrix.m[0][1] + velocity.z * matrix.m[0][2];
        point.y = velocity.x * matrix.m[1][0] + velocity.y * matrix.m[1][1] + velocity.z * matrix.m[1][2];
        point.z = velocity.x * matrix.m[2][0] + velocity.y * matrix.m[2][1] + velocity.z * matrix.m[2][2];
        point.x += gCamera.pos.x;
        point.y += gCamera.pos.y + 48.0f;
        point.z += gCamera.pos.z;
        if (gLoadedObject != 0)
            spawn_sprite(point.x, point.y, point.z, 32.0f, 32.0f, 1.0f, effectColor.r, effectColor.g, effectColor.b, effectColor.a, gLoadedObject);
    }
}
