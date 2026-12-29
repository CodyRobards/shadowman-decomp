/* Per-slot camera motion state: pendingFirst/pendingSecond hold an unqueued request. */
typedef struct {
    u8 pad_000[0x14C];
    s32 pendingFirst;
    u8 pad_150[0xBC];
    s32 pendingSecond;
} TransitionState;

/* Camera motion controller: state points at the shared TransitionState. */
typedef struct {
    u8 pad_00[0x44];
    TransitionState *state;
} TransitionRequest;

extern s32 D_80044FB8;
extern TransitionRequest gCameraMotion;
extern S_D_80075568_Layout gCamera;
void start_motion(void *, void *, s32, s32, s32, s32);

#define REQUEST(id, channel) start_motion(&gCamera, &gCameraMotion, (id), 10, duration, (channel))

/**
 * Queues the camera motion for actorId on the given slot (0 = first, 1 = second): it clears
 * that slot's pending request and asks start_motion for the motion id chosen below, passing
 * duration straight through as the motion's length. Actor ids 7 and 25 switch to a second
 * pair of motion ids while D_80044FB8 is set, and every unrecognised id (including -1) just
 * clears the slot and requests motion -1.
 */
void request_actor_scene(s32 actorId, s32 slot, s32 duration)
{
    /* Camera motion ids per actor id. jtbl_218208 is not in a loaded ROM part, so the
       actor id -> arm mapping below is not byte-verified. */
    switch (actorId) {
    case 7: case 25:
        if (D_80044FB8 != 0) {
            if (slot == 0) {
                gCameraMotion.state->pendingFirst = 0;
                REQUEST(0xD4, 0);
            } else {
                gCameraMotion.state->pendingSecond = 0;
                REQUEST(0xC8, 1);
            }
        } else if (slot == 0) {
            REQUEST(0xD6, 0);
        } else {
            REQUEST(0xCA, 1);
        }
        break;
    case 11:
        if (slot == 0) {
            REQUEST(0xE0, 0);
        } else {
            REQUEST(0xE2, 1);
        }
        break;
    case 26:
        if (slot == 0) {
            REQUEST(0xE6, 0);
        } else {
            REQUEST(0xE8, 1);
        }
        break;
    case 30:
        if (slot == 0) {
            REQUEST(0xEA, 0);
        } else {
            REQUEST(0xED, 1);
        }
        break;
    case 13:
        if (slot == 0) {
            REQUEST(0xF6, 0);
        } else {
            REQUEST(0xF9, 1);
        }
        break;
    case 12:
        if (slot == 0) {
            REQUEST(0xF0, 0);
        } else {
            REQUEST(0xF3, 1);
        }
        break;
    case 18:
        if (slot == 0) {
            REQUEST(0xFC, 0);
        } else {
            REQUEST(0xFE, 1);
        }
        break;
    case 3:
        if (slot == 0) {
            REQUEST(0x100, 0);
        } else {
            REQUEST(0x101, 1);
        }
        break;
    case 2:
        if (slot == 0) {
            REQUEST(0xC0, 0);
        } else {
            REQUEST(0xC1, 1);
        }
        break;
    case 10:
        if (slot == 0) {
            REQUEST(0x106, 0);
        } else {
            REQUEST(0x107, 1);
        }
        break;
    case 14:
        if (slot == 0) {
            REQUEST(0x108, 0);
        } else {
            REQUEST(0x109, 1);
        }
        break;
    case 9:
        if (slot == 0) {
            REQUEST(0x10C, 0);
        } else {
            REQUEST(0x10D, 1);
        }
        break;
    case 6:
        if (slot == 0) {
            REQUEST(0x10A, 0);
        } else {
            REQUEST(0x10B, 1);
        }
        break;
    case -1:
    default:
        if (slot != 0) {
            gCameraMotion.state->pendingSecond = 0;
        } else {
            gCameraMotion.state->pendingFirst = 0;
        }
        REQUEST(-1, slot);
        break;
    }
}
#undef REQUEST
