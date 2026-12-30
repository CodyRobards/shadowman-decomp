/* One vertex group of a model: triCount triangles starting at firstTri,
 * plus the bounding center/radius computed by compute_group_bounds. */
typedef struct {
    u8 triCount;
    u8 pad1[5];
    u16 firstTri;
    u8 pad8[2];
    s16 centerX;
    s16 centerY;
    s16 centerZ;
    u16 radius;
} ModelGroup;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} ModelVertex;

typedef struct {
    u16 v0;
    u16 v1;
    u16 v2;
} ModelTri;

typedef struct {
    u8 pad0[0x14];
    ModelGroup *groups;
    ModelVertex *verts;
    u8 pad1C[4];
    ModelTri *tris;
    u8 pad24[0xC];
    u16 numGroups;
} GroupedModel;

inline static int inline_fn(int arg0)
{
    return arg0;
}

/**
 * For each vertex group of the model, finds the bounding box of the first
 * vertex of every triangle in the group, takes its centre, then stores
 * that centre and the farthest such vertex's distance from it (the
 * bounding radius) in the group record. A radius past the threshold is
 * stored offset by the threshold with the sign bit set in the temporary.
 */
void compute_group_bounds(GroupedModel *model)
{
    s32 groupIndex;
    ModelGroup *group = model->groups;

    for (groupIndex = 0; groupIndex < model->numGroups; group++, groupIndex++)
    {
        s32 triCount = group->triCount;
        ModelTri *groupTris = &model->tris[group->firstTri];
        ModelVertex *vertices = model->verts;
        ModelVertex *vertex = &vertices[groupTris[0].v0];
        f32 minX;
        f32 minY;
        f32 minZ;
        f32 maxX;
        f32 maxY;
        f32 maxZ;
        f32 centerX;
        f32 centerY;
        f32 centerZ;
        f32 maxDistSq;
        f32 boundingRadius;
        f32 centerFraction;
        f32 radiusThreshold;
        u32 encodedRadius;
        s32 vertexIndex;

        centerFraction = *((f32 *) 0x202288);
        radiusThreshold = *((f32 *) 0x20228C);
        minX = (maxX = vertex->x);
        minY = (maxY = vertex->y);
        minZ = (maxZ = vertex->z);
        for (vertexIndex = 1; vertexIndex < triCount; vertexIndex++)
        {
            vertex = &vertices[groupTris[vertexIndex].v0];
            if (vertex->x < minX)
            {
                minX = vertex->x;
            }
            if (vertex->x > maxX)
            {
                maxX = vertex->x;
            }
            if (vertex->y < minY)
            {
                minY = vertex->y;
            }
            if (vertex->y > maxY)
            {
                maxY = vertex->y;
            }
            if (vertex->z < minZ)
            {
                minZ = vertex->z;
            }
            if (vertex->z > maxZ)
            {
                maxZ = vertex->z;
            }
        }

        centerX = minX + ((maxX - minX) * centerFraction);
        centerY = minY + ((maxY - minY) * centerFraction);
        centerZ = minZ + ((maxZ - minZ) * centerFraction);
        maxDistSq = 0.0f;
        for (vertexIndex = (float) 0; vertexIndex < triCount; vertexIndex++)
        {
            f32 dx;
            f32 dy;
            f32 dz;
            f32 distSq;

            vertex = &vertices[groupTris[vertexIndex].v0];
            dx = vertex->x - centerX;
            dy = vertex->y - centerY;
            dz = vertex->z - centerZ;
            distSq = ((dx * dx) + (dy * dy)) + (dz * dz);
            if (maxDistSq < distSq)
            {
                maxDistSq = distSq;
            }
        }

        boundingRadius = sqrtf(maxDistSq);
        group->centerX = centerX;
        group->centerY = centerY;
        group->centerZ = centerZ;
        if (!(radiusThreshold <= boundingRadius))
        {
            encodedRadius = (s32) boundingRadius;
        }
        else
        {
            boundingRadius -= radiusThreshold;
            encodedRadius = (s32) boundingRadius;
            encodedRadius |= inline_fn(0x80000000);
        }
        group->radius = encodedRadius;
    }
}
