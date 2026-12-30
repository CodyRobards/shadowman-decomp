typedef struct { f32 x, y, z; } V3_4E;
typedef struct { V3_4E pos; u8 pad0C[0x18]; V3_4E world; u8 pad30[4]; f32 m[3][3]; u8 pad58[0x22]; s16 unk7A; } P_4E;
typedef struct { u8 pad0[8]; P_4E *actor; u8 padC[4]; void *func; } A_4E;
typedef struct { u8 pad0[0x24]; V3_4E pos; } Cam_4E;
void start_actor_transition(A_4E *, f32);
extern V3_4E D_20308C;
extern u8 D_24E640[];
extern s32 gInputPressed;
extern f32 gTransitionRadiusSq;
extern s32 gAltViewActive;
extern Cam_4E gCamera;
extern s32 gTransitionRowBase;
extern u8 D_8007DB9B;

static __inline__ void rotate_4E(V3_4E *out, V3_4E *in, f32 (*m)[3]) {
    f32 x = in->x;
    f32 y = in->y;
    f32 z = in->z;
    out->x = x * m[0][0] + y * m[0][1] + z * m[0][2];
    out->y = x * m[1][0] + y * m[1][1] + z * m[1][2];
    out->z = x * m[2][0] + y * m[2][1] + z * m[2][2];
}

/**
 * Update handler for a transition actor entry. When the action button is pressed, no alt-view
 * transition is active, the transition radius is idle, and both the actor and its matrix-rotated local
 * offset point are near the camera, it starts the transition and records the actor's row base; in all
 * cases it then advances the entry to the particle-spawn handler.
 */
void update_transition_actor(A_4E *entry) {
    if (gInputPressed & 0x400) {
        if (D_8007DB9B == 0 && gAltViewActive == 0) {
            V3_4E offsetPoint = D_20308C;
            V3_4E rotatedOffset;

            if (gTransitionRadiusSq == *(f32 *)0x203098) {
                P_4E *actor = entry->actor;
                f32 dx = actor->world.x - gCamera.pos.x;
                f32 dy = actor->world.y - gCamera.pos.y;
                f32 dz = actor->world.z - gCamera.pos.z;
                f32 cameraDistSq = dx * dx + dy * dy + dz * dz;

                if (cameraDistSq < *(f32 *)0x20309C) {
                    rotate_4E(&rotatedOffset, &offsetPoint, actor->m);
                    offsetPoint.x = actor->pos.x + rotatedOffset.x;
                    offsetPoint.y = actor->pos.y + rotatedOffset.y;
                    offsetPoint.z = actor->pos.z + rotatedOffset.z;
                    offsetPoint.x = actor->pos.x + rotatedOffset.x - gCamera.pos.x;
                    offsetPoint.y = actor->pos.y + rotatedOffset.y - gCamera.pos.y;
                    offsetPoint.z = actor->pos.z + rotatedOffset.z - gCamera.pos.z;
                    if (offsetPoint.x * offsetPoint.x + offsetPoint.y * offsetPoint.y + offsetPoint.z * offsetPoint.z <= *(f32 *)0x2030A0) {
                        start_actor_transition(entry, cameraDistSq);
                    }
                }
                gTransitionRowBase = actor->unk7A;
            }
        }
    }
    entry->func = D_24E640;
}
