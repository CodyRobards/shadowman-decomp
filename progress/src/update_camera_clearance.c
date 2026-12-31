typedef struct {
    u8 pad0[4];
    s16 state;
    u8 pad6[0x10];
    s16 frame;
    u8 pad18[0x16];
    s16 duration;
} MotionState;

typedef struct {
    u8 pad0[0x1C];
    s32 id;
    u8 pad20[4];
    u8 *object;
} ContactSlot;

typedef struct {
    f32 x, y, z;
} Vec3;

extern s32 gInputHeld;
extern u8 gActorSlots[];
extern u8 gMotionAccum[];
extern u8 gContacts[];
extern s32 gTraceResult;
extern s32 gTraceMode;
extern MotionState gCameraMotion;
extern u8 gCamera[];
extern u8 gCameraPos[];
extern f32 gCameraMatrix[][3];
extern s32 gUnderwater;

s32 sound_effect_suppression_active(void);
void func_80109DB4(s32);
void start_motion(void *, void *, s32, s32, s32, s32);
void trace_sweep(void *, Vec3 *, f32);
void call_effect_channel_handler(s32, s32);
void spawn_effect_actor(f32, MotionState *, s32, s32);
void spawn_effect_once(s32, s32);
void sweep_camera_floor(void);
s32 contacts_clear(void);
s32 camera_path_clear(void);
f32 trace_horiz_clearance(void *);
f32 trace_vert_clearance(void *);

/**
 * Keeps the camera motion in step with its surroundings: horizontal and vertical clearance probes
 * restart blocked pan motions, an active contact slot spawns its effects and restarts the motion, and
 * a held input button sweeps forward to start an exit motion when both the camera path and the
 * contacts are clear.
 */
void update_camera_clearance(void)
{
    s32 horiz, vert, i;
    s16 state;
    u8 *camActor;
    u8 *slotFlags, *accumFlags, *exitFlags;
    u8 *contactTable;
    u8 *camBase;
    MotionState *loopAnim, *exitAnim;
    u8 *entry;
    Vec3 input, output;
    f32 (*matrix)[3];
    f32 y, z;
    f32 longLife, shortLife;

    horiz = (s32)trace_horiz_clearance(gCameraPos);
    vert = (s32)trace_vert_clearance(gCameraPos);
    slotFlags = gActorSlots;
    if (*(s32 *)(slotFlags + 8) != 0)
        horiz = 0;
    if (*(s32 *)(slotFlags + 0x18) != 0)
        vert = 0;
    camBase = gCameraPos - 0x24;
    if (*(f32 *)(camBase + 0x10) < 0.0f && gUnderwater != 0)
        start_motion(camBase, &gCameraMotion, 0x2B, 0xA, 0x32, 2);

    if (gCameraMotion.duration >= 0x10) {
        if (horiz == 0 && vert == 0) {
            start_motion(gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
            return;
        }
        state = gCameraMotion.state;
        if (state == 0x17) {
            if (horiz == 0) {
                start_motion(gCamera, &gCameraMotion, 0x19, gCameraMotion.frame, 0x28, 2);
            } else if (vert == 0) {
                start_motion(gCamera, &gCameraMotion, 0x18, gCameraMotion.frame, 0x28, 2);
            }
        } else if (state == 0x18) {
            if (horiz == 0) {
                start_motion(gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
                return;
            }
        } else if (state == 0x19) {
            if (vert == 0) {
                start_motion(gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
                return;
            }
        }
        sweep_camera_floor();
        contactTable = gContacts;
        if (*(s16 *)(contactTable + 0x11E) != 0) {
            i = 0;
            accumFlags = gMotionAccum;
            loopAnim = &gCameraMotion;
            entry = contactTable + 0x108;
            longLife = 30.0f;
            shortLife = 15.0f;
            loop_goto_1:
            {
                ContactSlot *slot = (ContactSlot *)entry;
                if (slot->id == -1 || slot->object == NULL)
                    goto loop_goto_end_1;
                if (slot->object[1] & 0x20) {
                    if (*(s32 *)(accumFlags + 0x14) & 1) {
                        spawn_effect_once(1, 9);
                        spawn_effect_once(1, 0xD);
                        spawn_effect_once(1, 7);
                        spawn_effect_once(1, 0xB);
                    } else {
                        if (sound_effect_suppression_active() == 0) {
                            func_80109DB4(0);
                            call_effect_channel_handler(1, -1000);
                        }
                        spawn_effect_actor(longLife, loopAnim, 9, 0);
                        spawn_effect_actor(longLife, loopAnim, 0xD, 0);
                        spawn_effect_actor(shortLife, loopAnim, 7, 0);
                        spawn_effect_actor(shortLife, loopAnim, 0xB, 0);
                        start_motion(gCamera, loopAnim, 0x12, 0xA, 0x28, 2);
                        return;
                    }
                }
                entry += 0xC;
                i++;
            }
            if (i < 5)
            {
                goto loop_goto_1;
            }
            loop_goto_end_1:;
        }
    }

    if (gInputHeld & 1) {
        exitAnim = &gCameraMotion;
        if (exitAnim->duration >= 2) {
            Vec3 *v = &input;
            matrix = gCameraMatrix;
            input.x = 0.0f;
            input.y = 0.0f;
            input.z = 64.0f;
            y = v->y;
            z = v->z;
            output.x = y * matrix[0][1] + z * matrix[0][2];
            output.y = y * matrix[1][1] + z * matrix[1][2];
            output.z = y * matrix[2][1] + z * matrix[2][2];
            camActor = (u8 *)matrix - 0x34;
            gTraceMode = 3;
            output.x += *(f32 *)(camActor + 0x24);
            output.y += *(f32 *)(camActor + 0x28);
            output.z += *(f32 *)(camActor + 0x2C);
            trace_sweep((u8 *)matrix - 0x10, &output, 1.0f);
            if (gTraceResult == 0) {
                if (camera_path_clear() && contacts_clear())
                    start_motion(camActor, exitAnim, 0x21, 0xA, 0x1E, 2);
            } else if (camera_path_clear() && contacts_clear()) {
                exitFlags = gActorSlots;
                if (*(s32 *)(exitFlags + 8) != 0)
                    start_motion(camActor, exitAnim, 0x4C, 0xA, 0x1E, 2);
                else if (*(s32 *)(exitFlags + 0x18) != 0)
                    start_motion(camActor, exitAnim, 0x4B, 0xA, 0x1E, 2);
                else
                    start_motion(camActor, exitAnim, 0x1B, 0xA, 0x1E, 2);
            }
        }
    }
}
