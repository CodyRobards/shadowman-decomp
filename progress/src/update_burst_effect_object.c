typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    Vec3 pos;
    Vec3 prev;
    char pad18[0xC];
    Vec3 rot;
} Part;

typedef struct {
    char pad0[0x30];
    Part *parts[10];
} PartList;

typedef struct Obj Obj;

typedef struct {
    char pad0[0x18];
    void (*fn)(Obj *);
} ObjVt;

struct Obj {
    char pad0[0x8];
    ObjVt *vt;
    PartList *list;
    char pad10[0xC];
    s32 handle;
    f32 m20;
    char pad24[0x8];
    f32 m2C;
    f32 timer;
    char pad34[0x1D];
    s8 state;
    char pad52[0x2];
    Vec3 pos;
    char pad60[0x28];
    f32 m88;
};

s32 play_sound_at(Vec3 *, s32, s32);
void stop_sound(s32);
f32 math_cos(f32);
f32 math_sin(f32);
f32 powf(f32, f32);
void queue_camera_command(s32, f32, f32, f32);
f32 random_offset(f32);
f32 random_scaled(f32);
void angles_to_matrix(Vec3 *, f32 *);
void free_effect_emitter_if_expired(Part *);
void spawn_effect(s32, Vec3 *, s32 *, f32, f32, s32);
void spawn_capped_particle(Vec3 *, f32 *, f32, Vec3 *);
void finish_expired_effect(Obj *);
void play_effect_sound(Obj *, s32);
void play_sound_by_index(Obj *, s32);
void spawn_child_effect_with_fields(Vec3 *, s32 *, f32, s32, s32, s32, s32);
void spawn_part_trail_scatter_particle(Part *, Obj *);
extern s32 gParticleVelBase;
extern s16 D_00216BC6;
extern f32 gEffectState[];

/**
 * Per-frame update, reached through the effect object's vtable, for a ten-part explosion effect. State
 * 0 starts its looping sound and spins each part around the object position (growing them once the
 * timer is high), spawning trail-scatter particles; state 1 stops the sound and shrinks the parts;
 * state 2 fires the main burst — a ring of capped particles, explosion effects, a camera shake and a
 * child effect; state 3 rains occasional secondary explosions while ramping two fields. When the timer
 * expires it frees every part and calls the object's finish callback.
 */
void update_burst_effect_object(Obj *arg0) {
    f32 sp20[3];
    Vec3 sp30;
    Vec3 sp40;
    Vec3 sp50;
    f32 sp60[11];
    PartList *list;
    ObjVt *vt;
    Part *p;
    u32 i;
    f32 x, y, z;

    list = arg0->list;
    vt = arg0->vt;
    if (list == NULL) {
        finish_expired_effect(arg0);
        return;
    }
    arg0->timer -= gEffectState[5];
    if (arg0->timer <= 0.0f) {
        arg0->timer = 0.0f;
    }
    switch (arg0->state) {
    case 0:
        if (arg0->handle == 0) {
            arg0->handle = play_sound_at(&arg0->pos, 0x7F, D_00216BC6);
        }
        for (i = 0; i < 10; i++) {
            if (list->parts[i] != NULL) {
                p = list->parts[i];
                p->prev = p->pos;
                sp50 = p->pos;
                p->rot.x += gEffectState[5] * 0.008f;
                p->rot.y += gEffectState[5] * 0.008f;
                p->rot.z += gEffectState[5] * 0.008f;
                if (arg0->timer >= 260.0f) {
                    f32 f = powf(1.1f, gEffectState[5]);
                    sp50.x *= f;
                    sp50.y *= f;
                    sp50.z *= f;
                }
                angles_to_matrix(&p->rot, sp60);
                x = sp50.x;
                y = sp50.y;
                z = sp50.z;
                p->pos.x = x * sp60[0] + y * sp60[1] + z * sp60[2];
                p->pos.y = x * sp60[3] + y * sp60[4] + z * sp60[5];
                p->pos.z = x * sp60[6] + y * sp60[7] + z * sp60[8];
                spawn_part_trail_scatter_particle(p, arg0);
            }
        }
        if (arg0->timer <= 1.0f) {
            arg0->state++;
            arg0->timer = arg0->m2C = 80.0f;
        }
        break;
    case 1:
        if (arg0->handle != 0) {
            stop_sound(arg0->handle);
            arg0->handle = 0;
            play_sound_by_index(arg0, 2);
        }
        for (i = 0; i < 10; i++) {
            if (list->parts[i] != NULL) {
                f32 f;
                p = list->parts[i];
                p->prev = p->pos;
                f = powf(0.925f, gEffectState[5]);
                p->pos.x *= f;
                p->pos.y *= f;
                p->pos.z *= f;
                spawn_part_trail_scatter_particle(p, arg0);
            }
        }
        if (arg0->timer <= 1.0f) {
            arg0->state++;
            arg0->timer = arg0->m2C = 80.0f;
            play_sound_by_index(arg0, 3);
        }
        break;
    case 2:
        if (arg0->timer <= 80.0f) {
            play_effect_sound(arg0, 2);
            arg0->m20 = 0.0f;
            arg0->state++;
            for (i = 0; i < 6; i++) {
                sp30 = arg0->pos;
                sp30.x += math_sin(i * 1.0471977f) * 60.0f;
                sp30.z -= math_cos(i * 1.0471977f) * 60.0f;
                sp20[1] = 20.0f;
                sp20[0] = (sp30.x - arg0->pos.x) * 0.52f;
                sp20[2] = (sp30.z - arg0->pos.z) * 0.52f;
                spawn_capped_particle(&sp30, sp20, 48.0f, &arg0->pos);
                sp20[1] = 30.0f;
                sp20[0] = (sp30.x - arg0->pos.x) * 0.15f;
                sp20[2] = (sp30.z - arg0->pos.z) * 0.15f;
                spawn_capped_particle(&sp30, sp20, 48.0f, &arg0->pos);
            }
            queue_camera_command(1, 90.0f, 15.0f, 20.0f);
            spawn_effect(0x29, &arg0->pos, &gParticleVelBase, 16.0f, random_scaled(0.15f) + 0.15f, 1);
            for (i = 0; i < 6; i++) {
                sp30 = arg0->pos;
                sp30.x += random_offset(75.0f);
                sp30.y += random_offset(75.0f);
                sp30.z += random_offset(75.0f);
                spawn_effect(0x29, &sp30, &gParticleVelBase, random_scaled(4.0f) + 8.0f, random_scaled(0.45f) + 0.15f, 1);
            }
            spawn_child_effect_with_fields(&arg0->pos, &gParticleVelBase, 500.0f, 500, 40, 10, 0);
        }
        break;
    case 3:
        if (arg0->timer > 10.0f) {
            if (random_scaled(10.0f) > 7.0f) {
                sp30 = arg0->pos;
                sp30.x += random_offset(240.0f);
                sp30.y += random_offset(240.0f);
                sp30.z += random_scaled(140.0f);
                spawn_effect(0x29, &sp30, &gParticleVelBase, 16.0f, random_scaled(0.15f) + 0.15f, 1);
                for (i = 0; i < 6; i++) {
                    sp40 = sp30;
                    sp40.x += random_offset(75.0f);
                    sp40.y += random_offset(75.0f);
                    sp40.z += random_offset(75.0f);
                    spawn_effect(0x29, &sp40, &gParticleVelBase, random_scaled(4.0f) + 8.0f, random_scaled(0.45f) + 0.15f, 1);
                }
            }
        }
        arg0->m20 += gEffectState[5] * 0.15f;
        arg0->m88 += gEffectState[5] * 20.0f;
        break;
    }
    if (arg0->timer <= 0.0f) {
        for (i = 0; i < 10; i++) {
            if (list->parts[i] != NULL) {
                free_effect_emitter_if_expired(list->parts[i]);
            }
        }
        if (vt->fn != NULL) {
            vt->fn(arg0);
        }
    }
}
