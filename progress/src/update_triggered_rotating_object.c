/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

M2C_UNK play_sound(M2C_UNK, void *, M2C_UNK);    /* extern */
M2C_UNK multiply_3x4_matrices(M2C_UNK *, M2C_UNK *, void *); /* extern */
M2C_UNK build_yaw_matrix(f32);                         /* extern */
M2C_UNK build_z_rotation_matrix(f32);                         /* extern */
M2C_UNK build_matrix(void *, M2C_UNK *, void *);   /* extern */
M2C_UNK set_flag(M2C_UNK);                     /* extern */
s32 flag_is_set(M2C_UNK);                         /* extern */
extern M2C_UNK gYawMatrix;
extern M2C_UNK gZRotationMatrix;
extern f32 gFrameDelta;

/**
 * Per-frame update for a triggerable rotating object (object at task+8, its rotation state at
 * object+0x6C). Mode 0 jumps straight to the finished rotation if the object's puzzle flag (0x5F for
 * kind 0, 0x60 for kind 6) is already set, otherwise saves the object's Y angle and waits in mode 1.
 * Mode 1 waits for the object's trigger flag at +0x7A to become 1, plays sound 0x1C2/0x1C1 and sets
 * the matching puzzle flag, then starts mode 2. Mode 2 decreases the angle by gFrameDelta*speed until
 * it reaches the negative limit constant, rebuilding the object's matrix at +0x34 each frame from its
 * Euler angles
 */
void update_triggered_rotating_object(void *task) {
    char localMatrix[0x30];
    M2C_UNK unusedArg;
    f32 newAngle;
    f32 angleLimit;
    s32 mode;
    s8 subtype;
    void *object;
    void *swing;

    object = M2C_FIELD(task, void **, 8);
    swing = M2C_FIELD(object, void **, 0x6C);
    mode = M2C_FIELD(swing, s32 *, 0);
    switch (mode) {                              /* irregular */
    case 0:
        if (((M2C_FIELD(object, s8 *, 0x71) == 0) && (flag_is_set(0x5F) != 0)) || ((M2C_FIELD(object, s8 *, 0x71) == 6) && (flag_is_set(0x60) != 0))) {
            build_matrix(object + 0x18, localMatrix, object + 0x24);
            if (M2C_FIELD(object, f32 *, 0x18) == 0.0f) {
                build_z_rotation_matrix(*(f32 *)0x2037AC);
                multiply_3x4_matrices(&gZRotationMatrix, localMatrix, object + 0x34);
            } else {
                build_yaw_matrix(*(f32 *)0x2037B0);
                multiply_3x4_matrices(&gYawMatrix, localMatrix, object + 0x34);
            }
            M2C_FIELD(swing, s32 *, 0) = 3;
            return;
        }
        M2C_FIELD(swing, f32 *, 4) = (f32) M2C_FIELD(object, f32 *, 0x20);
        M2C_FIELD(swing, s32 *, 0) = 1;
        M2C_FIELD(object, s16 *, 0x7A) = 0;
        return;
    case 1:
        if (M2C_FIELD(object, s16 *, 0x7A) != mode) return;
        subtype = M2C_FIELD(object, s8 *, 0x71);
        if (subtype == 0) goto case1_zero;
        if (subtype == 6) goto case1_six;
        M2C_FIELD(swing, f32 *, 8) = 0.0f;
        M2C_FIELD(swing, s32 *, 0) = 2;
        return;
case1_zero:
        play_sound(0x1C2, object + 0x24, 0);
        set_flag(0x5F);
        M2C_FIELD(swing, f32 *, 8) = 0.0f;
        M2C_FIELD(swing, s32 *, 0) = 2;
        return;
case1_six:
        play_sound(0x1C1, object + 0x24, 0);
        set_flag(0x60);
        M2C_FIELD(swing, f32 *, 8) = 0.0f;
        M2C_FIELD(swing, s32 *, 0) = 2;
        return;
    case 2:
        newAngle = M2C_FIELD(swing, f32 *, 8) - (gFrameDelta * *(f32 *)0x2037B4);
        angleLimit = *(f32 *)0x2037B8;
        M2C_FIELD(swing, f32 *, 8) = newAngle;
        if (newAngle < angleLimit) {
            M2C_FIELD(swing, f32 *, 8) = angleLimit;
            M2C_FIELD(swing, s32 *, 0) = 3;
        }
        build_matrix(object + 0x18, localMatrix, object + 0x24);
        if (M2C_FIELD(object, f32 *, 0x18) == 0.0f) {
            build_z_rotation_matrix(-M2C_FIELD(swing, f32 *, 8));
            multiply_3x4_matrices(&gZRotationMatrix, localMatrix, object + 0x34);
        } else {
            build_yaw_matrix(M2C_FIELD(swing, f32 *, 8));
            multiply_3x4_matrices(&gYawMatrix, localMatrix, object + 0x34);
        }
        break;
    }
}

