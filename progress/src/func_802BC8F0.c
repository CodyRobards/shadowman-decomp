s8 *setMem();
void update_aim_entry();
typedef struct { u8 pad0[4]; u16 flags; u8 pad6[0x32]; } Ent802BC8F0;
typedef struct { s16 ids[2]; u16 level; u8 pad6[0x2A]; Ent802BC8F0 *ents; } S80075518;
extern S80075518 gCameraMotion;
extern char D_80075580[];
extern s32 gUnderwater;
extern s32 gAimTargets[];

void func_802BC8F0(s32 arg0) {
    char sp20[0x10];
    s32 var_a0;

    setMem(sp20, 0, 0xC);
    var_a0 = 0xA;
    if (arg0 == 0) {
        var_a0 = 6;
    }
    if ((u16)(gCameraMotion.level - 0x72) < 4 || (s16)gCameraMotion.level == 0x28 || gCameraMotion.ids[arg0] == -1 || !(gCameraMotion.ents[gCameraMotion.ids[arg0]].flags & 8)) {
        update_aim_entry(var_a0, 0, &gCameraMotion, 0, D_80075580, D_80075580 + 0xC, 0);
    } else if (gAimTargets[arg0] == 0 || gUnderwater != 0) {
        update_aim_entry(var_a0, 1, &gCameraMotion, 0, D_80075580, D_80075580 + 0xC, 0);
    } else {
        update_aim_entry(var_a0, 1, &gCameraMotion, gAimTargets[arg0], D_80075580, D_80075580 + 0xC, 0);
    }
}

