s32 func_8010EE1C(void *, void *, void *);
void add_camera_shake(f32, s32, s32, s32);
typedef struct { u8 pad[0x24]; u8 unk_24; u8 pad2[0x47]; } Ent;
extern Ent gWeaponInfo[];
extern s32 gBody;
extern u8 *gActor;
extern u8 *gCurrentScriptActor;

void func_80287608(void) {
    s32 v;
    if (gCurrentScriptActor[0x66] == 0) {
        v = func_8010EE1C(gCurrentScriptActor + 0x164, gCurrentScriptActor + 0x158, gCurrentScriptActor + 0x140);
        if (v > 0) {
        add_camera_shake((f32)(gWeaponInfo[gActor[0x40]].unk_24 * 0x64), gBody + 0x24, 7, v + 0x16);
            gCurrentScriptActor[0x66] = 1;
        } else {
            v = func_8010EE1C(gCurrentScriptActor + 0x140, gCurrentScriptActor + 0x14C, gCurrentScriptActor + 0x164);
            if (v <= 0) return;
        add_camera_shake((f32)(gWeaponInfo[gActor[0x40]].unk_24 * 0x64), gBody + 0x24, 7, v + 0x16);
            gCurrentScriptActor[0x66] = 1;
        }
    }
}
