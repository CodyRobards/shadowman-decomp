typedef struct 
{
  u8 type;
  u8 pad1[3];
  s16 x;
  s16 y;
  s16 depth;
  s16 w;
  s16 h;
  u8 unkE;
  u8 unkF;
  u8 unk10;
  u8 unk11;
  u8 pad12[6];
} SpriteEntry;
typedef struct 
{
  u8 pad00[0xCC];
  f32 scaleX;
  f32 scaleXAlt;
  f32 scaleY;
  u8 padD8[8];
  f32 offX;
  f32 offY;
} SpriteCam;
extern SpriteCam *gView;
extern f32 D_80058E20[4][4];
extern s32 gDisplayEntryCount;
extern s32 D_80058E0C;
extern s16 gScreenHeightTimes4;
extern s16 gScreenWidthTimes4;
extern SpriteEntry gDisplayEntries[];
void register_display_node(u32 *);
/* Projects a world point through the view matrix and, if the on-screen sprite is big enough and on screen, appends a sprite-list entry (and patches the caller's display word). */
void spawn_sprite(f32 x, f32 y, f32 z, f32 sizeX, f32 sizeY, f32 scale, u8 fieldE, u8 fieldF, u8 field10, u8 enabled, u32 *spriteWord)
{
    s32 *__base_D_80058E08;
  SpriteCam *cam = gView;
  f32 viewZ;
  f32 viewW;
  f32 inv;
  f32 depthZ;
  f32 clipX;
  f32 clipY;
  s32 screenX;
  s32 screenY;
  s16 w;
  s16 h;
  s16 left;
  s16 top;
  s16 depth;
  SpriteEntry *entry;
  if (!enabled)
  {
    return;
  }
  __base_D_80058E08 = &gDisplayEntryCount;
  if ((*__base_D_80058E08) >= 0x180)
  {
    return;
  }
  viewZ = (((D_80058E20[0][2] * x) + (D_80058E20[1][2] * y)) + (D_80058E20[2][2] * z)) + D_80058E20[3][2];
  if (viewZ <= (*((f32 *) 0x200070)))
  {
    return;
  }
  viewW = (((((D_80058E20[0][3] * x) + (D_80058E20[1][3] * y)) + (D_80058E20[2][3] * z)))) + ((D_80058E20[3][3]));
  if (viewW == 0.0f)
  {
    return;
  }
  depthZ = viewZ / viewW;
  clipX = (((D_80058E20[0][0] * x) + (D_80058E20[1][0] * y)) + (D_80058E20[2][0] * z)) + D_80058E20[3][0];
  clipY = (((D_80058E20[0][1] * x) + (D_80058E20[1][1] * y)) + (D_80058E20[2][1] * z)) + D_80058E20[3][1];
  screenX = (((clipX / viewW) * cam->scaleX) + cam->offX) * (*((f32 *) 0x200074));
  screenY = (((clipY / viewW) * cam->scaleY) + cam->offY) * (*((f32 *) 0x200074));
  viewZ = (*((f32 *) 0x200078)) / viewZ;
  w = (((sizeX * cam->scaleX) * viewZ) * scale) * (*((f32 *) 0x200074));
  h = (((sizeY * cam->scaleXAlt) * viewZ) * scale) * (*((f32 *) 0x200074));
  if (w < 4)
  {
    return;
  }
  if (h < 4)
  {
    return;
  }
  left = screenX - (w >> 1);
  top = screenY - (h >> 1);
  if (left >= gScreenWidthTimes4)
  {
    return;
  }
  if (top >= gScreenHeightTimes4)
  {
    return;
  }
  if ((left + w) < 4)
  {
    return;
  }
  if ((top + h) < 4)
  {
    return;
  }
  do { if ((*((f32 *) 0x200078)) < __builtin_fabsf(depthZ))
  {
    return;
  }
  depth = depthZ * (*((f32 *) 0x20007C)); } while (0);
  register_display_node(spriteWord);
  entry = &gDisplayEntries[(*__base_D_80058E08)];
  *spriteWord = ((*spriteWord) & 0xFF80FFFF) | (((((*spriteWord) >> 16) & 0x7F) | 2) << 16);
  entry->type = 0;
  entry->x = left;
  entry->y = top;
  entry->depth = depth;
  entry->w = w;
  entry->h = h;
  entry->unkE = fieldE;
  entry->unkF = fieldF;
  entry->unk10 = field10;
  entry->unk11 = enabled;
  D_80058E0C += 6;
  (*__base_D_80058E08)++;
}
