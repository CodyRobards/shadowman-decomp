extern s32 gInputPressed;
extern u8 gCameraMotion[];
extern u8 gCameraPos[];
void init_effect_channel(s32, s32);
void func_8026D244(void);
void play_indexed_sound(void *, s32);
void start_motion(void *, void *, s32, s32, s32, s32);

typedef struct { u8 pad[4]; u16 flags; u8 pad2[0x32]; } Ent;
typedef struct { u8 pad[4]; s16 idx; u8 pad2[0x2A]; Ent *ents; } Obj;

void func_802CE2D0(void) {
    init_effect_channel(0, 0);
    if (gInputPressed & 0x100) {
        init_effect_channel(0, 1);
        func_8026D244();
        play_indexed_sound(gCameraPos, 4);
        if (((Obj *)gCameraMotion)->ents[((Obj *)gCameraMotion)->idx].flags & 4) {
            start_motion(gCameraPos - 0x24, gCameraMotion, 0xC6, 0xA, 0, 0);
        } else {
            start_motion(gCameraPos - 0x24, gCameraMotion, 0xFD, 0xA, 0, 0);
        }
    }
}

