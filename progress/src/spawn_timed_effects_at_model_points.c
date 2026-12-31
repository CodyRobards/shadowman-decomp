typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 cur; f32 total; } Timer;
typedef struct { u8 pad0[0x3E]; s16 count; } Model;
typedef struct { s32 unk0; u8 pad4[4]; s32 unk8; u8 padC[4]; u32 type; u8 pad14[2]; u8 unk16; u8 pad17[0xD]; Timer *timer; } Effect;
typedef struct { u8 pad0[0x10C]; Model *model; } Actor;
extern f32 gEffectFrameTimes[];
s8 *set_mem(void *, s32, s32);
f32 random_offset(f32);
f32 random_scaled(f32);
void transform_motion_point(void *, s32, void *, void *);
s32 spawn_effect(s32, Vec3 *, Vec3 *, f32, f32, s32);
void forward_actor_sound_command(s32, s32, s32);
/**
 * Effect-node update called from update_effect_nodes: while its timer runs, spawn sub-effects (by node
 * type) at a growing number of the actor model's motion points, with random directions, then count the
 * timer down; when the node's active byte is not 1, forward to the actor sound-node manager instead.
 */
void spawn_timed_effects_at_model_points(Effect *effectNode, Actor *actor) {
    if (effectNode->unk16 == 1) {
        Vec3 offset;
        Vec3 spawnPos;
        Vec3 effectDir;
        Timer *timer;
        Model *model;
        s32 count;
        s32 i;

        set_mem(&offset, 0, sizeof(Vec3));
        set_mem(&effectDir, 0, sizeof(Vec3));
        timer = effectNode->timer;
        model = actor->model;
        if (timer->cur > 0.0f) {
            if (model != NULL) {
                count = model->count - timer->cur * model->count / timer->total;
                if (count < 0) {
                    count = 0;
                }
                if (count > model->count) {
                    count = model->count;
                }
                for (i = 0; i < count; i++) {
                    effectDir.x = random_offset(2.0f);
                    effectDir.y = random_scaled(2.0f);
                    effectDir.z = random_offset(2.0f);
                    transform_motion_point(model, i, &offset, &spawnPos);
                    switch (effectNode->type) {
                    case 1:
                        spawn_effect(0x4B, &spawnPos, &effectDir, random_scaled(8.0f) + 1.4f, random_scaled(0.1f) + 0.2f, 1);
                        break;
                    case 2:
                    case 3:
                        spawn_effect(3, &spawnPos, &effectDir, random_scaled(8.0f) + 1.4f, random_scaled(0.1f) + 0.2f, 1);
                        break;
                    }
                }
            }
            timer->cur -= gEffectFrameTimes[1];
        }
    } else {
        forward_actor_sound_command(4, effectNode->unk0, effectNode->unk8);
    }
}
