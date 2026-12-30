typedef struct { f32 x, y, z; } Vec;
typedef struct { u8 pad0[0x24]; Vec pos; u8 pad30[4]; f32 rotationMatrix[3][3]; u8 pad58[0x14]; struct MoveState *moveState; u8 pad70[0xA]; s16 triggerFlag; } Obj;
typedef struct MoveState { s32 phase; u8 pad4[8]; Vec restPos; f32 amount; } MoveState;
typedef struct { u8 pad0[0xC]; Vec travelOffset; } Info;
typedef struct { u8 pad0[8]; Obj *obj; Info *info; } Arg;
extern void send_nearby_actors_to_node(Obj *, f32);
extern f32 distance_between_points(void *, Vec *);
extern f32 gFrameDelta;
extern u8 gCameraPos[];

static __inline__ void rotate(Vec *out, Vec *in, f32 (*m)[3]) {
    out->x = in->x * m[0][0] + in->y * m[0][1] + in->z * m[0][2];
    out->y = in->x * m[1][0] + in->y * m[1][1] + in->z * m[1][2];
    out->z = in->x * m[2][0] + in->y * m[2][1] + in->z * m[2][2];
}

/**
 * Per-frame update for an object that extends out along a rotated travel
 * offset and retracts again.
 *
 * The move-state phase drives the motion: 0 picks the starting phase from
 * the object's trigger flag and clears that flag, 1 waits for the flag to
 * become 1, 2 rests retracted, 3 extends (amount grows to the limit in
 * *(f32 *)0x2032D4), 4 retracts (amount falls to 0 and the object snaps
 * back to its rest position), and 5 holds extended until the camera is
 * farther than *(f32 *)0x2032C8 away. In phases 3 and 4 the position is
 * the rest position plus the travel offset scaled by the current amount
 * and rotated by the object's matrix. In every phase except 1 and 2 the
 * nearby actors are sent to this object's node.
 */
void update_extending_object(Arg *entry) {
    Obj *obj = entry->obj;
    MoveState *moveState = obj->moveState;
    Info *info = entry->info;
    Vec scaledOffset;
    Vec rotatedOffset;

    if ((u32)(moveState->phase - 1) >= 2) {
        send_nearby_actors_to_node(obj, 40000.0f);
    }
    switch (moveState->phase) {
        case 0:
            {
                s32 nextPhase = 1;
                if (!obj->triggerFlag) {
                    nextPhase = 2;
                }
                moveState->phase = nextPhase;
            }
            obj->triggerFlag = 0;
            break;
        case 1:
            if (obj->triggerFlag == 1) {
                moveState->phase = 2;
            }
            break;
        case 5:
            if (*(f32 *)0x2032C8 < distance_between_points(gCameraPos, &obj->pos)) {
                moveState->phase = 4;
            }
            break;
        case 4:
            moveState->amount -= gFrameDelta * *(f32 *)0x2032CC;
            if (moveState->amount <= 0.0f) {
                moveState->amount = 0.0f;
                moveState->phase = 2;
                obj->pos = moveState->restPos;
                break;
            }
            scaledOffset.x = moveState->amount * info->travelOffset.x;
            scaledOffset.y = moveState->amount * info->travelOffset.y;
            scaledOffset.z = moveState->amount * info->travelOffset.z;
            rotate(&rotatedOffset, &scaledOffset, obj->rotationMatrix);
            obj->pos.x = moveState->restPos.x + rotatedOffset.x;
            obj->pos.y = moveState->restPos.y + rotatedOffset.y;
            obj->pos.z = moveState->restPos.z + rotatedOffset.z;
            break;
        case 3:
            moveState->amount += gFrameDelta * *(f32 *)0x2032D0;
            if (*(f32 *)0x2032D4 <= moveState->amount) {
                moveState->amount = *(f32 *)0x2032D4;
                moveState->phase = 5;
            }
            scaledOffset.x = moveState->amount * info->travelOffset.x;
            scaledOffset.y = moveState->amount * info->travelOffset.y;
            scaledOffset.z = moveState->amount * info->travelOffset.z;
            rotate(&rotatedOffset, &scaledOffset, obj->rotationMatrix);
            obj->pos.x = moveState->restPos.x + rotatedOffset.x;
            obj->pos.y = moveState->restPos.y + rotatedOffset.y;
            obj->pos.z = moveState->restPos.z + rotatedOffset.z;
            break;
        case 2:
            break;
    }
}
