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
extern u32 gEffectContactCount;
extern M2C_UNK gCamera;
extern M2C_UNK gEffectContacts;
extern void *gCurEffectClass;
typedef struct { f32 __repair_v[3]; } __repair_vec3;

/**
 * Records a camera contact for this effect owner when its class state allows
 * it (state flags at the owner's +0x44 index, bit 1) and the camera position
 * (gCamera +0x24) is within the owner's radius (+0x24) of the owner position
 * (+0x54). The appended contact (at most 10) is kind 3, carries the owner
 * position at entry +0xC, and has id 0 at +0x1C.
 */
void check_effect_camera_contact(void *owner) {
    M2C_UNK *cameraObj;
    M2C_UNK *contactsBase;
    f32 dx, dy, dz, radius;
    void *contactEntry;
    if (M2C_FIELD(((M2C_FIELD(owner, s32 *, 0x44) * 5) * 0x10 + M2C_FIELD(gCurEffectClass, s32 *, 8)), u8 *, 0x30) & 2) {
        cameraObj = &gCamera;
        dx = M2C_FIELD(cameraObj, f32 *, 0x24) - M2C_FIELD(owner, f32 *, 0x54);
        dy = M2C_FIELD(cameraObj, f32 *, 0x28) - M2C_FIELD(owner, f32 *, 0x58);
        dz = M2C_FIELD(cameraObj, f32 *, 0x2C) - M2C_FIELD(owner, f32 *, 0x5C);
        radius = M2C_FIELD(owner, f32 *, 0x24);
        if ((((dx * dx) + (dy * dy) + (dz * dz)) < (radius * radius)) && ((u32) gEffectContactCount < 0xAU)) {
            contactsBase = &gEffectContacts;
            M2C_FIELD((gEffectContactCount * 9) + contactsBase, u8 *, 0) = 3;
            contactEntry = (void *)((gEffectContactCount * 9) * 4); contactEntry = (void *)((char *)contactEntry + (s32)(contactsBase));
            (*(__repair_vec3 *) ((s8 *) (contactEntry) + 0xC)) = (*(__repair_vec3 *) ((s8 *) (owner) + 0x54));
            M2C_FIELD(((gEffectContactCount * 9) + contactsBase), s32 *, 0x1C) = 0;
            gEffectContactCount += 1;
        }
    }
}
