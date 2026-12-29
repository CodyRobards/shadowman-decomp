s32 func_80104980(s32, s32, s32 *, s32 *);
s32 stop_sound(s32);
s32 waitPiDmaDone();
s32 func_80225570();
s32 func_8022B090();
s32 func_8022B588(s32 *);
s32 func_8022EFF4(s32 *, s32, s32);
void set_menu_entry_count(s32, s32);
s32 func_8025FDC4();
s32 func_8025FEA0(s32);
s32 func_8025FEE8(s32);
s32 func_802601F4(s32);
s32 func_80266BA4(s32, s32, s32 *);
s32 get_state_value(s32);
s32 flag_is_set(s32);
extern s32 D_109620;
extern u8 gLevels[];
extern s32 D_25DF9C;
extern s32 menuAssetBase;
extern s8 D_8002C1BC;
extern s32 gActorSlots;
extern s32 D_8002E0A0;
extern u8 D_80030630[];
extern s8 menuEntry0Alt;
extern s32 gEmitterSounds;
extern s32 D_8004AE08;
extern s32 D_8004AE18;
extern s8 D_8004DF42;
extern s32 *D_80052778;
extern s32 gLevelId;
extern s32 D_80074C20;
extern u8 D_80074C32;
extern s8 D_80074C33;
extern s8 D_80074C3A[2];
extern s32 D_80074C40;
extern s8 D_80074C48[3];
extern s32 D_80075500;
extern s32 gCameraEffectSounds;
extern s32 D_80075F4C;
extern s32 gSaveMenuState;
typedef struct { u8 pad[8]; s16 value; u8 rest[0x2A]; } Entry;
typedef struct { s16 id; u8 pad; u8 flags; u8 rest[0x1C]; } Rec;
void init_menu_screen(void)
{
    Rec *r;
    s32 *d;
    s32 i;
    u8 v;
    D_80074C40 = 0;
    func_80266BA4(D_8002E0A0, 0x10, &D_109620);
    waitPiDmaDone();
    D_8004DF42 = 0;
    func_8022B588(&gSaveMenuState);
    func_8022B090();
    if (D_80075F4C != 0) {
        D_80030630[0x63] |= 8;
    } else {
        D_80030630[0x63] &= 0xF7;
    }
    if (*(s32 *)((char *)&gEmitterSounds + 0) != 0) {
        stop_sound(*(s32 *)((char *)&gEmitterSounds + 0));
        *(s32 *)((char *)&gEmitterSounds + 0) = 0;
    }
    if (*(s32 *)((char *)&gEmitterSounds + 4) != 0) {
        stop_sound(*(s32 *)((char *)&gEmitterSounds + 4));
        *(s32 *)((char *)&gEmitterSounds + 4) = 0;
    }
    if (*(s32 *)((char *)&gCameraEffectSounds + 0) != 0) {
        stop_sound(*(s32 *)((char *)&gCameraEffectSounds + 0));
        *(s32 *)((char *)&gCameraEffectSounds + 0) = 0;
    }
    if (*(s32 *)((char *)&gCameraEffectSounds + 4) != 0) {
        stop_sound(*(s32 *)((char *)&gCameraEffectSounds + 4));
        *(s32 *)((char *)&gCameraEffectSounds + 4) = 0;
    }
    if (*(s32 *)((char *)&D_80075500 + 0) != 0) {
        stop_sound(*(s32 *)((char *)&D_80075500 + 0));
        *(s32 *)((char *)&D_80075500 + 0) = 0;
    }
    if (*(s32 *)((char *)&D_80075500 + 4) != 0) {
        stop_sound(*(s32 *)((char *)&D_80075500 + 4));
        *(s32 *)((char *)&D_80075500 + 4) = 0;
    }
    if (flag_is_set(0x20) != 0) {
        menuEntry0Alt = 1;
    } else {
        menuEntry0Alt = 0;
    }
    D_8002C1BC = 1;
    D_80052778 = &D_25DF9C;
    func_80225570();
    D_80074C20 = func_8022EFF4(&D_8004AE08, 1, menuAssetBase + 0x12E00);
    func_80104980(0x4B, menuAssetBase, &D_8004AE08, &D_8004AE18);
    func_8025FDC4();
    {
        Entry *e = (Entry *)gLevels;
        if (e[gLevelId].value == 0) {
            D_80074C32 = 1;
        } else {
            D_80074C32 = 2;
        }
    }
    if (((u32)(gLevelId - 4)) >= 0xC) {
        D_80074C32 |= 4;
    }
    if (get_state_value(8) != 0) {
        func_8025FEE8(5);
    } else if (func_8025FEA0(5) & 0xFF) {
        func_802601F4(5);
    }
    set_menu_entry_count(5, get_state_value(8));
    set_menu_entry_count(0x1E, get_state_value(7));
    set_menu_entry_count(0x1A, get_state_value(6));
    set_menu_entry_count(0xC, get_state_value(9));
    set_menu_entry_count(0xD, get_state_value(9));
    set_menu_entry_count(0x17, D_80074C48[1]);
    set_menu_entry_count(0x14, D_80074C48[0]);
    set_menu_entry_count(1, D_80074C48[2]);
    i = 0;
    r = (Rec *)D_80030630;
    d = &gActorSlots;
    D_80074C3A[1] = -1;
    D_80074C3A[0] = -1;
    D_80074C33 = 0;
    do {
        v = r[i].flags;
        if (v & 0x30) {
            r[i].flags = (v & 0xCF) | 8;
        }
        if (r[i].id == d[1] && D_80074C3A[0] == -1) {
            D_80074C3A[0] = i;
            r[i].flags = (r[i].flags & 0xF7) | 0x10;
        } else if (r[i].id == d[5] && D_80074C3A[1] == -1) {
            D_80074C3A[1] = i;
            r[i].flags = (r[i].flags & 0xF7) | 0x20;
        }
        i++;
    } while (i < 0x1E);
}

