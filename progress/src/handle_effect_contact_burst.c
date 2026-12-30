typedef struct { f32 x, y, z; } Vec_A95CC;
typedef struct {
    u8 pad0[0x2C];
    f32 unk2C;
    f32 unk30;
    u8 pad34[0x1C];
    u8 flags;
    u8 pad51[3];
    Vec_A95CC pos;
} Obj_A95CC;
typedef struct { u8 pad[0x6C]; s32 unk6C; } Sub_A95CC;
typedef struct { u8 pad[8]; Sub_A95CC *sub; } Msg_A95CC;
f32 randomOffset(f32);
f32 randomScaled(f32);
void *spawn_effect(s32, Vec_A95CC *, void *, f32, f32, s32);
void play_sound_by_index(Obj_A95CC *, s32);
void run_contact_callback(Obj_A95CC *, Msg_A95CC *);
void record_contact_hit(s32, Sub_A95CC *, Obj_A95CC *);
extern u8 gParticleVelBase[];
extern u8 gEffectBounced;

void handle_effect_contact_burst(Obj_A95CC *obj, s32 type, Msg_A95CC *msg) {
    u32 i;
    Vec_A95CC v;

    if (type == 2) {
        run_contact_callback(obj, msg);
        if (gEffectBounced != 1) {
            obj->unk30 = 0.0f;
        }
    } else {
        if (type == 1) {
            record_contact_hit(msg->sub->unk6C, msg->sub, obj);
            if (gEffectBounced != 1) {
                obj->unk30 = obj->unk2C = 0.0f;
            }
        } else {
            if (type == 0) {
                if (gEffectBounced != 1) {
                    obj->unk30 = obj->unk2C = 0.0f;
                }
            }
        }
    }
    if (gEffectBounced == 1) {
        f32 t = randomScaled(3.0f);
        f32 k = 0.25f;
        t += 2.0f;
        spawn_effect(0x40, &obj->pos, gParticleVelBase, t, randomScaled(k) + k, 1);
    } else {
        f32 range = 75.0f;
        f32 s = 0.15f;
        f32 size = 2.0f;
        f32 base;
        spawn_effect(0x40, &obj->pos, gParticleVelBase, 8.0f, randomScaled(s) + s, 1);
        base = s;
        for (i = 0; i < 6; i++) {
            v = obj->pos;
            v.x += randomOffset(range);
            v.y += randomOffset(range);
            v.z += randomOffset(range);
            s = randomScaled(4.0f) + size;
            spawn_effect(0x40, &v, gParticleVelBase, s, randomScaled(0.45f) + base, 1);
        }
    }
    if (!(obj->flags & 4)) {
        play_sound_by_index(obj, 0x32);
        obj->flags |= 4;
    }
}
