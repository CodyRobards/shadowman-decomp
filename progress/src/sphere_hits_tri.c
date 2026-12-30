typedef struct { s16 x, y, z; } Vert_80241120;
typedef struct { u16 a, b, c; } Idx_80241120;
typedef struct { f32 x, y, z, w; } Plane_80241120;
typedef struct { u8 pad0[0x18]; Vert_80241120 *verts; Plane_80241120 *planes; Idx_80241120 *indices; } Data_80241120;
typedef struct { u8 count; u8 pad1[5]; u16 first; u16 plane; } Face_80241120;
extern Data_80241120 *gActiveModel;

/**
 * Sphere-vs-polygon-face test for the active collision model: walks each face edge (wrapping
 * last-to-first), and if the sphere centre projects outside any edge's slab (cross(edge, plane normal)
 * test against radius), the sphere misses the face. Returns 1 if it reaches the face, 0 otherwise;
 * used by the sweep and sphere-trace collision helpers.
 */
s32 sphere_hits_tri(Face_80241120 *face, f32 *point, f32 radius) {
    Idx_80241120 *current = &gActiveModel->indices[face->first];
    s32 n = face->count;
    Idx_80241120 *previous = &current[n - 1];
    Vert_80241120 *verts = gActiveModel->verts;
    Plane_80241120 *plane = (Plane_80241120 *)(face->plane * 16 + (s32)gActiveModel->planes);
    f32 nx = plane->x;
    f32 ny = plane->y;
    f32 nz = plane->z;
    f32 radius2 = radius * radius;

    for (n--; n != -1; n--) {
        Vert_80241120 *edgeStart = &verts[previous->a];
        Vert_80241120 *edgeEnd = &verts[current->a];
        f32 ex = edgeEnd->x - edgeStart->x;
        f32 ey = edgeEnd->y - edgeStart->y;
        f32 ez = edgeEnd->z - edgeStart->z;
        f32 px = point[0] - edgeStart->x;
        f32 py = point[1] - edgeStart->y;
        f32 pz = point[2] - edgeStart->z;
        f32 cx = ey * nz - ez * ny;
        f32 cy = ez * nx - ex * nz;
        f32 cz = ex * ny - ey * nx;
        f32 dot = px * cx + py * cy + pz * cz;

        if (dot > 0.0f) {
            if (radius2 * (cx * cx + cy * cy + cz * cz) < dot * dot) {
                return 0;
            }
        }
        previous = current;
        current++;
    }
    return 1;
}

