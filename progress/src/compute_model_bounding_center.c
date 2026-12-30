/* One vertex record in the model's vertex list: its position is at +0x24
 * and records are 0x40 bytes apart. */
typedef struct {
    u8 pad[0x24];
    f32 x, y, z;
    u8 pad2[0x10];
} ModelVertex;
void transform_vector_by_matrix(f32, f32, f32, f32 *, void *);

/* Computes the centre of the bounding box of a model's vertices, moves it
 * relative to the instance position (at +0x24 in the instance), transforms
 * it by the instance matrix (at +0x34), and stores the result as three
 * s16 values at +0xC in the instance's model (pointed to at +0x64), where
 * callers read it back as the model's centre point. */
void compute_model_bounding_center(u8 *vertexSource, u8 *instance) {
    f32 transformedCenter[3];
    f32 minX, maxX, minY, maxY, minZ, maxZ;
    f32 component, half;
    s32 index, lastIndex;
    ModelVertex *vertex;
    s16 *centerOut;

    if (vertexSource != NULL) {
        index = 1;
        vertex = *(ModelVertex **)(vertexSource + 0x40);
        centerOut = (s16 *)(*(intptr_t *)(instance + 0x64) + 0xC);
        lastIndex = *(s16 *)(vertexSource + 0x3E) - 1;
        minX = maxX = vertex->x;
        minY = maxY = vertex->y;
        minZ = maxZ = vertex->z;
        for (; index < lastIndex; index++) {
            vertex++;
            component = vertex->x;
            if (component < minX) minX = component;
            if (maxX < component) maxX = component;
            component = vertex->y;
            if (component < minY) minY = component;
            if (maxY < component) maxY = component;
            component = vertex->z;
            if (component < minZ) minZ = component;
            if (maxZ < component) maxZ = component;
        }
        half = 0.5f;
        transform_vector_by_matrix((minX + (maxX - minX) * half) - *(f32 *)(instance + 0x24),
                      (minY + (maxY - minY) * half) - *(f32 *)(instance + 0x28),
                      (minZ + (maxZ - minZ) * half) - *(f32 *)(instance + 0x2C),
                      transformedCenter, instance + 0x34);
        centerOut[0] = transformedCenter[0];
        centerOut[1] = transformedCenter[1];
        centerOut[2] = transformedCenter[2];
    }
}
