typedef struct { f32 x, y, z; } V_5CAA4;
typedef struct { u8 pad0[0x18]; f32 vx, vy, vz; V_5CAA4 pos; u8 pad30[0x41]; u8 unk71; } O_5CAA4;
typedef struct { u8 pad0[2]; u8 flag; u8 id; s16 x, y, z; u8 padA[2]; f32 vy; } S_5CAA4;
typedef struct { u8 pad0[0x24]; V_5CAA4 pos; f32 unk30; } P_5CAA4;
typedef struct { u8 pad0[7]; u8 id; u8 pad8[0x2C]; } T_5CAA4;
void func_802D0850(void *);
s32 flag_is_set(s32);
void func_8026E26C(s32);
u8 func_8025FEA0(s32);
void func_8025BF90(s32);
void func_8025C8FC(void);
void set_active_model(s32, s8, s32);
extern u8 D_20A0B0[];
extern s8 gEffectState;
extern s32 gLevelId;
extern S_5CAA4 D_80075F20;
extern O_5CAA4 gCamera;
extern T_5CAA4 gLevels[];
extern s32 gObjectList;
extern P_5CAA4 *gCurrentLevel;
extern P_5CAA4 *gActiveObject;
extern V_5CAA4 D_80074F70;

void func_8025CAA4(void) {
    func_802D0850(D_20A0B0);
    gLevelId = gEffectState;
    if (flag_is_set(0x20) != 0) {
        switch (gLevelId) {
        case 1:
            gLevelId = 0x11;
            break;
        case 2:
            gLevelId = 0x12;
            break;
        case 3:
            gLevelId = 0x13;
            break;
        case 0:
            gLevelId = 0x10;
            break;
        }
    }
    switch (gLevelId) {
    case 1:
    case 2:
    case 3:
    case 16:
    case 17:
    case 18:
    case 19:
        func_8026E26C(0x11);
        break;
    case 4:
    case 5:
        func_8026E26C(0x10);
        break;
    case 6:
    case 7:
    case 8:
    case 10:
    case 11:
    case 13:
    case 15:
        func_8026E26C(0x12);
        break;
    case 0:
        if (func_8025FEA0(0x10) + func_8025FEA0(0x11) + func_8025FEA0(0x1C) == 3) {
            gLevelId = 0x10;
        }
        break;
    case 20:
        break;
    }
    func_8025BF90(gLevelId);
    if (D_80075F20.flag == 0) {
        P_5CAA4 *p;
        u8 id = gLevels[gLevelId].id;
        gCamera.unk71 = id;
        set_active_model(gObjectList, id, 1);
        p = gCurrentLevel;
        gCamera.pos.x = p->pos.x;
        gCamera.pos.y = p->pos.y;
        gCamera.pos.z = p->pos.z;
        gCamera.vy = p->unk30;
        gCamera.vx = gCamera.vz = 0.0f;
    } else {
        gCamera.unk71 = D_80075F20.id;
        set_active_model(gObjectList, D_80075F20.id, 1);
        gCamera.pos.x = D_80075F20.x + gActiveObject->pos.x;
        gCamera.pos.y = D_80075F20.y + gActiveObject->pos.y;
        gCamera.pos.z = D_80075F20.z + gActiveObject->pos.z;
        gCamera.vy = D_80075F20.vy;
        gCamera.vx = gCamera.vz = 0.0f;
    }
    func_8025C8FC();
    D_80074F70.x = gCamera.pos.x;
    D_80074F70.y = gCamera.pos.y;
    D_80074F70.z = gCamera.pos.z;
}
