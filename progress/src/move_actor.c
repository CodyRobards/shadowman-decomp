typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
typedef struct { f32 x, y, z; } CameraVec;
typedef struct { u8 pad[0x38]; f32 height; u8 distance; u8 rest[0x2F]; } CameraProfile;
void transform_vector(f32, f32, f32, void *, void *);
M2C_UNK trace_line_of_sight(f32 *, f32 *, f32, M2C_UNK);
M2C_UNK copy_body_position_to_actor();
M2C_UNK copy_actor_position_to_body();
f32 find_ground_height(CameraVec, f32, f32);
M2C_UNK actor_enter_state_3(void);
s32 get_actor_weapon_stat_decile();
extern CameraProfile gWeaponInfo[];
extern s32 gTraceActive;
extern void *gBody;
extern M2C_UNK gSweepState;
extern s32 gTraceResult;
extern f32 gStepHeight;
extern void *gActor;
extern u16 gCameraGoalNode;

typedef struct { u8 pad_0[0xC]; f32 fC; f32 f10; f32 f14; u8 pad_18[0xC]; CameraVec pos; } PtrRec_D_8006A4FC;
/**
 * Moves the actor body by this frame's displacement (dx, dy, dz) and resolves collisions: snaps to the
 * ground found by raycast while within gStepHeight, and on a fall or a wall hit in the weapon's
 * line-of-sight trace it restores the saved position, zeroes the body's velocity and enters actor
 * state 3. Called by the physics integrator with the animation's flags in animFlags.
 */
void move_actor(f32 dx, f32 dy, f32 dz, s32 animFlags) {
    M2C_UNK *ctx;
    f32 traceStart[3];
    f32 traceEnd[3];
    f32 newY;
    f32 reach;
    f32 drop;
    f32 groundY;
    void *matrix;

    M2C_FIELD(gActor, s8 *, 0x39) = 0;
    M2C_FIELD(gActor, s32 *, 0x48) = (s32) (M2C_FIELD(gActor, s32 *, 0x48) & ~8);
    if ((M2C_FIELD(gActor, s32 *, 0x44) & 0x20000000) || (animFlags & 0x20)) {
        copy_body_position_to_actor();
    }
    ((PtrRec_D_8006A4FC *) gBody)->pos.x = (f32) (((PtrRec_D_8006A4FC *) gBody)->pos.x + dx);
    ((PtrRec_D_8006A4FC *) gBody)->pos.z = (f32) (((PtrRec_D_8006A4FC *) gBody)->pos.z + dz);
    if (animFlags & 0x20) {
        ((PtrRec_D_8006A4FC *) gBody)->pos.y = (f32) (((PtrRec_D_8006A4FC *) gBody)->pos.y + dy);
        goto block_28;
    }
    if (!(M2C_FIELD(gActor, s32 *, 0x44) & 0x20000000)) {
        if ((f32) M2C_FIELD(gActor, u8 *, 0x3E) != *(f32 *)0x2142AC) {
            M2C_FIELD(gActor, u8 *, 0x3E) = 0x14;
        } else {
            M2C_FIELD(gActor, u8 *, 0x3E) = 0x28;
        }
        groundY = find_ground_height(((PtrRec_D_8006A4FC *) gBody)->pos, dx, dz);
        ctx = &gSweepState;
        if (M2C_FIELD(ctx, s32 *, 0x78) == 1) {
            if ((f32) M2C_FIELD(gActor, u8 *, 0x3E) == *(f32 *)0x2142B0) {
                M2C_FIELD(gActor, f32 *, 0xD8) = (f32) M2C_FIELD(ctx, f32 *, 0x84);
                M2C_FIELD(gActor, s32 *, 0xDC) = (s32) (M2C_FIELD(M2C_FIELD(ctx, void **, 0x8C), s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(ctx, void **, 0x90), u16 *, 8) * 0x10));
                M2C_FIELD(gActor, s16 *, 0xE0) = (s16) M2C_FIELD(M2C_FIELD(ctx, void **, 0x90), u8 *, 2);
            }
        } else {
            M2C_FIELD(gActor, s32 *, 0xDC) = 0;
        }
        newY = ((PtrRec_D_8006A4FC *) gBody)->pos.y + dy;
        ((PtrRec_D_8006A4FC *) gBody)->pos.y = newY;
        if ((f32) M2C_FIELD(gActor, u8 *, 0x3E) == *(f32 *)0x2142B4) {
            drop = fabsf(newY - groundY);
            if (drop != 0.0f) {
                if (drop <= gStepHeight) {
                    ((PtrRec_D_8006A4FC *) gBody)->pos.y = groundY;
                }
            }
        }
        if ((fabs((f64) (((PtrRec_D_8006A4FC *) gBody)->pos.y - groundY)) > (f64) gStepHeight) || (M2C_FIELD(gActor, f32 *, 0x8C) < *(f32 *)0x2142B8)) {
            M2C_FIELD(gActor, s8 *, 0x39) = 1;
            copy_actor_position_to_body();
            ((PtrRec_D_8006A4FC *) gBody)->fC = 0;
            ((PtrRec_D_8006A4FC *) gBody)->f14 = 0;
            ((PtrRec_D_8006A4FC *) gBody)->f10 = 0;
            if ((M2C_FIELD(gActor, s16 *, 0x5A) > 0) && (M2C_FIELD(gActor, s8 *, 0x4C) == 0) && (M2C_FIELD(gActor, s32 *, 0x44) & 0x20000)) {
                if ((u32) (get_actor_weapon_stat_decile() & 0xFFFF) >= 6U) {
                    M2C_FIELD(gActor, u16 *, 0x22) = (u16) gCameraGoalNode;
                    M2C_FIELD(gActor, u16 *, 0x18) = (u16) gCameraGoalNode;
                    M2C_FIELD(gActor, s8 *, 0x4F) = 4;
                }
                M2C_FIELD(gActor, s32 *, 0x48) = (s32) (M2C_FIELD(gActor, s32 *, 0x48) | 8);
                M2C_FIELD(gActor, s32 *, 0x44) = (s32) (M2C_FIELD(gActor, s32 *, 0x44) | 0x400000);
                actor_enter_state_3();
            }
        } else {
            goto block_28;
        }
    } else {
block_28: {
        f32 zero;
        s32 hit;
        traceStart[0] = ((PtrRec_D_8006A4FC *) gBody)->pos.x;
        traceStart[2] = ((PtrRec_D_8006A4FC *) gBody)->pos.z;
        traceStart[1] = ((PtrRec_D_8006A4FC *) gBody)->pos.y + gWeaponInfo[M2C_FIELD(gActor, u8 *, 0x40)].height;
        zero = 0.0f;
        reach = (f32) gWeaponInfo[M2C_FIELD(gActor, u8 *, 0x40)].distance;
        matrix = gBody + 0x34;
        transform_vector(zero, zero, reach, traceEnd, matrix);
        gTraceActive = 1;
        traceEnd[0] += traceStart[0];
        traceEnd[1] += traceStart[1];
        traceEnd[2] += traceStart[2];
        trace_line_of_sight(traceStart, traceEnd, reach, 1);
        gTraceActive = 0;
        hit = gTraceResult;
        if ((hit == 1) && (M2C_FIELD(gActor, u8 *, 0x40) != 0x24)) {
            if (M2C_FIELD(gActor, u8 *, 0x38) != 0xB) {
                M2C_FIELD(gActor, s8 *, 0x39) = (s8) hit;
                copy_actor_position_to_body();
                ((PtrRec_D_8006A4FC *) gBody)->fC = zero;
                ((PtrRec_D_8006A4FC *) gBody)->f14 = zero;
                ((PtrRec_D_8006A4FC *) gBody)->f10 = zero;
                if ((M2C_FIELD(gActor, s16 *, 0x5A) > 0) && (M2C_FIELD(gActor, s8 *, 0x4C) == 0) && (M2C_FIELD(gActor, s32 *, 0x44) & 0x20000)) {
                    if ((u32) (get_actor_weapon_stat_decile() & 0xFFFF) >= 6U) {
                        M2C_FIELD(gActor, u16 *, 0x22) = (u16) gCameraGoalNode;
                        M2C_FIELD(gActor, u16 *, 0x18) = (u16) gCameraGoalNode;
                        M2C_FIELD(gActor, s8 *, 0x4F) = 4;
                    }
                    M2C_FIELD(gActor, s32 *, 0x44) = (s32) (M2C_FIELD(gActor, s32 *, 0x44) | 0x400000);
                    M2C_FIELD(gActor, s8 *, 0x4C) = 5;
                    actor_enter_state_3();
                }
            } else {
                goto block_39;
            }
        } else {
block_39:
            if (!(M2C_FIELD(gActor, s32 *, 0x44) & 0x20000000) && !(animFlags & 0x20) && ((f32) M2C_FIELD(gActor, u8 *, 0x3E) == *(f32 *)0x2142BC)) {
                copy_body_position_to_actor();
            }
        }
    }}
}

