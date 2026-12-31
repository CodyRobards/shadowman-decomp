extern f32 gFacePlaneY;
extern f32 gFacePlaneZ;
extern f32 gFacePlaneNegHorizLen;
extern f32 gFacePlaneX;
extern f32 gPlaneNormalY;
extern void *gActiveModel;

/**
 * Builds the collision face plane from the vertex named by the face's u16 vertex index at face+8, into
 * the active model's vertex table (model+0x1C, 16-byte entries): it negates the vertex position, takes
 * its horizontal length, and stores the normalized negated horizontal direction and Y into
 * gFacePlaneX/Y/Z, gFacePlaneNegHorizLen and gPlaneNormalY, falling back to X=0 with the constant Z at
 * 0x2023C0 when the horizontal length is below the epsilon at 0x2023BC. The sweep/collision routines
 * call this before testing a face.
 */
void setup_face_plane(void *face) {
    f32 *vertex;
    f32 negX;
    f32 negY;
    f32 negZ;
    f32 horizLen;
    f32 normalX;
    f32 normalZ;

    vertex = (f32 *)((*(u16 *)((u8 *)face + 8) * 0x10) + *(s32 *)((u8 *)gActiveModel + 0x1C));
    negX = -vertex[0];
    negY = -vertex[1];
    negZ = -vertex[2];
    horizLen = sqrtf((negX * negX) + (negZ * negZ));
    if (horizLen < *(f32 *)0x2023BC) {
        normalX = 0.0f;
        normalZ = *(f32 *)0x2023C0;
    } else {
        normalX = negX / horizLen;
        normalZ = negZ / horizLen;
    }
    gFacePlaneNegHorizLen = -horizLen;
    gFacePlaneY = negY;
    gFacePlaneX = normalX;
    gFacePlaneZ = normalZ;
    gPlaneNormalY = negY;
}
