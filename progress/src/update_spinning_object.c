typedef struct { u32 state; f32 speed; u8 active; u8 dir; u8 padA[2]; void *sound; } Spin_80251958;
typedef struct { u8 pad0[0x1C]; f32 angle; u8 pad20[4]; u8 pos[0x48]; Spin_80251958 *spin; u8 pad70[0xA]; s16 trigger; } Obj_80251958;
typedef struct { u8 pad0[8]; Obj_80251958 *obj; } Task_80251958;
void *play_sound_at(void *, s32, s32);
void stop_sound(void *);
extern f32 gFrameDelta;

/**
 * Per-frame step for a spinning object.
 * State 0: take the spin direction from the trigger, start at the
 * initial speed (ROM float at 0x203298), mark active and play the
 * looping spin sound (id 0x192) at the object's position, then fall
 * through into state 2.
 * State 2: rotate the angle by speed * frameDelta in the spin
 * direction, wrapping by a full turn (0x20329C); a trigger value of
 * 1 moves to the spin-down state.
 * State 3: keep rotating (wrap constant 0x2032A0) while speed decays
 * by 0x2032A4 each frame toward the minimum 0x2032A8; below the stop
 * threshold 0x2032AC the spin is inactive, and at minimum speed it
 * ends (state 1) and stops its sound.
 */
void update_spinning_object(Task_80251958 *task) {
    Obj_80251958 *obj;
    Spin_80251958 *spin;
    f32 angle;
    f32 fullTurn;
f32 __repair_phase_full;
    f32 minSpeed;
    f32 angle3;
    obj = task->obj;
    spin = obj->spin;

    switch (spin->state) {
    case 0:
        {
          __typeof__((obj->trigger == 1) + 0) direction = obj->trigger == 1;
          f32 initialSpeed = *(f32 *)0x203298;
          spin->dir = direction;
          obj->trigger = 0;
          spin->state = 2;
          spin->speed = initialSpeed;
          spin->active = 1;
        }
        spin->sound = play_sound_at(obj->pos, 0x7F, 0x192);
    case 2:
        if (spin->dir) {
            obj->angle += spin->speed * gFrameDelta;
        } else {
            obj->angle -= spin->speed * gFrameDelta;
        }
        angle = obj->angle;
        fullTurn = *(f32 *)0x20329C;
        if (fullTurn <= angle) {
            obj->angle = angle - fullTurn;
        }
        do { angle3 = obj->angle; } while (0);
        if (angle3 < 0.0f) {
            obj->angle = ((angle3)) + ((fullTurn));
        }
        if (obj->trigger == 1) {
            spin->state = 3;
        }
        break;
    case 3:
        if (spin->dir) {
            obj->angle += spin->speed * gFrameDelta;
        } else {
            obj->angle -= spin->speed * gFrameDelta;
        }
        angle = obj->angle;
        __repair_phase_full = *(f32 *)0x2032A0;
        if (__repair_phase_full <= angle) {
            obj->angle = angle - __repair_phase_full;
        }
        if (obj->angle < 0.0f) {
            obj->angle += __repair_phase_full;
        }
        spin->speed -= *(f32 *)0x2032A4;
        minSpeed = *(f32 *)0x2032A8;
        if (spin->speed < minSpeed) {
            spin->speed = 0.0f;
        }
        if (spin->speed < *(f32 *)0x2032AC) {
            spin->active = 0;
            if (spin->speed < minSpeed) {
                spin->state = 1;
                stop_sound(spin->sound);
                spin->sound = 0;
            }
        }
        break;
    }
}
