typedef struct {
    u8 pad00[0x18];
    f32 unk18;
    f32 unk1C;
    u8 pad20[0x24 - 0x20];
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    u8 pad30[0x34 - 0x30];
    f32 unk34[9];
    u8 pad58[0x6C - 0x58];
    s32 *unk6C;
    u8 pad70[0x7A - 0x70];
    s16 unk7A;
} Actor;
typedef struct {
    u8 pad00[8];
    Actor *unk8;
    u8 *unkC;
} Arg;

s32 queue_sound();
s32 sound_effect_suppression_active();
s32 play_sound();
s32 update_object_rotation_matrix();
s32 evaluate_animation_set();
s32 start_motion();
s32 set_slot_actor();
s32 *spawn_object();
s32 update_active_camera();
s32 get_state_value();
s32 call_effect_channel_handler();
s32 set_flag();
s32 flag_is_set();
s32 spawn_activation_burst_particle();
s32 clear_slot_actors();
extern u8 D_203AEC[];
extern s32 gInputPressed;
extern s32 gCameraSnapFrames;
extern s32 gCameraSlotCounter;
extern s32 gSavedCameraSlotCounter;
extern Actor gCameraMotion;
extern Actor gCamera;
extern s32 gLevelGaugePart2NearCount;
extern u8 D_8007DB9B;

#define K_202EC4 (*(f32 *)0x202EC4)
#define K_202EC8 (*(f32 *)0x202EC8)
#define K_202ECC (*(f32 *)0x202ECC)
#define K_202ED0 (*(f32 *)0x202ED0)
#define K_202ED4 (*(f32 *)0x202ED4)

/**
 * Object behaviour: on the first update it spawns a type-5 companion object above the actor when its
 * activation flag is set. Each frame it measures the squared distance to the camera, and while the
 * player presses the action button in range it shows status text, or - when the actor is unactivated
 * and state value 8 is at least 100 - runs the scripted event: set the flag, adjust state, burst a
 * particle, play text and sound, move the camera to the actor's facing and start camera motion 0x7E.
 */
void update_object_trigger(Arg *ctx)
{
    Actor *obj;
    Actor *camera;
    s32 *objState;
    f32 *vec;
    f32 *mat;
    f32 tmpVec[3];
    f32 spawnPos[3];
    f32 fwdLocal[3];
    f32 offX;
    f32 offY;
    f32 offZ;
    f32 fwdX;
    f32 localY;
    f32 localZ;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distSq;
    u16 owner;


    obj = ctx->unk8;
    objState = obj->unk6C;
    if (*objState == 0) {
        *objState = 1;
        if (flag_is_set(obj->unk7A + 0x22) != 0) {
            tmpVec[0] = 0.0f;
            tmpVec[1] = K_202EC4;
            tmpVec[2] = K_202EC8;
            vec = tmpVec;
            localY = vec[1];
            localZ = vec[2];
            mat = obj->unk34;
            offX = (localY * mat[1]) + (localZ * mat[2]);
            spawnPos[0] = offX;
            offY = (localY * mat[4]) + (localZ * mat[5]);
            spawnPos[1] = offY;
            offZ = (localY * mat[7]) + (localZ * mat[8]);
            spawnPos[2] = offZ;
            spawnPos[0] = offX + ((f32 *)obj)[0];
            spawnPos[1] = offY + ((f32 *)obj)[1];
            spawnPos[2] = offZ + ((f32 *)obj)[2];
            *(s32 **)((s8 *)spawn_object(spawnPos, &obj->unk18, 5, 0, 0, D_203AEC) + 0xC) = (s32 *)(D_203AEC - 0xDC);
        }
    }

    camera = &gCamera;
    dx = obj->unk24 - camera->unk24;
    dy = obj->unk28 - camera->unk28;
    dz = obj->unk2C - camera->unk2C;
    distSq = (dx * dx + dy * dy) + dz * dz;
    if (sound_effect_suppression_active() != 0) {
        return;
    }
    if ((gInputPressed & 0x400) && (D_8007DB9B == 0)) {
        if (get_state_value(0) == 0x2710) {
            return;
        }
        owner = (u16)obj->unk7A;
        if ((u32)(owner - 1) >= 5U) {
            return;
        }
        if (distSq < K_202ECC) {
            if (flag_is_set((s16)owner + 0x22) != 0) {
                queue_sound(0x55, 0x3F, 0x7FFF);
            } else if (get_state_value(8) >= 0x64) {
                fwdLocal[0] = 0.0f;
                fwdLocal[1] = 0.0f;
                fwdLocal[2] = K_202ED0;
                set_flag(obj->unk7A + 0x22);
                call_effect_channel_handler(8, -0x64);
                call_effect_channel_handler(0, 0x3E8);
                call_effect_channel_handler(1, 0x2710);
                spawn_activation_burst_particle(&obj->unk24);
                clear_slot_actors(1);
                queue_sound(0x54, 0x3F, 0x7FFF);
                play_sound(0x17A, &camera->unk24, 0);
                gCameraSnapFrames = 1;
                gSavedCameraSlotCounter = gCameraSlotCounter;
                gCameraSlotCounter = 5;
                mat = obj->unk34;
                fwdX = (fwdLocal[0] * mat[0]) + (fwdLocal[1] * mat[1]) + (fwdLocal[2] * mat[2]);
                tmpVec[0] = fwdX;
                vec = tmpVec;
                vec[1] = (fwdLocal[0] * mat[3]) + (fwdLocal[1] * mat[4]) + (fwdLocal[2] * mat[5]);
                vec[2] = (fwdLocal[0] * mat[6]) + (fwdLocal[1] * mat[7]) + (fwdLocal[2] * mat[8]);
                camera->unk24 = obj->unk24 + fwdX;
                camera->unk2C = obj->unk2C + tmpVec[2];
                camera->unk1C = obj->unk1C;
                update_object_rotation_matrix(&gCamera);
                evaluate_animation_set(&gCamera, &gCameraMotion);
                update_active_camera();
                start_motion(&gCamera, &gCameraMotion, 0x7E, 0xA, 0x28, 2);
                set_slot_actor(5, 0);
            } else {
                queue_sound(0x53, 0x3F, 0x7FFF);
            }
        }
    }
    if (distSq < K_202ED4) {
        gLevelGaugePart2NearCount += 1;
        if (flag_is_set(0x28) == 0) {
            queue_sound(0x52, 0x3F, 0x7FFF);
            set_flag(0x28);
        }
    }
}
