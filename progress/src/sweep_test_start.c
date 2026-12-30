typedef struct {
    u8 unk_00;
    u8 flags;
    u8 pad_02[6];
    u16 plane;
    s16 x;
    s16 y;
    s16 z;
    u16 unk_10;
} S_Tri_2416BC;

typedef struct {
    f32 nx;
    f32 ny;
    f32 nz;
    f32 w;
} S_Plane_2416BC;

typedef struct {
    u8 pad_00[0x14];
    S_Tri_2416BC *triangles;
    u8 pad_18[4];
    S_Plane_2416BC *planes;
} S_World_2416BC;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_0C[0xC];
    f32 radius;
    u8 pad_1C[0x5C];
    s32 hit;
    f32 dist;
    f32 nx;
    f32 ny;
    f32 nz;
    void *world;
    S_Tri_2416BC *tri;
    f32 plane_y;
} S_Hit_2416BC;

extern S_World_2416BC *gActiveModel;
extern S_Hit_2416BC gSweepState;
extern s32 gTraceMode;

s32 sphere_hits_face(u8 *arg0, f32 *arg1, f32 arg2);

/**
 * Tests a run of consecutive triangles of the active model against the sweep sphere centred at
 * gSweepState's position with its radius, skipping triangles with flag bit 0 set unless trace mode bit
 * 2 is set. On the first triangle whose plane lies within the radius of the centre, records a
 * zero-distance hit (position, model, triangle and plane normal Y) in gSweepState and returns; called
 * by sweep_test_tris when the trace starts inside the mesh.
 */
void sweep_test_start(s32 first, s32 count) {
    S_Tri_2416BC *tri;
    f32 planeDistance[2];
    s32 remaining;
    s32 skipFlag;
    S_Plane_2416BC *plane;
    s32 planeIndex;
    f32 planeNormalY;

    tri = &gActiveModel->triangles[first];
    remaining = count - 1;
    if (count != 0) {
        do {
        do { skipFlag = tri->flags & 1; } while (0);
        if (!skipFlag || (gTraceMode & 4)) {
            if (sphere_hits_face((u8 *)tri, &gSweepState.x, gSweepState.radius) != 0) {
                do { planeIndex = tri->plane;
                     plane = gActiveModel->planes;
                     plane += planeIndex;
                     planeDistance[0] = gSweepState.x * plane->nx
                          + gSweepState.y * plane->ny
                          + gSweepState.z * plane->nz
                          + plane->w; } while (0);
                if (planeDistance[0] < 0.0f) {
                    planeDistance[0] = -planeDistance[0];
                    if (planeDistance[0] < gSweepState.radius) {
                        planeNormalY = gActiveModel->planes[tri->plane].ny;
                        gSweepState.hit = 1;
                        gSweepState.nx = gSweepState.x;
                        gSweepState.ny = gSweepState.y;
                        gSweepState.nz = gSweepState.z;
                        gSweepState.dist = 0.0f;
                        gSweepState.tri = tri;
                        gSweepState.world = gActiveModel;
                        gSweepState.plane_y = planeNormalY;
                        return;
                    }
                }
            }
        }
        do { tri++; } while (0);
        remaining--;
        } while (remaining != -1);
    }
}
