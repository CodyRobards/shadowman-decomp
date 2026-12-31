typedef struct ShakeParam579CC {
    s32 type;
    s32 unk04;
    s32 subType;
    u8 pad0C[0xC];
    f32 magnitude;
    u8 pad1C[8];
    union {
        f32 cameraZDelta;
        s32 cameraZDeltaBits;
    } delta;
} ShakeParam579CC;
typedef struct ShakeObject579CC {
    u8 pad00[0x24];
    f32 position[3];
    u8 pad30[0x3C];
    ShakeParam579CC *param;
} ShakeObject579CC;
typedef struct ShakeEntry579CC {
    u8 pad00[8];
    ShakeObject579CC *object;
} ShakeEntry579CC;
typedef struct ShakeCamera579CC {
    u8 pad00[0x24];
    f32 x;
    f32 y;
    f32 z;
} ShakeCamera579CC;
extern ShakeCamera579CC gCamera;
extern s32 D_8007BE5C;
extern void add_camera_shake(f32, void *, s32, s32);

/**
 * Camera behaviour step, called through a table, for an object whose
 * parameter block (object +0x6C) is type 3. In camera mode 0 it folds the
 * parameter's pending +0x24 value into the camera z position and clears
 * it; then, in any nonzero mode (or after that fold), it shakes the
 * camera at the object position when the subfield at +8 is not 1 and
 * the magnitude at +0x18 exceeds the threshold float at 0x2037A4.
 */
void apply_object_camera_param_type3(ShakeEntry579CC *entry) {
    ShakeObject579CC *object = entry->object;
    ShakeParam579CC *param = object->param;
    if (D_8007BE5C == 0 && param->type == 3) {
        gCamera.z = gCamera.z + param->delta.cameraZDelta;
        param->delta.cameraZDeltaBits = 0;
        goto b3;
    } else if (D_8007BE5C != 0) {
b3:
        if (param->type == 3 && param->subType != 1 && *(f32 *)0x2037A4 < __builtin_fabsf(param->magnitude)) {
            add_camera_shake(*(f32 *)0x2037A8, object->position, 0, -1);
        }
    }
}
