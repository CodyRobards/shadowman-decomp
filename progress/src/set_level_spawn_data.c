extern u8 D_0020E550[];
extern u8 D_0020E560[];
extern u8 D_0020E610[];
extern u8 D_0020E678[];
extern u8 D_0020EAF0[];
extern u8 D_0020EB94[];
extern u8 D_0020F2A0[];
extern u8 D_0020F2CC[];
extern u8 D_0020F4B0[];
extern u8 D_0020F4C4[];
extern u8 D_0020F5A0[];
extern u8 D_0020F5BC[];
extern u8 D_0020F6F0[];
extern u8 D_0020F794[];
extern u8 D_0020FEA0[];
extern u8 D_0020FEBC[];
extern u8 D_0020FFF0[];
extern u8 D_0021003C[];
extern u8 D_00210380[];
extern u8 D_00210390[];
extern u8 D_00210440[];
extern u8 D_002104CC[];
extern u8 D_00210AD0[];
extern u8 D_00210B50[];
extern u8 D_002110D0[];
extern u8 D_00211118[];
extern u8 D_00211430[];
extern u8 D_00211450[];
extern u8 D_002115B0[];
extern u8 D_002115D0[];
extern u8 D_00211730[];
extern u8 D_002117AC[];
extern u8 D_00211D00[];
extern u8 D_00211D0C[];
extern s32 gLevelSpawnCount;
extern u32 gLevelId;
extern u8 *gLevelSpawnRecords;
extern u8 *gLevelSpawnIds;

/**
 * Selects the current level's spawn data by gLevelId: sets the spawn-record array pointer, the
 * parallel id array pointer, and the spawn count (levels 16-19 share the tables of 0-3); unknown
 * levels clear all three.
 */
void set_level_spawn_data(void) {
    switch (gLevelId) {
    case 0:
    case 16:
        gLevelSpawnRecords = D_00210B50;
        gLevelSpawnIds = D_00210AD0;
        gLevelSpawnCount = 0x20;
        break;
    case 1:
    case 17:
        gLevelSpawnRecords = D_002115D0;
        gLevelSpawnIds = D_002115B0;
        gLevelSpawnCount = 8;
        break;
    case 2:
    case 18:
        gLevelSpawnRecords = D_002104CC;
        gLevelSpawnIds = D_00210440;
        gLevelSpawnCount = 0x23;
        break;
    case 3:
    case 19:
        gLevelSpawnRecords = D_002117AC;
        gLevelSpawnIds = D_00211730;
        gLevelSpawnCount = 0x1F;
        break;
    case 4:
        gLevelSpawnRecords = D_0021003C;
        gLevelSpawnIds = D_0020FFF0;
        gLevelSpawnCount = 0x13;
        break;
    case 5:
        gLevelSpawnRecords = D_00211D0C;
        gLevelSpawnIds = D_00211D00;
        gLevelSpawnCount = 3;
        break;
    case 6:
        gLevelSpawnRecords = D_0020FEBC;
        gLevelSpawnIds = D_0020FEA0;
        gLevelSpawnCount = 7;
        break;
    case 7:
        gLevelSpawnRecords = D_0020F5BC;
        gLevelSpawnIds = D_0020F5A0;
        gLevelSpawnCount = 7;
        break;
    case 8:
        gLevelSpawnRecords = D_0020F794;
        gLevelSpawnIds = D_0020F6F0;
        gLevelSpawnCount = 0x29;
        break;
    case 9:
        gLevelSpawnRecords = D_0020E560;
        gLevelSpawnIds = D_0020E550;
        gLevelSpawnCount = 4;
        break;
    case 10:
        gLevelSpawnRecords = D_0020E678;
        gLevelSpawnIds = D_0020E610;
        gLevelSpawnCount = 0x1A;
        break;
    case 11:
        gLevelSpawnRecords = D_0020EB94;
        gLevelSpawnIds = D_0020EAF0;
        gLevelSpawnCount = 0x29;
        break;
    case 12:
        gLevelSpawnRecords = D_00211118;
        gLevelSpawnIds = D_002110D0;
        gLevelSpawnCount = 0x12;
        break;
    case 13:
        gLevelSpawnRecords = D_0020F2CC;
        gLevelSpawnIds = D_0020F2A0;
        gLevelSpawnCount = 0xB;
        break;
    case 14:
        gLevelSpawnRecords = D_00211450;
        gLevelSpawnIds = D_00211430;
        gLevelSpawnCount = 8;
        break;
    case 15:
        gLevelSpawnRecords = D_0020F4C4;
        gLevelSpawnIds = D_0020F4B0;
        gLevelSpawnCount = 5;
        break;
    case 20:
        gLevelSpawnRecords = D_00210390;
        gLevelSpawnIds = D_00210380;
        gLevelSpawnCount = 4;
        break;
    default:
        gLevelSpawnRecords = 0;
        gLevelSpawnIds = 0;
        gLevelSpawnCount = 0;
        break;
    }
}
