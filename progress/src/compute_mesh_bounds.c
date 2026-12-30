static __inline__ int __repair_inline(s32 a, s32 b) { return a > b; }
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

/**
 * Computes local mesh bounds (min/max X/Y/Z s16) from vertex triples into the model header.
 */
void compute_mesh_bounds(void *mesh, void *outBounds) {
    f32 x;
    f32 y;
    f32 z;
    f32 minX;
    f32 maxY;
    f32 maxX;
    f32 minZ;
    f32 minY;
    f32 maxZ;
    char *vertexData;
    s32 vertexIndex;
    s32 vertexCount;
  s32 count;
    void *yPtr;

    vertexData = (char *)M2C_FIELD(mesh, void **, 0x18);
    vertexIndex = 1;
    vertexCount = M2C_FIELD(mesh, u16 *, 0x32);
    maxX = (f32) M2C_FIELD(vertexData, s16 *, 0);
    minX = maxX;
    maxY = (f32) M2C_FIELD(vertexData, s16 *, 2);
    minY = maxY;
    maxZ = (f32) M2C_FIELD(vertexData, s16 *, 4);
    minZ = maxZ;
    if ((s32) __repair_inline(vertexCount, 1)) {
        count = vertexCount;
        yPtr = vertexData + 4;
        vertexData += 6;
        do { {
            x = (f32) *(s16 *)vertexData;
            yPtr += 6;
            if (x < minX) {
                minX = x;
            }
            if (maxX < x) {
                maxX = x;
            }
            y = (f32) M2C_FIELD(yPtr, s16 *, -2);
            if (y < minY) {
                minY = y;
            }
            if (maxY < y) {
                maxY = y;
            }
            z = (f32) M2C_FIELD(yPtr, s16 *, 0);
            if (z < minZ) {
                minZ = z;
            }
            if (maxZ < z) {
                maxZ = z;
            }/*__repair_loop_weight*/{{{
            vertexIndex += 1;}}}
            vertexData += 6;
        }
} while (vertexIndex < (s32) count);
    }
    M2C_FIELD(outBounds, s16 *, 0) = (s16) (s32) minX;
    M2C_FIELD(outBounds, s16 *, 4) = (s16) (s32) minY;
    M2C_FIELD(outBounds, s16 *, 8) = (s16) (s32) minZ;
    M2C_FIELD(outBounds, s16 *, 2) = (s16) (s32) maxX;
    M2C_FIELD(outBounds, s16 *, 6) = (s16) (s32) maxY;
    M2C_FIELD(outBounds, s16 *, 0xA) = (s16) (s32) maxZ;
}

