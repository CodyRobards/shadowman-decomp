typedef struct {
    s16 type;
    f32 x0, x1;
    f32 pad;
    f32 y;
    f32 z0, z1;
} Box258170;
typedef struct {
    u8 pad0[0xC];
    Box258170 *boxes;
    u8 pad10[0x12];
    s16 numBoxes;
} Room258170;
typedef struct {
    s32 state;
    f32 startY;
    f32 boxY;
    Box258170 *box;
    f32 offset;
    f32 speed;
} Lift258170;
typedef struct {
    u8 pad0[0x28];
    f32 y;
    u8 pad2C[0x40];
    Lift258170 *lift;
    u8 pad70;
    s8 room;
    u8 pad72[8];
    s16 timer;
} Actor258170;
typedef struct {
    u8 pad0[0x10];
    f32 height;
} Target258170;
typedef struct {
    u8 pad0[8];
    Actor258170 *actor;
    Target258170 *target;
    u8 pad10[4];
    s16 id;
} Event258170;
extern s32 gFrameTicks;
extern Room258170 *gCurrentLevel;
extern s32 gObjectList;
s32 set_active_model(s32, s32, s32);
void register_actor_spawn(Actor258170 *, s32);

/**
 * Event-driven lift actor update. State 0 finds the room's large box (over 1000 wide/deep) while
 * temporarily activating the actor's room model, records its height (raised by 196 for event 0x15E)
 * and either snaps to the target height or waits. State 1 registers the actor's spawn point once its
 * timer fires. State 2 eases the actor and its box toward the target height over successive frame
 * ticks.
 */
void update_lift_actor(Event258170 *event) {
    Actor258170 *actor = event->actor;
    Target258170 *target = event->target;
    Lift258170 *lift = actor->lift;

    s32 boxIndex;

    switch (lift->state) {
    case 0: {
        Room258170 *savedLevel;
        Box258170 *box;
        lift->state = 1;
        lift->startY = actor->y;
        savedLevel = gCurrentLevel;
        if (set_active_model(gObjectList, actor->room, 0) != 0) {
box = gCurrentLevel->boxes; boxIndex = 0; if (gCurrentLevel->numBoxes > 0) do { if ((*box).type == 2) {
 f32 dx = (*box).x1 - (*box).x0; f32 dz = (*box).z1 - (*box).z0;
 if (dx > 1000.0f && dz > 1000.0f) { lift->box = &(*box); } }box++; boxIndex++; } while (boxIndex < gCurrentLevel->numBoxes);
            gCurrentLevel = savedLevel;
            if (event->id == 0x15E) {
                lift->box->y = actor->y + 196.0f;
            }
            lift->boxY = lift->box->y;
            if (actor->timer == 0x7F) {
                lift->offset = target->height;
                actor->y = lift->startY + lift->offset;
                lift->box->y = lift->boxY + lift->offset;
                lift->state = 3;
            } else {
                actor->timer = 0;
            }
        }
        break;
    }
    case 1:
        if (actor->timer == 1) {
            register_actor_spawn(actor, 0x7F);
            lift->offset = 0.0f;
            lift->speed = 0.0f;
            lift->state = 2;
        }
        break;
    case 2: {
        for (boxIndex = gFrameTicks; boxIndex != 0; boxIndex--) {
            f32 heightDiff;
            if (lift->state == 3) {
                break;
            }
            heightDiff = target->height - lift->offset;
            if (fabsf(heightDiff) > 2.0f) {
                heightDiff *= 0.015625f;
                if (heightDiff < 0.0f) {
                    if (heightDiff < -5.0f) {
                        heightDiff = -5.0f;
                    }
                    if (heightDiff < lift->speed) {
                        lift->speed -= 0.02f;
                    } else {
                        lift->speed = heightDiff;
                    }
                } else {
                    if (heightDiff > 5.0f) {
                        heightDiff = 5.0f;
                    }
                    if (heightDiff > lift->speed) {
                        lift->speed += 0.02f;
                    } else {
                        lift->speed = heightDiff;
                    }
                }
                lift->offset += lift->speed;
            } else {
                lift->offset = target->height;
                lift->state = 3;
            }
        }
        actor->y = lift->startY + lift->offset;
        lift->box->y = lift->boxY + lift->offset;
        break;
    }
    }
}
