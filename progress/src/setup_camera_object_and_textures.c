typedef struct { u8 pad[0x28]; u8 *rows; u8 pad2[0xE]; u16 count; } Obj8022F17C;
typedef struct { u8 pad[0x64]; Obj8022F17C *obj; u8 pad2[0x18]; void *buf; } S80075568;
typedef struct { u8 pad[0x30]; u32 flags; } S80075F20;
extern u8 gGameMode;
extern u8 gCameraLevelKind;
extern s32 gLevelId;
extern s32 gCameraViewIndex;
extern s32 gCameraObjectLoaded;
extern s32 gCameraEventFlags;
extern s32 gCameraArchive;
extern void *gCameraAuxBuffer[];
extern S80075568 gCamera;
extern S80075F20 gEntryTotals;
void load_model_from_archive(void *, s32, s32, void *, void *, s32);
void *alloc_zeroed_memory(s32);
void load_texture_bank(s32, void *, s32);
#ifndef PORT
u8 *memcpy(u8 *, u8 *, s32);
#endif
void scale_model_rows(void *, f32);
void scale_model_row_range(f32);

/**
 * One-time setup of the camera object: loads its model and auxiliary record from an archive, allocates
 * a 16 KB texture buffer and loads a texture bank into it (bank chosen by camera-event flags), copies
 * the object's row table, and optionally scales its row coordinates when entry flags request it.
 * Skipped in game mode 5, on levels 9/12/14, for request kinds other than 0/1, and once already done.
 */
void setup_camera_object_and_textures(u8 requestKind)
{
  s32 modelId;
  s32 auxId;
  s32 textureBank;
  if (gGameMode != 5) {
    switch (gLevelId) {
    case 9:
    case 12:
    case 14:
      break;
    default:
      switch (requestKind) {
      case 0:
      case 1:
        if (gCameraViewIndex < 2 && gCameraObjectLoaded == 0) {
          gCameraObjectLoaded = 1;
          if (gCameraLevelKind == 0) {
            modelId = 0x84; textureBank = 0x17; auxId = 0x85;
          } else {
            modelId = 0x86; textureBank = 0x18; auxId = 0x87;
            switch (gCameraEventFlags) {
            case 1: textureBank = 0x19; break;
            case 3: textureBank = 0x1A; break;
            case 7: textureBank = 0x1B; break;
            case 8: textureBank = 0x1C; break;
            case 9: textureBank = 0x1D; break;
            case 11: textureBank = 0x1E; break;
            case 15: textureBank = 0x1F; break;
            }
          }
          load_model_from_archive(&gCameraArchive, modelId, auxId, &gCamera.obj, gCameraAuxBuffer, 0x8202);
          gCamera.buf = alloc_zeroed_memory(0x4000);
          load_texture_bank(textureBank, gCamera.buf, 1);
          gCameraAuxBuffer[1] = alloc_zeroed_memory(gCamera.obj->count << 3);
          memcpy((u8 *)gCameraAuxBuffer[1], gCamera.obj->rows, gCamera.obj->count << 3);
          if (gEntryTotals.flags & 4) {
            scale_model_rows(gCamera.obj, 0.5f);
          }
          if (gEntryTotals.flags & 0x400) {
            scale_model_row_range(2.0f);
          }
        }
        break;
      }
      break;
    }
  }
}
