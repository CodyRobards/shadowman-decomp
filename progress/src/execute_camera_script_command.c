typedef struct { f32 x, y, z; } V4058;
typedef struct { f32 m[3][3]; } M4058;
typedef struct { u8 pad0[0x24]; V4058 pos; s32 pad30; M4058 mtx; } O4058;
typedef struct { s32 unk0; s32 unk4; O4058 *unk8; s32 unkC; s32 unk10; } E4058;
typedef struct { s32 unk0; s32 unk4; s32 unk8; } P4058;
typedef struct { s32 unk0; s32 unk4; s32 unk8; P4058 *unkC; s32 unk10; } G4058;
typedef struct { u8 pad0[0x1F4]; V4058 unk1F4; u8 pad200[0x17C]; s32 unk37C; } S4058;
extern u32 D_8007C2D0;
extern s32 D_8007C2D4;
extern s32 gCameraModeIndex;
extern s32 gCurrentActorIndex;
extern G4058 *gScriptActorEntries;
extern E4058 gObjectTypeTable[];
extern S4058 gScriptQueueState;
extern s32 gCameraSnapFrames;
void set_dual_camera_targets(s32, s32, f32, f32, f32, f32);

static __inline__ void rot4058(V4058 *in, M4058 *m, V4058 *out)
{
    out->x = in->x * m->m[0][0] + in->y * m->m[0][1] + in->z * m->m[0][2];
    out->y = in->x * m->m[1][0] + in->y * m->m[1][1] + in->z * m->m[1][2];
    out->z = in->x * m->m[2][0] + in->y * m->m[2][1] + in->z * m->m[2][2];
}

/**
 * Executes one camera script command (cmd[1] selects the action) and returns the next command (cmd +
 * 8). Case 1 stores a parameter, case 2 sets up dual camera targets from two script-actor entries, and
 * case 3 rotates an offset by an entry's matrix, adds its position as the script queue's target, and
 * snaps the camera for 2 frames.
 */
s32 *execute_camera_script_command(s32 *cmd)
{
    E4058 *entries;
    V4058 v;
    V4058 out;
    E4058 *entry;
    f32 fx;
    f32 fy;
    s32 firstTarget;
s32 __repair_phase_p;
    s32 secondTarget;

    do { D_8007C2D0 = cmd[1]; } while (0);
    gCameraModeIndex = 4;
    switch ((u32)cmd[1]) {
    case 1:
        D_8007C2D4 = cmd[2];
        break;
    case 2:
        firstTarget = gScriptActorEntries[gCurrentActorIndex].unkC[cmd[2]].unk8;
        fy = (f32)cmd[5] * *(f32 *)0x21ABD4;
        fx = (f32)cmd[4] * *(f32 *)0x21ABD4;
        secondTarget = gScriptActorEntries[gCurrentActorIndex].unkC[cmd[3]].unk8;
        set_dual_camera_targets(firstTarget, secondTarget, fx, fy, (f32)cmd[6], (f32)cmd[7]);
        break;
    case 3:
        __repair_phase_p = cmd[2];
        entries = gObjectTypeTable;
        entry = entries + __repair_phase_p;
        gScriptQueueState.unk37C = __repair_phase_p;
        v.x = cmd[3];
        v.y = cmd[4];
        v.z = cmd[5];
        rot4058(&v, &entry->unk8->mtx, &out);
        v.x = entry->unk8->pos.x;
        v.y = entry->unk8->pos.y;
        v.z = entry->unk8->pos.z;
        gScriptQueueState.unk1F4.x = v.x + out.x;
        gScriptQueueState.unk1F4.y = v.y + out.y;
        gScriptQueueState.unk1F4.z = v.z + out.z;
        gCameraSnapFrames = 2;
        break;
    case 0:
    case 4:
        break;
    }
    return cmd + 8;
}

