s32 play_sound_at(void *, s32, s32);
s32 play_sound(s32, s32 *, s32, void *);
s32 stop_sound(void);
extern s32 gCameraPos;

typedef struct { f32 x, y, z; } Vec3f;

/* Movement state hanging off the actor at +0x6C. */
typedef struct {
    s32 state;            /* 0 = init, 1 = waiting for trigger, 2 = moving */
    Vec3f savedPosition;  /* actor position captured in state 0 */
    Vec3f currentPosition;
    s32 counter;          /* step counter, 0..400 */
    s32 direction;        /* 0 = decreasing counter, 1 = increasing */
    s32 soundHandle;
} SlideState;

typedef struct {
    u8 pad_0[0x24];
    Vec3f position;
    u8 pad_30[0x3C];
    SlideState *slide;
    u8 pad_70[0xA];
    s16 triggerFlag;      /* set to 1 externally to start a slide */
} SlidingActor;

typedef struct {
    u8 pad_0[8];
    SlidingActor *actor;
} SlideObject;

/* Slides the actor along X: counter steps of 0x47B/400 (400 steps total)
 * from the saved position, playing sound 0x1BD while moving. State 1 waits
 * for triggerFlag, toggles direction, and starts the slide (state 2). */
void update_sliding_actor(SlideObject *object) {
    s32 counter;
    s32 counterUp;
    s32 toggled;
    s32 counterStart;
    SlidingActor *actor;
    SlideState *slide;
    u8 *temp;
    s32 *temp2;

    actor = object->actor;
    slide = actor->slide;
    slide->currentPosition = actor->position;
    switch (slide->state) {
    case 0:
        slide->savedPosition = actor->position;
        slide->direction = 0;
        slide->state = 1;
        return;
    case 1:
        counterStart = 0;
        if (actor->triggerFlag == 1) {
            toggled = slide->direction ^ 1;
            slide->direction = toggled;
            if (toggled == 0) {
                counterStart = 0x190;
            }
            slide->counter = counterStart;
            slide->state = 2;
            actor->triggerFlag = 0;
            play_sound(-1, &gCameraPos, 0, actor);
            slide->soundHandle = play_sound_at(&actor->position, 0x7F, 0x1BD);
        }
        return;
    case 2:
        if (slide->direction == 0) {
            counter = slide->counter;
            counter = counter - 1;
            slide->counter = counter;
            actor->position.x = slide->savedPosition.x + (f32) ((counter * 0x47B) / 400);
            if (slide->counter != 0) {
                return;
            }
            slide->state = 1;
            counter = slide->soundHandle;
            if (counter != 0) {
                stop_sound();
                slide->soundHandle = 0;
            }
        } else {
            counterUp = slide->counter;
            counterUp = counterUp + 1;
            slide->counter = counterUp;
            actor->position.x = slide->savedPosition.x + (f32) ((counterUp * 0x47B) / 400);
            if (slide->counter == 0x190) {
                slide->state = 1;
                counter = slide->soundHandle;
                if (counter != 0) {
                    stop_sound();
                    slide->soundHandle = 0;
                }
            }
        }
        break;
    }
}
