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

/* Child animation (obj->child): frame counter at +0x00, anim table at +0x10. */
typedef struct {
    s32 frame;
    u8 pad04[0xC];
    void *anim;
} RisingMechanismChild;

/* Animation table: frame count at +0x08. */
typedef struct {
    u8 pad00[8];
    s32 count;
} RisingMechanismAnim;

/* Mechanism object (arg->obj): child at +0x68, mode word unk7A at +0x7A. */
typedef struct {
    u8 pad00[0x68];
    RisingMechanismChild *child;
    u8 pad6C[0xE];
    s16 unk7A;
} RisingMechanismObj;

/* Per-update argument: mechanism object at +8. */
typedef struct {
    u8 pad00[8];
    RisingMechanismObj *obj;
} RisingMechanismArg;

/**
 * Seek the rising mechanism's child animation to its last frame.
 * Called once from update_rising_mechanism's state 0 (initialisation):
 * if the object exists, has a child with an animation, and its unk7A
 * mode is 2 or 0x7F, set the child frame counter to anim->count - 1,
 * so the caller can immediately recognise the intro animation as done.
 */
void seek_rising_mechanism_child_to_last_frame(RisingMechanismArg *arg)
{
    RisingMechanismObj *obj = arg->obj;
    RisingMechanismChild *child;
    RisingMechanismAnim *anim;

    if (obj != NULL) {
        child = obj->child;
        if (child != NULL) {
            anim = child->anim;
            if ((anim != NULL) && ((obj->unk7A == 2) || (obj->unk7A == 0x7F))) {
                child->frame = anim->count - 1;
            }
        }
    }
}
