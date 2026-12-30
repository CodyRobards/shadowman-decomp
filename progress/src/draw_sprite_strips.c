s32 draw_textured_rect(s32 dl, u8 type, u8 fmt, s32 data, s32 w, s32 h, f32 x0, f32 y0, f32 x1, f32 y1, f32 u, f32 v);
extern u16 gScreenHeight;
extern f32 gBytesPerTexel[];
typedef struct {
  s16 x; u16 y; s16 m4; s16 m6; s16 w; u16 h;
  s32 data; s32 pal; u8 fmt; u8 type;
} Rec;

/**
 * Draw a sprite texture record as horizontal strips: derive the strip
 * row count from the height and the per-row byte width (a 2048 or 4096
 * byte budget depending on whether pal is set), then draw each full
 * strip with draw_textured_rect until the screen bottom, advancing
 * the texture data, and finally draw any partial strip at the bottom.
 * Returns the advanced display-list pointer.
 */
s32 draw_sprite_strips(s32 dl, Rec *rec)
{
  f32 widthBytes;
  s16 stripCount;
  s16 maxRows;
  s16 stripHeight;
  s16 dataStep;
  s16 stripIndex;
  s16 y;
  s16 lastStripHeight;
  s32 texData;

  do { if (rec->pal) {
    f32 byteBudget;
    widthBytes = rec->w;
    widthBytes *= gBytesPerTexel[rec->type];
    byteBudget = 2048.0f;
    maxRows = (s16)(byteBudget / widthBytes);
  } else {
    f32 byteBudget;
    widthBytes = rec->w;
    widthBytes *= gBytesPerTexel[rec->type];
    byteBudget = 4096.0f;
    maxRows = (s16)(byteBudget / widthBytes);
  } } while (0);
  stripCount = (s16)rec->h / maxRows;
  stripHeight = (s16)rec->h / stripCount;
  y = rec->y;
  texData = rec->data;
  dataStep = rec->w * stripHeight * gBytesPerTexel[rec->type];
  stripIndex = stripCount - 1;
  if (stripIndex != -1) {
    do {
      if (y >= gScreenHeight) {
        return dl;
      }
      if (y + stripHeight > 0) {
        dl = draw_textured_rect(dl, rec->type, rec->fmt, texData, rec->w, stripHeight, rec->x, y, rec->x + rec->w, y + stripHeight, 1.0f, 1.0f);
      }
      texData += dataStep;
      y += stripHeight;
    } while (--stripIndex != -1);
  }
  lastStripHeight = rec->h + rec->y - y;
  if (lastStripHeight > 0 && y < gScreenHeight) {
    dl = draw_textured_rect(dl, rec->type, rec->fmt, texData, rec->w, lastStripHeight, rec->x, y, rec->x + rec->w, y + lastStripHeight, 1.0f, 1.0f);
  }
  return dl;
}
