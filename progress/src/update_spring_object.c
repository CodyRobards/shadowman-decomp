typedef struct ObjectListNode { struct ObjectListNode *next; struct OscillatingObject *unk4; struct OscillatingObject *linkedObj; u8 padC[8]; s16 type; } ObjectListNode;
typedef struct { s32 state; ObjectListNode *target; f32 startAngle; s32 unkC; f32 vel; } SpringState;
typedef struct OscillatingObject { u8 pad0[0x18]; f32 angle; u8 pad1C[8]; f32 position[4]; f32 matrix[14]; SpringState *spring; u8 pad70; s8 listIndex; u8 pad72[8]; s16 triggered; } OscillatingObject;
typedef struct { u8 pad0[8]; OscillatingObject *obj; } ObjectHolder;
typedef struct { ObjectListNode *first; } ObjectListHead;
extern ObjectListHead **gObjectListHeads;
extern s32 gFrameCounters[];
void play_sound(s32, void *, s32);
void build_matrix(void *, void *, void *);
s32 set_flag(s32);
s32 flag_is_set(s32);

/**
 * Spring-driven puzzle object (a rotating mechanism animated by a damped
 * spring on its angle). State 0 finds the linked type-0x216 target node in
 * its object list (or, if flag 0x9A is already set, snaps straight to the
 * settled state 4); state 1 waits for this object to be triggered, then
 * releases the spring (state 2, with a sound). State 2 integrates the spring
 * in substeps and, when the angle crosses its threshold, triggers the linked
 * object, sets flag 0x9A and rebounds into the damped settle (state 3),
 * which zeroes the angle once both angle and velocity are near zero.
 */
void update_spring_object(ObjectHolder *holder) {
    OscillatingObject *obj = holder->obj;
    SpringState *spring = obj->spring;
    ObjectListNode *node;
    s32 substeps;

    switch (spring->state) {
    case 0:
        node = gObjectListHeads[obj->listIndex]->first;
        while (node != 0 && spring->target == 0) {
            if (node->type == 0x216) {
                spring->target = node;
            }
            node = node->next;
        }
        if (spring->target != 0) {
            spring->state = 1;
            spring->startAngle = obj->angle;
            if (flag_is_set(0x9A) != 0) {
                obj->angle = 0.0f;
                spring->state = 4;
                build_matrix(&obj->angle, obj->matrix, obj->position);
            }
        }
        break;
    case 1:
        if (obj->triggered == 1) {
            spring->state = 2;
            spring->vel = 0.0f;
            play_sound(0x1CC, obj->position, 0);
        }
        break;
    case 2:
        substeps = gFrameCounters[1];
        if (substeps != 0) {
            f32 stiffness = *(f32 *)0x203854;
            f32 threshold = *(f32 *)0x203858;
            f32 bounce = *(f32 *)0x20385C;
            for (; substeps != 0; substeps--) {
                f32 oldAngle;
                spring->vel += -obj->angle * stiffness;
                oldAngle = obj->angle;
                obj->angle = oldAngle + spring->vel;
                if (oldAngle < threshold && threshold <= obj->angle) {
                    spring->target->linkedObj->triggered = 1;
                    spring->state = 3;
                    spring->vel = -(spring->vel * bounce);
                    set_flag(0x9A);
                }
            }
        }
        build_matrix(&obj->angle, obj->matrix, obj->position);
        break;
    case 3:
        substeps = gFrameCounters[1];
        if (substeps != 0) {
            f32 stiffness = *(f32 *)0x203860;
            f32 damping = *(f32 *)0x203864;
            f64 settleAngle = *(f64 *)0x203868;
            f64 settleVel = *(f64 *)0x203870;
            do {
                spring->vel = (spring->vel + -obj->angle * stiffness) * damping;
                obj->angle += spring->vel;
                if (__builtin_fabs(obj->angle) < settleAngle && __builtin_fabs(spring->vel) < settleVel) {
                    obj->angle = 0.0f;
                    spring->state = 4;
                }
            } while (--substeps != 0);
        }
        build_matrix(&obj->angle, obj->matrix, obj->position);
        break;
    }
}
