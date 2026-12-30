void *spawn_object(f32 *, void *, s32, s32, s32, s32 *);
extern s32 D_203AEC;
extern f32 gCamera[];
typedef struct { f32 x, y, z; } V3_CEBA4;

/**
 * Level-entry callback (reached through a table): for an entry of type
 * 0x24 (s16 at +0x14) whose object (at +8) is within the threshold distance
 * of the camera position gCamera[9..11], spawn a type-5 object. The spawn
 * position is the object's centre (object+0) plus its matrix (object+0x34)
 * applied to a fixed offset; the object's rotation triple (object+0x18) is
 * passed through, and the spawned task's field at +0xC is then pointed back
 * at &D_203AEC-0xDC, exactly as the original computes it.
 */
void spawn_proximity_object_near_camera(void *entry)
{
    V3_CEBA4 spawnPosition;
    V3_CEBA4 localOffset;
    u8 *object;
    f32 *objectMatrix;
    f32 *outComponents;
    f32 deltaX, deltaY, deltaZ;
    if (*(s16 *)((u8 *)entry + 0x14) == 0x24) {
        object = *(u8 **)((u8 *)entry + 8);
        deltaX = *(f32 *)(object + 0x24) - gCamera[9];
        deltaY = *(f32 *)(object + 0x28) - gCamera[10];
        deltaZ = *(f32 *)(object + 0x2C) - gCamera[11];
        if (deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ < *(f32 *)0x218848) {
            objectMatrix = (f32 *)(object + 0x34);
            localOffset.x = 0.0f;
            localOffset.y = *(f32 *)0x21884C;
            localOffset.z = *(f32 *)0x218850;
            spawnPosition.x = objectMatrix[1] * localOffset.y + objectMatrix[2] * localOffset.z;
            outComponents = &spawnPosition.x;
            outComponents[1] = objectMatrix[4] * localOffset.y + objectMatrix[5] * localOffset.z;
            outComponents[2] = objectMatrix[7] * localOffset.y + objectMatrix[8] * localOffset.z;
            spawnPosition.x += *(f32 *)object;
            spawnPosition.y += *(f32 *)(object + 4);
            spawnPosition.z += *(f32 *)(object + 8);
            *(void **)((u8 *)spawn_object(&spawnPosition.x, object + 0x18, 5, 0, 0, &D_203AEC) + 0xC) = (u8 *)&D_203AEC - 0xDC;
        }
    }
}
