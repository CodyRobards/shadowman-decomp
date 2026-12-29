typedef struct Ent { u8 pad0[4]; u16 flags; u8 pad1[0x38 - 6]; } Ent;
typedef struct Ctl { s16 sel0; s16 sel1; s16 cur; u8 pad[0x2A]; Ent *ents; } Ctl;

extern Ctl gCameraMotion;
extern char gCamera[];

void start_motion(void *, void *, s32, s32, s32, s32);
void func_802C2CC0(void);
void func_802C2F30(void);
void update_camera_ground_contact(void);
void func_802C3BC0(void);
void func_802C413C(void);
void func_802C45AC(void);
void func_802CC190(void);

#define BAD0 (gCameraMotion.sel0 == -1 || !(gCameraMotion.ents[gCameraMotion.sel0].flags & 2))
#define BAD1 (gCameraMotion.sel1 == -1 || !(gCameraMotion.ents[gCameraMotion.sel1].flags & 2))

void func_802C4418(void) {
    if (BAD0 && BAD1) {
        start_motion(gCamera, &gCameraMotion, 0, 0xA, 0x28, 2);
        return;
    }
    if (BAD0) {
        if (gCameraMotion.cur != 0x60) {
            start_motion(gCamera, &gCameraMotion, 0x60, 0xA, 0x28, 2);
        }
    }
    if (BAD1 && gCameraMotion.cur != 0x5F) {
        start_motion(gCamera, &gCameraMotion, 0x5F, 0xA, 0x28, 2);
    }
    func_802C2CC0();
    func_802C3BC0();
    func_802C2F30();
    func_802C413C();
    update_camera_ground_contact();
    func_802CC190();
}
