#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
s32 random_next();
void transform_vector(f32, f32, f32, void *, void *);
s32 build_rotation_matrix(void *, s32 *, void *);
extern void *gBody;
extern void *gActor;

/**
 * Resets the actor's facing to a random yaw (random_next() % 360), builds a
 * rotation matrix from it, and places the actor at its base position plus a
 * random offset along the rotated forward axis (sized by the actor field at
 * 0x9C). Then sets the actor state field at 0x90 to 2 and its timer at 0xA0
 * to 0x4B plus a random 0-15.
 */
void reset_actor_tracking(void) {
    union {
        unsigned char bytes[64];
        struct { s32 value; } rotation;
        struct { unsigned char pad[48]; f32 value; } offset;
        struct { unsigned char pad[52]; f32 value; } offsetY;
        struct { unsigned char pad[56]; f32 value; } offsetZ;
    } scratch;
    s32 randomYawValue;

    M2C_FIELD(gBody, s32 *, 0x18) = 0;
    randomYawValue = random_next();
    M2C_FIELD(gBody, s32 *, 0x20) = 0;
    M2C_FIELD(gBody, f32 *, 0x1C) = (f32) (randomYawValue % 360);
    build_rotation_matrix(gBody + 0x18, &scratch.rotation.value, gBody + 0x24);
    transform_vector(0, 0, (f32) (random_next() % (s16) M2C_FIELD(gActor, s16 *, 0x9C)), &scratch.offset.value, &scratch.rotation.value);
    M2C_FIELD(gActor, f32 *, 0xC8) = (f32) (M2C_FIELD(gActor, f32 *, 0xB0) + scratch.offset.value);
    M2C_FIELD(gActor, f32 *, 0xCC) = (f32) (M2C_FIELD(gActor, f32 *, 0xB4) + scratch.offsetY.value);
    M2C_FIELD(gActor, f32 *, 0xD0) = (f32) (M2C_FIELD(gActor, f32 *, 0xB8) + scratch.offsetZ.value);
    M2C_FIELD(gActor, s16 *, 0x90) = 2;
    M2C_FIELD(gActor, u16 *, 0xA0) = 0x4BU;
    M2C_FIELD(gActor, u16 *, 0xA0) = (u16) (M2C_FIELD(gActor, u16 *, 0xA0) + (random_next() & 0xF));
}
