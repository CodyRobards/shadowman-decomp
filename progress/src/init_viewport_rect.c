extern s32 D_8002C0F8;
extern s32 D_8002C0FC;
extern u16 gScreenWidth;
extern u16 gScreenHeight;
void set_identity_matrix(void *);

/* Camera state tail used here: two identity-initialised matrices, the two
 * camera range values, and the scaled viewport rectangle (centre, edges
 * and size) derived below. The second matrix array runs to the first
 * named field after it, preserving the original offsets. */
typedef struct {
    u8 pad0[0x3C];
    f32 matrixAt3C[0x0C];
    f32 matrixAt6C[0x1B];
    f32 rangeNear;
    f32 unkDC;
    f32 centreX;
    f32 centreY;
    f32 minX;
    f32 maxX;
    f32 minY;
    f32 maxY;
    f32 rangeFar;
    f32 w;
    f32 h;
} CameraViewportState;

/**
 * Set up a camera's viewport rectangle from screen-space corners
 * (left, top, right, bottom) and two camera range values (callers pass
 * the global at D_8002C0F4 and a ROM depth constant). The corners are
 * scaled by D_8002C0F8/screenWidth and D_8002C0FC/screenHeight; the
 * scaled centre, edges and size are stored, along with the ranges, and
 * both matrices are reset to identity. The factor at ROM 0x2022F0 is
 * the half-size used to go between centre and edges.
 */
void init_viewport_rect(CameraViewportState *camera, f32 left, f32 top, f32 right, f32 bottom, f32 rangeNear, f32 rangeFar)
{
    f32 scaleX = (f32) D_8002C0F8 / (f32) gScreenWidth;
    f32 scaleY = (f32) D_8002C0FC / (f32) gScreenHeight;
    camera->w = (right - left) * scaleX;
    camera->h = (bottom - top) * scaleY;
    camera->centreX = left * scaleX + camera->w * *(f32 *) 0x2022F0;
    camera->centreY = top * scaleY + camera->h * *(f32 *) 0x2022F0;
    camera->minX = camera->centreX - camera->w * *(f32 *) 0x2022F0;
    camera->maxX = camera->centreX + camera->w * *(f32 *) 0x2022F0;
    camera->minY = camera->centreY - camera->h * *(f32 *) 0x2022F0;
    camera->maxY = camera->centreY + camera->h * *(f32 *) 0x2022F0;
    camera->rangeNear = rangeNear;
    camera->rangeFar = rangeFar;
    set_identity_matrix(camera->matrixAt3C);
    set_identity_matrix(camera->matrixAt6C);
}
