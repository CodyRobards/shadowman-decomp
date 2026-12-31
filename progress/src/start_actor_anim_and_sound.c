/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void set_current_actor(char *); /* matched callee */
void restore_current_actor(void); /* matched callee */
s32 force_play_actor_anim(s32, s32); /* matched callee */
s32 play_sound_at(s32, M2C_UNK, M2C_UNK);           /* extern */
extern s32 gBody;
extern void *gActor;

typedef struct {
    char pad0[0x40];
    u8 m40;
    char pad41[0x3];
    s32 m44;
    s32 m48;
    char pad4C[0xE];
    u16 m5A;
    char pad5C[0x34];
    s16 m90;
    char pad92[0x12];
    u16 mA4;
    char padA6[0x62];
    s32 m108;
} Rec_func_80288E2C_D_8007AFF8;

void start_actor_anim_and_sound(s8 *arg0) {
    set_current_actor(arg0);
    force_play_actor_anim(0xE, 0x64);
    (((Rec_func_80288E2C_D_8007AFF8 *) gActor)->m90) = 0;
    (((Rec_func_80288E2C_D_8007AFF8 *) gActor)->m44) = (s32) ((((Rec_func_80288E2C_D_8007AFF8 *) gActor)->m44) | 0x22088);
    (((Rec_func_80288E2C_D_8007AFF8 *) gActor)->m108) = play_sound_at(gBody + 0x24, 0x7F, -1);
    if ((((Rec_func_80288E2C_D_8007AFF8 *) gActor)->m40) == 0x23) {
        (((Rec_func_80288E2C_D_8007AFF8 *) gActor)->m90) = 1;
        (((Rec_func_80288E2C_D_8007AFF8 *) gActor)->m44) = (s32) ((((Rec_func_80288E2C_D_8007AFF8 *) gActor)->m44) | 0x10000);
        (((Rec_func_80288E2C_D_8007AFF8 *) gActor)->mA4) = (u16) (((Rec_func_80288E2C_D_8007AFF8 *) gActor)->m5A);
    }
    (((Rec_func_80288E2C_D_8007AFF8 *) gActor)->m48) = (s32) ((((Rec_func_80288E2C_D_8007AFF8 *) gActor)->m48) | 0x10);
    restore_current_actor();
}

