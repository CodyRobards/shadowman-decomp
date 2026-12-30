f32 randomOffset(f32);
f32 randomScaled(f32);
s32 quat_rotate_vec(void *, void *, void *);
s32 quat_limit_w(void *, f32);
s32 quat_from_vectors(void *, void *, void *);
s32 vec3_normalize(void *);
s32 spawn_effect(s32, s32, s32, f32, f32, s32);
s32 finish_expired_effect(void *);
s32 play_sound_by_index(void *, s32);
s32 update_effect();
typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 w, x, y, z; } Quat;
typedef struct { char pad0[0x24]; Vec3 v24; } D75568_t;
extern D75568_t gCamera;
extern Vec3 D_80036B1C;
extern f32 gEffectDelta;
typedef struct {
    char pad0[0x2C];
    f32 m2C;
    f32 m30;
    char pad34[0x1C];
    u8 m50;
    s8 m51;
    char pad52[2];
    Vec3 v54;
    char pad60[0xC];
    Vec3 v6C;
    char pad78[0xC];
    Vec3 v84;
    Vec3 v90;
} Rec;
void update_fading_effect(Rec *r) {
    Vec3 sp18;
    Vec3 sp28;
    Vec3 sp38;
    Vec3 sp48;
    Quat sp58;
    f32 k;
    u32 i;

    if (r->m51 == 0) {
        update_effect();
        r->v84.x += r->v90.x;
        r->v84.y += r->v90.y;
        r->v84.z += r->v90.z;
        if (r->m50 & 2) {
            sp38.x = gCamera.v24.x - r->v54.x;
            sp38.y = gCamera.v24.y - r->v54.y;
            sp38.z = gCamera.v24.z - r->v54.z;
            sp48 = r->v6C;
            vec3_normalize(&sp48);
            quat_from_vectors(&sp48, &sp38, &sp58);
            quat_limit_w(&sp58, 0.9992f);
            quat_rotate_vec(&sp58, &sp48, &r->v6C);
            k = *(f32 *)(*(u8 **)0x217BD4 + 0x1C);
            r->v6C.x *= k;
            r->v6C.y *= k;
            r->v6C.z *= k;
        }
    } else if (r->m51 == 1) {
        sp28 = r->v54;
        sp28.x -= r->v6C.x * 2.0f;
        sp28.y -= r->v6C.y * 2.0f;
        sp28.z -= r->v6C.z * 2.0f;
        spawn_effect(0x46, (s32)&sp28, (s32)&D_80036B1C, 8.0f, randomScaled(0.15f) + 0.15f, 1);
        for (i = 0; i < 3; i++) {
            sp18 = sp28;
            sp18.x += randomOffset(75.0f);
            sp18.y += randomOffset(75.0f);
            sp18.z += randomOffset(75.0f);
            spawn_effect(0x46, (s32)&sp18, (s32)&D_80036B1C, randomScaled(4.0f) + 2.0f, randomScaled(0.45f) + 0.15f, 1);
        }
        r->m51++;
    }
    r->m30 -= gEffectDelta;
    if (r->m30 <= 0.0f) {
        r->m30 = 0.0f;
    }
    if (r->m30 <= 0.0f) {
        if (r->m51 == 0) {
r->v84 = D_80036B1C;
r->m51++;
r->m2C = 20.0f;
r->m30 = 20.0f;
            play_sound_by_index(r, 0x2D);
        } else {
            finish_expired_effect(r);
        }
    }
}
