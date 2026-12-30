typedef struct {
  short x; short y; short z; short w;
  short u; short v;
  signed char red; signed char green; signed char blue; signed char alpha;
} DisplayVertex;
extern f32 *gView;

/**
 * Fills one 16-byte display vertex: the position (x, y, z) is stored
 * relative to the view position in gView as truncated s16 values with
 * w = 0, the texture coordinates (u, v) are scaled by the texture size
 * bytes at textureInfo[4] / textureInfo[5] and shifted into 10.6 fixed
 * point, and the colour bytes are stored as given. Callers pass the
 * texture info pointer as loadedObject + 0x10.
 */
void set_vertex(void *vertexOut, f32 x, f32 y, f32 z, s32 w, f32 u, f32 v, s32 red, s32 green, s32 blue, s32 alpha, u8 *textureInfo) {
    DisplayVertex *vertex = (DisplayVertex *)vertexOut;
    vertex->x = (s16)((s32)(x - gView[0]));
    vertex->y = (s16)((s32)(y - gView[1]));
    vertex->z = (s16)((s32)(z - gView[2]));
    vertex->w = 0;
    vertex->u = (s16)(((s32)(u * ((f32)(textureInfo[4])))) << 6);
    vertex->v = (s16)(((s32)((v * ((f32)(textureInfo[5]))))) << 6);
    vertex->red = (s8)red;
    vertex->green = (s8)green;
    vertex->blue = (s8)blue;
    vertex->alpha = (s8)alpha;
}
