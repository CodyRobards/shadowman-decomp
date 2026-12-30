typedef struct { s32 x, y, z; } V3;
typedef struct { s16 anim[3]; u8 pad6[0x16]; u16 flags; u8 pad1E[0x16]; void *motionData; } A10C;
typedef struct { u8 pad0[0x90]; s16 status90; u8 pad92[8]; u16 subState9A; u8 pad9C[0xA]; s16 stateA6; u8 padA8[0x64]; A10C *motionState; } G;
typedef struct { u8 pad0[0xC]; s16 fC; s16 fE; s16 f10; } C64;
typedef struct { V3 homePosition; u8 padC[0xC]; V3 rotation; V3 position; u8 pad30[0x34]; C64 *subObj; u8 pad68[9]; s8 teamId; u8 pad72[0x16]; s32 teamNode; } Obj;
extern G *D_8007B0B0;
extern Obj *D_8007B0B4;
extern Obj *gBody;
extern G *gActor;
extern u8 D_800312D0[];
extern V3 D_2142E8;
extern V3 D_2142F4;
s32 flag_is_set(s32);
void start_motion(void *, void *, s32, s32, s32, s32);
void update_object_rotation_matrix(void *);
void move_node_to_team_list(s32, s32);

/* Spawn-side sibling of start_current_body_motion: when flag 0x8A is clear
 * and the current actor's sub-state (+0x9A) is 2, clear the motion state's
 * three slots, start motion mode 1 on the current body, place the body at
 * the fixed spawn transform (0x2142E8/0x2142F4), zero its sub-object fields,
 * publish the pair as gBody/gActor, set stateA6 to 0x8C, and move the body
 * node onto team list 8 if it is not already there. */
void start_body_motion_from_spawn(void) {
    if (flag_is_set(0x8A) == 0) {
        G *actor = D_8007B0B0;
        s32 subState = actor->subState9A;
        if (subState == 2) {
            Obj *bodyObj;
            V3 spawnPos;
            V3 spawnRot;
            actor->motionState->motionData = D_800312D0;
            actor->motionState->anim[2] = -1;
            actor->motionState->anim[1] = -1;
            actor->motionState->anim[0] = -1;
            start_motion(D_8007B0B4, actor->motionState, 1, 10, 10, subState);
            D_8007B0B0->status90 = 1;
            D_8007B0B0->motionState->flags &= ~2;
            bodyObj = D_8007B0B4;
            spawnPos = D_2142E8;
            spawnRot = D_2142F4;
            *(V3 *)((u8 *)D_8007B0B4 + 0x24) = spawnPos;
            *(V3 *)D_8007B0B4 = spawnPos;
            *(V3 *)((u8 *)D_8007B0B4 + 0x18) = spawnRot;
            update_object_rotation_matrix(D_8007B0B4);
            D_8007B0B4->subObj->fC = 0;
            gBody = D_8007B0B4;
            D_8007B0B4->subObj->fE = 0;
            gActor = D_8007B0B0;
            D_8007B0B4->subObj->f10 = 0;
            update_object_rotation_matrix(D_8007B0B4);
            D_8007B0B0->stateA6 = 0x8C;
            D_8007B0B0->subState9A = subState;
            if (D_8007B0B4->teamId != 8) {
                move_node_to_team_list(D_8007B0B4->teamNode, 8);
            }
        }
    }
}
