s32 send_audio_sound_request(s32, s32, s32, s32);
s32 play_sound(s32, s32 *, s32);
s32 play_sound_at(void *, s32, s32);
s32 invoke_callback_on_flagged_objects(s32, s32, s32 *);
s32 set_flag(s32);
s32 flag_is_set(s32);
extern s32 D_24BC14;
extern s32 gObjectTriggerFired;
extern void *gObjectListHeads;
extern s32 gCameraPos;
typedef struct { unsigned char pad_0[28]; float rotationY; unsigned char pad_20[72]; void *drivenHolder; unsigned char pad_6C[14]; short behaviourId; } __repair_record_temp_s0;
/**
 * Per-frame update for a triggered object (the actor node at entry+8).
 * Runs while the object's behaviour id (+0x7A) is 1 or global flag 0xA4
 * is set, and sets that flag. The first time it runs (gObjectTriggerFired
 * latch clear) it plays the trigger sounds at the camera and at the
 * object's position (+0x24), then invokes the callback at 0x24BC14 on
 * the flagged objects (mask 2) of the list headed by gObjectListHeads.
 * Every run it then wraps the object's rotationY (+0x1C) into range --
 * adding a step until it reaches the minimum at 0x202E88, then subtracting
 * whole periods (0x202E90) -- and tilts the driven object (reached via
 * object+0x68, then +0x10) by writing its +0x18 field with the constant
 * at 0x202E94 while rotationY is positive, or 0.0f otherwise.
 * The float constants at 0x202E88..0x202E94 are genuine ROM addresses.
 */
void trigger_sounds_and_tilt_driven_object(void *entry) {
    f32 __repair_fzero = 0.0f;

    s32 *triggerFiredLatch;
    f32 wrapMinimum;
    f32 wrapPeriod;
    f32 rotationY;
    void *object;
    void *drivenObject;
    object = (*(void **)((char *)(entry) + 8));
    if (((((__repair_record_temp_s0*)object)->behaviourId) == 1) || (flag_is_set(0xA4) != 0)) {
        set_flag(0xA4);
        triggerFiredLatch = &gObjectTriggerFired;
        if ((*triggerFiredLatch) == 0) {
            send_audio_sound_request(0x1E, 0x1D, 1, 0x7F);
            play_sound(0xF5, &gCameraPos, 0);
            play_sound_at(object + 0x24, 0x7F, 0x17C);
            (*triggerFiredLatch) = 1;
            invoke_callback_on_flagged_objects(((struct { u8 pad[0x10]; struct { s32 unk0; } *unk10; } *)gObjectListHeads)->unk10->unk0, 2, &D_24BC14);
        }
        rotationY = (((__repair_record_temp_s0*)object)->rotationY);
        wrapMinimum = *(f32 *)0x202E88;
        drivenObject = (*(void **)((char *)((((__repair_record_temp_s0*)object)->drivenHolder)) + 0x10));
        if (rotationY < wrapMinimum) {
            do {
                rotationY += *(f32 *)0x202E8C;
                (((__repair_record_temp_s0*)object)->rotationY) = rotationY;
            } while (rotationY < wrapMinimum);
            rotationY = (((__repair_record_temp_s0*)object)->rotationY);
        }
        wrapPeriod = *(f32 *)0x202E90;
        rotationY = (((__repair_record_temp_s0*)object)->rotationY);
        if (wrapPeriod < rotationY) {
            do {
                rotationY -= wrapPeriod;
                (((__repair_record_temp_s0*)object)->rotationY) = rotationY;
            } while (wrapPeriod < rotationY);
        }
        if (0.0f < (((__repair_record_temp_s0*)object)->rotationY)) {
            (*(f32 *)((char *)(drivenObject) + 0x18)) = (f32) *(f32 *)0x202E94;
        } else {
            (*(f32 *)((char *)(drivenObject) + 0x18)) = 0.0f;
        }
    }
}
