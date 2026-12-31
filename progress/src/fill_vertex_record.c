typedef struct {
  short x; short y; short z; short flag;
  short s; short t;
  signed char red; signed char green; signed char blue; signed char alpha;
} VertexRecord;

/**
 * Fills one 16-byte vertex record: the float position is truncated to
 * s16 x/y/z, the flag word is stored as 0 (the flag argument callers
 * pass, always 0, is unused), texture coordinates s/t are the u/v
 * fractions scaled by the texture frame's width/height bytes
 * (frame+4 / frame+5) and shifted by 6, and red/green/blue/alpha are
 * stored as the four trailing bytes. Used by draw_line, the ribbon
 * drawer and the menu wave drawer to build their vertex arrays.
 */
void fill_vertex_record(VertexRecord *vertex, f32 x, f32 y, f32 z, s32 unusedFlag, f32 u, f32 v, s32 red, s32 green, s32 blue, s32 alpha, u8 *textureFrame) {
    vertex->x = (s16)((s32)x);
    vertex->y = (s16)((s32)y);
    vertex->z = (s16)((s32)z);
    vertex->flag = 0;
    vertex->s = (s16)(((s32)(u * ((f32)(textureFrame[4])))) << 6);
    vertex->t = (s16)(((s32)((v * ((f32)(textureFrame[5]))))) << 6);
    vertex->red = (s8)red;
    vertex->green = (s8)green;
    vertex->blue = (s8)blue;
    vertex->alpha = (s8)alpha;
}
