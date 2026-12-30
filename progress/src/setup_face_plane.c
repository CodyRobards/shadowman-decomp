extern f32 gFacePlaneY;
extern f32 gFacePlaneZ;
extern f32 gFacePlaneNegHorizLen;
extern f32 gFacePlaneX;
extern f32 gPlaneNormalY;
extern void *gActiveModel;

void setup_face_plane(void *arg0) {
    f32 *p;
    f32 x;
    f32 y;
    f32 z;
    f32 len;
    f32 nx;
    f32 nz;

    p = (f32 *)((*(u16 *)((u8 *)arg0 + 8) * 0x10) + *(s32 *)((u8 *)gActiveModel + 0x1C));
    x = -p[0];
    y = -p[1];
    z = -p[2];
    len = sqrtf((x * x) + (z * z));
    if (len < *(f32 *)0x2023BC) {
        nx = 0.0f;
        nz = *(f32 *)0x2023C0;
    } else {
        nx = x / len;
        nz = z / len;
    }
    gFacePlaneNegHorizLen = -len;
    gFacePlaneY = y;
    gFacePlaneX = nx;
    gFacePlaneZ = nz;
    gPlaneNormalY = y;
}
