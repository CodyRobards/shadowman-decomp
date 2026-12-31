u32 random_next(void);
void transform_vector(f32, f32, f32, void *, void *);
void build_rotation_matrix(void *, void *, void *);      /* extern */
s32 trace_collision(f32 *, f32 *, f32);           /* extern */
void set_actor_state(u8);
typedef struct { f32 x, y, z; } Vec3f71370;
f32 find_ground_height(Vec3f71370, f32, f32);
void commit_actor_attack(s32);
typedef struct {
    u8 pad0[0xD];
    u8 unk0D;
    u8 unk0E;
    u8 pad0F[0x29];
    f32 unk38;
    u8 unk3C;
    u8 pad3D[8];
    u8 unk45;
    u8 pad46[0x26];
} TableEntry71370;
extern TableEntry71370 gWeaponInfo[];
extern s32 gTraceActive;
typedef struct {
    u8 pad00[0xC];
    s32 unk0C, unk10, unk14;
    f32 unk18, unk1C, unk20, unk24, unk28, unk2C, unk30;
    f32 unk34[3][3];
} Motion71370;
extern Motion71370 *gBody;
extern s32 gTraceResult;
extern f32 gStepHeight;
typedef struct {
    u8 pad00[0x14];
    s8 unk14;
    u8 pad15[0x13];
    s32 unk28;
    s16 unk2C;
    u8 pad2E[0xE];
    s8 unk3C, unk3D, unk3E;
    u8 pad3F;
    u8 unk40;
    u8 pad41[3];
    s32 unk44, unk48;
    s8 unk4C;
    u8 pad4D[2];
    s8 unk4F;
    u8 pad50;
    s8 unk51;
    u8 pad52[2];
    u8 unk54;
    u8 pad55[7];
    u8 unk5C;
    u8 pad5D[3];
    f32 unk60, unk64;
    u8 unk68;
    u8 pad69[7];
    f32 unk70, unk74, unk78;
    u8 pad7C[0x10];
    f32 unk8C;
    u8 pad90[0x7C];
    struct {
        u8 pad0[0x1C];
        u16 unk1C;
    } *unk10C;
} State71370;
extern State71370 *gActor;
extern f64 fabs(f64);

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x58, 0x5c, 0x60, 0x64], gap at: 0x50. */
/**
 * One step of an enemy actor's lunging attack: first it counts down a randomly chosen turn, then it
 * steps forward in increments, tracing ahead with its weapon range and committing the attack once
 * fully extended or blocked. Called from the actor behaviour/AI state dispatchers.
 */
void update_actor_lunge_attack_step(void) {
    f32 sp18[3];
    f32 sp28[3];
    State71370 *temp_a0_2;
    State71370 *temp_a0_3;
    State71370 *temp_a0_6;
    State71370 *temp_v1_3;
    f32 temp_f0;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    s32 temp_a0;
    u32 converted;
    s32 temp_v0_4;
    s32 temp_v1_2;
    u8 temp_v1;
    Motion71370 *temp_a0_4;
    void *temp_a0_5;
    Motion71370 *temp_v0;
    Motion71370 *temp_v0_2;
    Motion71370 *temp_v0_3;
    Motion71370 *temp_v1_4;

    gActor->unk3C = 2;
    gActor->unk54 = 0;
    if (!(*(volatile s32 *)&gActor->unk44 & 1)) {
        Motion71370 *motion;
        s32 flags = gActor->unk44 | 1;
        motion = gBody;
        gActor->unk70 = (f32) motion->unk24;
        gActor->unk74 = (f32) motion->unk28;
        gActor->unk78 = (f32) motion->unk2C;
        gActor->unk44 = flags;
        temp_f20 = motion->unk1C;
        if (gActor->unk51 == 3) {
            if (!(flags & 0x400000) && (random_next() & 1)) {
                gActor->unk60 = temp_f20;
            } else {
                temp_f21 = 100.0f;
                gActor->unk60 = (f32) (temp_f20 - temp_f21);
                if (random_next() & 1) {
                    gActor->unk60 = (f32) (temp_f20 + temp_f21);
                }
            }
        }
        temp_v1 = (u8) gActor->unk51;
        gActor->unk51 = (s8) (temp_v1 - 1);
        if ((temp_v1 << 0x18) <= 0) {
            gBody->unk24 = gActor->unk70;
            gBody->unk28 = gActor->unk74;
            gBody->unk2C = gActor->unk78;
            gBody->unk0C = 0;
            gBody->unk10 = 0;
            gBody->unk14 = 0;
            gActor->unk28 = 0;
            gActor->unk44 &= ~1;
            gActor->unk51 = 3;
            temp_v1_2 = gActor->unk44;
            if (temp_v1_2 & 0x400000) {
                temp_f20 = gBody->unk1C;
                temp_f20 += 180.0f;
                if (temp_f20 < 0.0f) {
                    temp_f20 += 360.0f;
                }
                temp_f0 = 360.0f;
                if (temp_f0 < temp_f20) {
                    temp_f20 -= temp_f0;
                }
                gActor->unk44 = (s32) (temp_v1_2 | 0x40);
                gActor->unk2C = (u32) temp_f20;
                temp_a0_2 = gActor;
                temp_a0_2->unk5C = (u8) gWeaponInfo[temp_a0_2->unk40].unk0E;
                temp_v1_3 = gActor;
                if (temp_v1_3->unk48 & 8) {
                    temp_v1_3->unk54 = 0x14U;
                } else {
                    temp_v1_3->unk4F = 0;
                    temp_a0_3 = gActor;
                    temp_a0_3->unk54 = (u8) gWeaponInfo[temp_a0_3->unk40].unk45;
                }
                gActor->unk14 = 0x32;
                gActor->unk3E = 0;
                gActor->unk3D = 0x28;
                set_actor_state(0xF);
            } else {
                gActor->unk54 = (u8) gWeaponInfo[gActor->unk40].unk45;
                set_actor_state(2);
            }
            return;
        }
        {
            State71370 *p = gActor;
            temp_f20 = p->unk60;
            p->unk5C = gWeaponInfo[p->unk40].unk0D;
            p->unk60 = temp_f20 + 25.0f;
        }
        if (!((u8) gActor->unk51 & 1)) {
            temp_f20 = -temp_f20;
        }
        if (temp_f20 < 0.0f) {
            temp_f20 += 360.0f;
        }
        temp_f0_3 = 360.0f;
        if (temp_f0_3 < temp_f20) {
            temp_f20 -= temp_f0_3;
        }
        gActor->unk64 = temp_f20;
        gActor->unk68 = 0xAU;
        return;
    }
    temp_f20 = gBody->unk1C;
    gBody->unk1C = (f32) gActor->unk64;
    gBody->unk24 = gActor->unk70;
    gBody->unk28 = gActor->unk74;
    gBody->unk2C = gActor->unk78;
    gBody->unk0C = 0;
    gBody->unk10 = 0;
    gBody->unk14 = 0;
    build_rotation_matrix(&gBody->unk18, gBody->unk34, &gBody->unk24);
    sp18[0] = gBody->unk24;
    sp18[1] = gBody->unk28;
    sp18[2] = gBody->unk2C;
    transform_vector(0.0f, 0.0f, (f32) gActor->unk68, sp28, gBody->unk34);
    gActor->unk68 = (u32) ((f32) gActor->unk68 + 100.0f);
    temp_a0_4 = gBody;
    temp_a0_4->unk24 = (f32) (temp_a0_4->unk24 + sp28[0]);
    temp_a0_4->unk28 = (f32) (temp_a0_4->unk28 + sp28[1]);
    temp_a0_4->unk2C = (f32) (temp_a0_4->unk2C + sp28[2]);
    gTraceActive = 1;
    sp18[0] = temp_a0_4->unk24;
    sp18[1] = temp_a0_4->unk28 + gWeaponInfo[gActor->unk40].unk38;
    sp18[2] = temp_a0_4->unk2C;
    temp_a0_5 = temp_a0_4->unk34;
    transform_vector(0.0f, 0.0f, (f32) gWeaponInfo[gActor->unk40].unk3C, sp28, temp_a0_5);
    temp_v0 = gBody;
    sp28[0] += temp_v0->unk24;
    sp28[1] = sp18[1];
    sp28[2] += temp_v0->unk2C;
    trace_collision(sp18, sp28, (f32) gWeaponInfo[gActor->unk40].unk3C);
    temp_f21 = (f32) gTraceResult;
    gTraceActive = 0;
    if (!(gActor->unk10C->unk1C & 0x20)) {
        temp_f22 = 1.0f;
        temp_f0_5 = find_ground_height(*(Vec3f71370 *)&gBody->unk24, 0.0f, temp_f22);
        temp_v1_4 = gBody;
        temp_v1_4->unk24 = gActor->unk70;
        temp_v1_4->unk28 = gActor->unk74;
        temp_v1_4->unk2C = gActor->unk78;
        temp_v1_4->unk1C = temp_f20;
        if (gActor->unk8C < 0.7f) {
            temp_f21 = temp_f22;
        }
        if ((fabs(temp_v1_4->unk28 - temp_f0_5) > gStepHeight) || (temp_f21 == temp_f22)) {
            temp_v1_4->unk24 = gActor->unk70;
            temp_v1_4->unk28 = gActor->unk74;
            temp_v1_4->unk2C = gActor->unk78;
            temp_v1_4->unk1C = temp_f20;
            gActor->unk44 &= ~1;
            return;
        }
    } else {
        temp_v0_3 = gBody;
        temp_v0_3->unk24 = gActor->unk70;
        temp_v0_3->unk28 = gActor->unk74;
        temp_v0_3->unk2C = gActor->unk78;
        temp_v0_3->unk1C = temp_f20;
        if (temp_f21 == 1.0f) {
            gActor->unk44 &= ~1;
            return;
        }
    }
    if ((u8) gActor->unk68 >= 0xC8U) {
        gActor->unk3E = 0;
        gActor->unk3D = 0x28;
        gBody->unk24 = gActor->unk70;
        gBody->unk28 = gActor->unk74;
        gBody->unk2C = gActor->unk78;
        gBody->unk1C = temp_f20;
        gActor->unk70 = sp28[0];
        gActor->unk74 = sp28[1];
        gActor->unk78 = sp28[2];
        gActor->unk44 &= ~1;
        gActor->unk3C = 2;
        gActor->unk51 = 3;
        gActor->unk14 = 0;
        gActor->unk28 = 0;
        temp_v0_4 = gActor->unk44 | 0x40;
        gActor->unk44 = temp_v0_4;
        if (temp_v0_4 & 0x400000) {
            gBody->unk0C = 0;
            gBody->unk10 = 0;
            gBody->unk14 = 0;
            if (!(gActor->unk48 & 8)) {
                gActor->unk4F = 0;
            }
            gActor->unk3E = 0;
            gActor->unk3D = 0x28;
            commit_actor_attack(0xF);
            gActor->unk54 = (u8) gWeaponInfo[gActor->unk40].unk45;
            gActor->unk14 = 0x32;
            if (gActor->unk48 & 8) {
                gActor->unk54 = 0x14U;
            }
            if (gActor->unk48 & 0x200) {
                gActor->unk54 = 0x28;
                return;
            }
            return;
        }
        commit_actor_attack(5);
        gActor->unk54 = (u8) gWeaponInfo[gActor->unk40].unk45;
        if ((gActor->unk48 & 8) && (gActor->unk4C > 0)) {
            gActor->unk54 = 0x14U;
        }
    }
}
