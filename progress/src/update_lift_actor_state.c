typedef struct { f32 x, y, z; } Vec3F;
typedef struct { u8 p0[0xC]; s16 gridX, gridY, gridZ; u16 halfSpan; } LiftInfo;
typedef struct { u8 p0[8]; s32 count; } LiftAnim;
typedef struct { s32 animFrame; u8 p4[8]; s32 mode; LiftAnim *anim; } LiftChild;
typedef struct { s32 state; Vec3F triggerPos; Vec3F bottomPos; Vec3F topPos; s32 lowerSpeed; s32 raiseSpeed; } LiftState;
typedef struct { u8 p0[0x24]; Vec3F nodePos; u8 p30[4]; u8 unk34[0x24]; Vec3F triggerOffset; LiftInfo *info; LiftChild *child; LiftState *state; u8 p70[0xA]; s16 startFlag; } LiftObj;
typedef struct { u8 p0[8]; LiftObj *obj; } LiftArg;
void send_nearby_actors_to_node(LiftObj *, f32);
void transform_vector(f32, f32, f32, Vec3F *, void *);
f32 distance_between_points(void *, Vec3F *);
extern char gCameraPos[];

/**
 * Lift/piston actor state machine (states 0-6). State 0 computes the
 * trigger position from the grid point (lowered by halfSpan) plus the
 * per-object offset, records the bottom (nodePos.y - 2*halfSpan) and top
 * positions and the travel speeds. State 1 waits for startFlag, state 2
 * waits for the child animation to finish, state 3 waits until the camera
 * comes within the ROM constant at 0x2033F8 of the trigger point. State 4
 * then lowers nodePos.y toward the bottom; state 5 waits until the camera
 * is beyond the constant at 0x2033FC; state 6 raises nodePos.y back up
 * (falling back to state 4 if the camera comes within the constant at
 * 0x203400 again). While moving (states 4-6) nearby actors are sent to
 * the node's position. The scale factors/speeds and radii in states 0/3/5/6
 * are float constants at fixed ROM addresses with no symbol in the project,
 * so they are read through absolute-address casts as in the original.
 */
void update_lift_actor_state(LiftArg *arg) {
    LiftObj *obj = arg->obj;
    LiftState *s = obj->state;
    LiftChild *child;

    if (s->state >= 4 && s->state <= 6) {
        send_nearby_actors_to_node(obj, 40000.0f);
    }
    switch ((u32)s->state) {
    case 0:
        transform_vector(obj->info->gridX, obj->info->gridY - obj->info->halfSpan, obj->info->gridZ, &s->triggerPos, obj->unk34);
        s->triggerPos.x += obj->triggerOffset.x;
        s->triggerPos.y += obj->triggerOffset.y;
        s->triggerPos.z += obj->triggerOffset.z;
        s->bottomPos = obj->nodePos;
        s->topPos = obj->nodePos;
        s->bottomPos.y -= obj->info->halfSpan << 1;
        s->lowerSpeed = (s->topPos.y - s->bottomPos.y) * *(f32 *)0x2033F4;
        s->raiseSpeed = (s->topPos.y - s->bottomPos.y) * *(f32 *)0x2033F4;
        s->state = 1;
        break;
    case 1:
        if (obj->startFlag == 1) {
            s->state = 2;
        }
        break;
    case 2:
        child = obj->child;
        if (child != 0) {
            if (child->animFrame == 0) {
                child->mode = 2;
            } else if (child->animFrame >= child->anim->count - 1) {
                s->state = 3;
            }
        } else {
            s->state = 3;
        }
        break;
    case 3:
        if (distance_between_points(gCameraPos, &s->triggerPos) < *(f32 *)0x2033F8) {
            s->state = 4;
        }
        break;
    case 4:
        obj->nodePos.y -= s->lowerSpeed * gFrameDelta;
        if (obj->nodePos.y <= s->bottomPos.y) {
            obj->nodePos.y = s->bottomPos.y;
            s->state = 5;
        }
        break;
    case 5:
        if (distance_between_points(gCameraPos, &s->triggerPos) > *(f32 *)0x2033FC) {
            s->state = 6;
        }
        break;
    case 6:
        if (distance_between_points(gCameraPos, &s->triggerPos) > *(f32 *)0x203400) {
            obj->nodePos.y += s->raiseSpeed * gFrameDelta;
            if (s->topPos.y <= obj->nodePos.y) {
                obj->nodePos.y = s->topPos.y;
                s->state = 3;
            }
        } else {
            s->state = 4;
        }
        break;
    }
}
