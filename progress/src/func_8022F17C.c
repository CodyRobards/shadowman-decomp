typedef struct { u8 pad[0x28]; u8 *rows; u8 pad2[0xE]; u16 count; } Obj8022F17C;
typedef struct { u8 pad[0x64]; Obj8022F17C *obj; u8 pad2[0x18]; s32 buf; } S80075568;
typedef struct { u8 pad[0x30]; u32 flags; } S80075F20;
extern u8 gGameMode;
extern u8 D_8007BD98;
extern s32 gLevelId;
extern s32 D_8004563C;
extern s32 D_8002D250;
extern s32 gCameraEventFlags;
extern s32 D_8004AE38;
extern s32 D_80075560[];
extern S80075568 gCamera;
extern S80075F20 gEntryTotals;
void func_8023B8B8(void *, s32, s32, void *, void *, s32);
s32 alloc_zeroed_memory(s32);
void func_8022C730(s32, s32, s32);
u8 *memcpy(u8 *, u8 *, s32);
void func_802BFBB0(void *, f32);
void func_802BFAE8(f32);

void func_8022F17C(u8 arg0)
{
  s32 n;
  s32 n2;
  s32 idx;
  if (gGameMode != 5) {
    switch (gLevelId) {
    case 9:
    case 12:
    case 14:
      break;
    default:
      switch (arg0) {
      case 0:
      case 1:
        if (D_8004563C < 2 && D_8002D250 == 0) {
          D_8002D250 = 1;
          if (D_8007BD98 == 0) {
            n = 0x84; idx = 0x17; n2 = 0x85;
          } else {
            n = 0x86; idx = 0x18; n2 = 0x87;
            switch (gCameraEventFlags) {
            case 1: idx = 0x19; break;
            case 3: idx = 0x1A; break;
            case 7: idx = 0x1B; break;
            case 8: idx = 0x1C; break;
            case 9: idx = 0x1D; break;
            case 11: idx = 0x1E; break;
            case 15: idx = 0x1F; break;
            }
          }
          func_8023B8B8(&D_8004AE38, n, n2, &gCamera.obj, D_80075560, 0x8202);
          gCamera.buf = alloc_zeroed_memory(0x4000);
          func_8022C730(idx, gCamera.buf, 1);
          D_80075560[1] = alloc_zeroed_memory(gCamera.obj->count << 3);
          memcpy((u8 *)D_80075560[1], gCamera.obj->rows, gCamera.obj->count << 3);
          if (gEntryTotals.flags & 4) {
            func_802BFBB0(gCamera.obj, 0.5f);
          }
          if (gEntryTotals.flags & 0x400) {
            func_802BFAE8(2.0f);
          }
        }
        break;
      }
      break;
    }
  }
}

