typedef struct { s32 x, y, z; } V3_8025C8FC;
typedef struct { u8 pad0[0x24]; V3_8025C8FC unk24; u8 pad30[0x41]; u8 unk71; } S_80075568_t;
extern S_80075568_t gCamera;
extern V3_8025C8FC D_800305C4[];
extern u8 D_800305F4[];
extern s32 gActiveModelId;
extern s32 gObjectList;
extern s32 gLevelId;
extern s8 gSceneObjectId;
extern s8 gAreaId;
s32 set_active_model();

void func_8025C8FC(void) {
    switch (gLevelId) {
    case 6:
        if (gAreaId == 1) {
            gCamera.unk24 = D_800305C4[0];
            gCamera.unk71 = D_800305F4[0];
        }
        break;
    case 7:
        if (gAreaId == 1) {
            gCamera.unk24 = D_800305C4[1];
            gCamera.unk71 = D_800305F4[1];
        }
        break;
    case 8:
        if (gAreaId == 1) {
            gCamera.unk24 = D_800305C4[2];
            gCamera.unk71 = D_800305F4[2];
        }
        break;
    case 10:
        if (gAreaId == 1) {
            gCamera.unk24 = D_800305C4[3];
            gCamera.unk71 = D_800305F4[3];
        }
        break;
    }
    gActiveModelId = gSceneObjectId;
    set_active_model(gObjectList, gSceneObjectId, 1);
}

