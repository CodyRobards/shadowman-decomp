typedef struct { char pad[0x20C]; f32 f; } Inner;
typedef struct { char pad[0x44]; Inner *p; } S518;
typedef struct { char pad[8]; s16 v; char pad2[0x2A]; } Ent;
extern Ent gLevels[];
extern s32 gInputHeld;
extern s32 gLevelId;
extern S518 gCameraMotion;
extern char gCamera[];
#define D_218820 (*(f32 *)0x218820)
void start_motion(void *, void *, s32, s32, s32, s32);
int get_state_value(int);
void call_effect_channel_handler(s32, s32);
void init_effect_channel(s32, s32);

void func_802CDCFC(void) {
    call_effect_channel_handler(4, -0x2710);
    init_effect_channel(1, 0);
    if (gLevels[gLevelId].v == 0) {
        if ((gInputHeld & 0xA00) == 0x200) {
            gCameraMotion.p->f = D_218820;
            start_motion(gCamera, &gCameraMotion, 0xCB, 10, 0, 1);
        }
    } else if (gInputHeld & 0x200) {
        if (get_state_value(3) != 0) {
            start_motion(gCamera, &gCameraMotion, 0xD1, 10, 0, 1);
            return;
        }
        gCameraMotion.p->f = D_218820;
        start_motion(gCamera, &gCameraMotion, 0xD2, 10, 0, 1);
    }
}

