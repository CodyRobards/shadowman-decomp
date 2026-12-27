#include "common.h"

typedef struct {
    f32 x, y, z;
} MotionVec;

typedef struct {
    s32 phase;
    MotionVec velocity;
    MotionVec fullVelocity;
    s32 ramp;
    s32 soundId;
    void *sound;
} MotionState;

typedef struct {
    u8 pad00[0x18];
    MotionVec position;
    u8 soundSource[0x48];
    MotionState *motion;
    u8 pad70[0xA];
    s16 trigger;
    s16 reverse;
} MotionActor;

typedef struct {
    u8 pad00[0xC];
    MotionVec velocity;
} MotionSetup;

typedef struct {
    u8 pad00[8];
    MotionActor *actor;
    MotionSetup *setup;
    u8 pad10[4];
    s16 id;
} MotionEvent;

typedef struct {
    s32 id;
    s32 sound;
} MotionSound;

extern MotionSound D_8002DC64[];
extern s32 D_80052768;
extern s32 D_80052774;
extern f32 D_80074BC0;
s32 func_80109318(s16, void *, s32);
void *func_80109918(void *, s32, s16);
void func_80109A1C(void *);
void func_8026E4CC(void *, s32);

void func_8024D44C(MotionEvent *event)
{
    MotionActor *actor = event->actor;
    MotionState *motion = actor->motion;
    MotionSetup *setup = event->setup;
    s32 i;
    f32 x;

    switch (motion->phase) {
    case 0:
        if (actor->reverse) {
            motion->fullVelocity.x = -setup->velocity.x;
            motion->fullVelocity.y = -setup->velocity.y;
            motion->fullVelocity.z = -setup->velocity.z;
        } else {
            motion->fullVelocity = setup->velocity;
        }
        for (i = 0; D_8002DC64[i].id != -1; i++) {
            if (event->id == D_8002DC64[i].id) {
                break;
            }
        }
        motion->soundId = D_8002DC64[i].id != -1 ? D_8002DC64[i].sound : 0;
        motion->sound = NULL;
        if (actor->trigger == 1 || (actor->trigger == 0x7F && event->id == 0x173)) {
            motion->phase = 1;
            actor->trigger = 0;
        } else {
            motion->phase = 3;
            motion->velocity = motion->fullVelocity;
            if (motion->soundId != 0) {
                motion->sound = func_80109918(actor->soundSource, 0x7F, motion->soundId);
            }
        }
        break;
    case 1:
        if (actor->trigger == 1) {
            motion->phase = 2;
            motion->ramp = 0;
            actor->trigger = 0;
            if (event->id == 0x168) {
                if (D_80052768 >= 0x1F) {
                    func_80109318(0x1CB, actor->soundSource, 0);
                }
                func_80109918(actor->soundSource, 0x7F, 0x1CA);
                func_80109918(actor->soundSource, 0x7F, -1);
            }
            if (motion->soundId != 0) {
                motion->sound = func_80109918(actor->soundSource, 0x7F, motion->soundId);
            }
        }
        break;
    case 2:
        for (i = 0; i < D_80052774; i++) {
            if (motion->ramp < 300) {
                motion->ramp++;
            } else {
                motion->phase = 3;
            }
            x = (f32)motion->ramp * 0.0033333334f;
            motion->velocity.x = motion->fullVelocity.x * x;
            motion->velocity.y = motion->fullVelocity.y * x;
            motion->velocity.z = motion->fullVelocity.z * x;
            actor->position.x += motion->velocity.x;
            actor->position.y += motion->velocity.y;
            actor->position.z += motion->velocity.z;
        }
        break;
    case 3:
        actor->position.x += D_80074BC0 * motion->velocity.x;
        actor->position.y += D_80074BC0 * motion->velocity.y;
        actor->position.z += D_80074BC0 * motion->velocity.z;
        if (actor->trigger == 1) {
            motion->phase = 4;
            motion->ramp = 300;
            actor->trigger = 0;
            if (event->id == 0x173) {
                func_8026E4CC(actor, 0x7F);
            }
            if (motion->sound != NULL) {
                func_80109A1C(motion->sound);
            }
        }
        break;
    case 4:
        for (i = 0; i < D_80052774; i++) {
            if (motion->ramp != 0) {
                motion->ramp--;
            } else {
                motion->phase = 1;
            }
            x = (f32)motion->ramp * 0.0033333334f;
            motion->velocity.x = motion->fullVelocity.x * x;
            motion->velocity.y = motion->fullVelocity.y * x;
            motion->velocity.z = motion->fullVelocity.z * x;
            actor->position.x += motion->velocity.x;
            actor->position.y += motion->velocity.y;
            actor->position.z += motion->velocity.z;
        }
        break;
    }

    if (actor->position.x > 360.0f) {
        actor->position.x -= 360.0f;
    } else if (actor->position.x < 0.0f) {
        actor->position.x += 360.0f;
    }
    if (actor->position.y > 360.0f) {
        actor->position.y -= 360.0f;
    } else if (actor->position.y < 0.0f) {
        actor->position.y += 360.0f;
    }
    if (actor->position.z > 360.0f) {
        actor->position.z -= 360.0f;
    } else if (actor->position.z < 0.0f) {
        actor->position.z += 360.0f;
    }
}
