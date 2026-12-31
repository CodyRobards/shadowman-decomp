/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

M2C_UNK for_each_flagged_object(M2C_UNK *);                   /* extern */
extern M2C_UNK D_2363A0;                                     /* maybe_add_model_contacts callback */
extern void *gSphereQueryCenter;
extern s32 gSphereQueryRadius;

/**
 * Start a sphere collision query: stash the query center (a body or camera position) and the
 * sphere radius (passed as f32 bits in an s32) in the query globals at 0x8005EA54/0x8005EA58,
 * then visit every flagged object with maybe_add_model_contacts, which reads those globals and
 * returns contacts for objects in range. Always returns 1; callers ignore the result.
 */
s32 gather_sphere_contacts(void *center, s32 radiusBits) {
    gSphereQueryCenter = center;
    gSphereQueryRadius = radiusBits;
    for_each_flagged_object(&D_2363A0);
    return 1;
}
