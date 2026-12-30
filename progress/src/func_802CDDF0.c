typedef struct { char pad[8]; s16 v; char pad2[0x34-0xA]; } E;
typedef struct { char pad[0x44]; char *p44; } S;
typedef struct { char pad[0x14C]; f32 f; } T;
extern E gLevels[];
extern s32 gInputHeld;
extern s32 gLevelId;
extern char gCameraMotion[];
extern char gCamera[];
#define D_218824 (*(f32 *)0x218824)
void call_effect_channel_handler(s32, s32);
s32 get_state_value(s32);
void init_effect_channel(s32, s32);
void start_motion(char *, char *, s32, s32, s32, s32);

void func_802CDDF0(void) {
    call_effect_channel_handler(4, -0x2710);
    init_effect_channel(0, 0);
    if (gLevels[gLevelId].v == 0) {
        if ((gInputHeld & 0x900) == 0x100) {
            ((T *)((S *)gCameraMotion)->p44)->f = D_218824;
            start_motion(gCamera, gCameraMotion, 0xD7, 0xA, 0, 0);
        }
    } else if (gInputHeld & 0x100) {
        if (get_state_value(3) != 0) {
            start_motion(gCamera, gCameraMotion, 0xDD, 0xA, 0, 0);
            return;
        }
        ((T *)((S *)gCameraMotion)->p44)->f = D_218824;
        start_motion(gCamera, gCameraMotion, 0xDE, 0xA, 0, 0);
    }
}

