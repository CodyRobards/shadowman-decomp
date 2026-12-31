typedef struct { s32 state; f32 base; s32 dir; s32 angle; } RotState4F;
typedef struct { u8 pad0[0x1C]; f32 baseYaw; u8 pad20[4]; f32 pos[3]; u8 pad30[0x3C]; RotState4F *rotState; } RotObject4F;
typedef struct { u8 pad0[0x14]; f32 angle; u8 pad18[0x10]; u8 soundKind; } RotInfo4F;
typedef struct { u8 pad0[8]; RotObject4F *obj; RotInfo4F *info; u8 pad10[4]; s16 objectType; } RotArg4F;
s32 play_sound(s32, void *, s32);
f32 yaw_between_points(void *, void *);
s32 flag_is_set(s32);
extern s32 gSoundGroupIndex;
extern s32 gLevelId;
extern s32 gCameraPos;
extern u8 D_8007AFE0;

/**
 * Starts a triggered rotating object (dispatched through the object update
 * table). When the object's rotation state is idle (0) — and not suppressed
 * on levels 3/0x13 with sound group 0x10 unless D_8007AFE0 is clear — it
 * records the object's base yaw, plays the rotation sound selected by the
 * info's sound kind and the level (except for type 0x170, handled below),
 * then works out the rotation direction from the camera yaw relative to the
 * base yaw (wrapped by the angle constants at 0x2030F4..0x203100): dir is 1
 * when the wrapped difference is negative, inverted on levels 1 and 0x11.
 * Type 0x170 objects only keep going if story flag 0xA0 is set (and then
 * play sound 0x168); otherwise they drop back to state 0.
 */
void start_object_rotation(RotArg4F *arg0) {
    RotObject4F *obj = arg0->obj;
    RotInfo4F *info = arg0->info;
    RotState4F *rot = obj->rotState;
    s32 sound;
    f32 yawDiff;

    rot->angle = (s32)info->angle;
    if (rot->state == 0 && (!((gLevelId == 0x13 || gLevelId == 3) && gSoundGroupIndex == 0x10) || D_8007AFE0 == 0)) {
        rot->base = obj->baseYaw;
        rot->state = 2;
        if (arg0->objectType != 0x170) {
            if (info->soundKind == 3) {
                sound = 0x14C;
            } else {
                switch (gLevelId) {
                case 1:
                case 3:
                case 0x11:
                case 0x13:
                    sound = 0x1C4;
                    if (info->soundKind != 2) {
                        sound = 0x168;
                    }
                    break;
                default:
                    sound = 0x155;
                    break;
                }
            }
            play_sound(sound, obj->pos, 0);
        }
        yawDiff = yaw_between_points(&gCameraPos, obj->pos) - rot->base;
        if (yawDiff < 0.0f) {
            yawDiff += *(f32 *)0x2030F4;
        }
        if (*(f32 *)0x2030F8 < yawDiff) {
            yawDiff -= *(f32 *)0x2030F8;
        }
        yawDiff -= *(f32 *)0x2030FC;
        if (arg0->objectType == 0x32) {
            yawDiff += *(f32 *)0x203100;
        }
        rot->state = 2;
        rot->dir = 0;
        if (yawDiff < 0.0f) {
            rot->dir = 1;
        }
        if (gLevelId == 1 || gLevelId == 0x11) {
            if (rot->dir != 0) {
                rot->dir = 0;
            } else {
                rot->dir = 1;
            }
        }
        if (arg0->objectType == 0x170) {
            if (flag_is_set(0xA0) == 0) {
                rot->state = 0;
            } else {
                play_sound(0x168, obj->pos, 0);
            }
        }
    }
}
