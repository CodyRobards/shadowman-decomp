/* Per-level record in gLevels[]: the stage mode the current level runs under. */
typedef struct {
    u8 pad00[8];
    const s16 mode;
    u8 pad0A[0x2A];
} StageEntry;

/* The two actor slots the player swaps between: the actor object each slot
 * spawned, the actor type id assigned to it, and a flag raised while the slot
 * is mid-swap. */
typedef struct {
    s32 unk00;
    s32 first;         /* actor type id in slot 0 */
    s32 firstBusy;     /* slot 0 is mid-swap */
    u8 pad0C[8];
    s32 second;        /* actor type id in slot 1 */
    s32 secondBusy;    /* slot 1 is mid-swap */
} ActorSlots;
/* Actor type ids waiting to be spawned into slot 0 / slot 1. */
typedef struct { s32 first, second; } ActivePair;
/* Scene request ids pending on channel 0, channel 1 and the shared channel. */
typedef struct { s16 first, second, request; } RequestPair;

void start_motion(void *, void *, s32, s32, s32, s32);
void set_slot_actor(s32, s32);
s32 entity_is_available(s32);
s32 get_state_value(s32);
void request_actor_scene(s32, s32, s32);
void clear_slot_actors(s32);
void restore_slot_actors(s32);
void restore_second_slot_actor(s32, s32);
void restore_first_slot_actor(s32, s32);
void unload_first_slot_actor(s32);
void unload_second_slot_actor(s32);
s32 actor_slot_switch_ready(void);
void load_first_slot_actor(s32);
void load_second_slot_actor(s32);
void start_slot_sound(s32);
void stop_slot_sound(s32);

extern const StageEntry gLevels[];
extern s32 gInputHeld;
extern s32 gInputPressed;
extern ActorSlots gActorSlots;
extern s32 D_8002DBE4;
extern s32 D_8002DBE8;
extern s32 gCameraSlotCounter;
extern ActivePair gQueuedActors;
extern s32 D_80044E88;
extern s16 gQueuedInput;
extern s32 D_800458F0;
extern s32 gLevelId;
extern RequestPair gCameraMotion;
extern u8 gCamera;
extern s32 gUnderwater;
extern s32 gSlotRestoreMotionPending;
extern u8 gFreezeUpdates;

/**
 * Runs the controller handling for the game's two actor slots each frame:
 * keeps the per-slot sounds in sync, spawns actors that were queued while both
 * slots were empty, issues scene requests for the actors sitting in the slots,
 * and turns D-pad presses into loading, restoring or unloading a slot's actor.
 */
void update_actor_slot_input(void) {
    s32 secondId, levelIdx;
    const StageEntry *stages;
    RequestPair *requests;
    
    stages = gLevels;
    levelIdx = gLevelId;

    { if (gLevels[levelIdx].mode == 1 && get_state_value(3)) {
        if (!get_state_value(4)) {
            stop_slot_sound(0);
            stop_slot_sound(1);
        }
        if ((gInputHeld & 0x200) && D_8002DBE4 == 7) {
            start_slot_sound(1);
        } else {
            stop_slot_sound(1);
        }
        if ((gInputHeld & 0x100) && gActorSlots.first == 7) {
            start_slot_sound(0);
        } else {
            stop_slot_sound(0);
        }
    }
    if (D_800458F0 != 0) {
        return;
    } }
    if (gFreezeUpdates == 0) {
        ActorSlots *pending;
        pending = &gActorSlots;
        if (pending->first != 0x1D && pending->second != 0x1D) {
            /* Both slots are free: spawn whatever was queued into them. */
            if (pending->first == -1 && pending->second == pending->first) {
                if (gQueuedActors.first != pending->second) {
                    if (pending->firstBusy == 0 && entity_is_available(gQueuedActors.first)) {
                        set_slot_actor(gQueuedActors.first, 0);
                        request_actor_scene(gQueuedActors.first, 0, 0x14);
                    }
                    gQueuedActors.first = -1;
                }
                if (gQueuedActors.second != -1) {
                    if (D_8002DBE8 == 0 && entity_is_available(gQueuedActors.second)) {
                        set_slot_actor(gQueuedActors.second, 1);
                        request_actor_scene(gQueuedActors.second, 1, 0x14);
                    }
                    D_80044E88 = -1;
                }
            } else {
                /* Something is already in a slot: drop the queued actor ids. */
                gQueuedActors.second = -1;
                gQueuedActors.first = -1;
            }
        }
    }
    if ((gInputPressed & 0x100) && gCameraSlotCounter < 3 && gUnderwater == 0) {
        load_first_slot_actor(1);
    }
    if ((gInputPressed & 0x200) && gCameraSlotCounter < 3) {
        if (gUnderwater != 0) {
            goto check_pending;
        }
        load_second_slot_actor(1);
    }
    /* While D-up is not held, each slot asks for its actor's scene. */
    if (gUnderwater == 0 && !(gInputHeld & 0x800)) {
        if (gActorSlots.first == 6) {
            requests = &gCameraMotion;
            if (requests->request != 0x7F && (gInputPressed & 0x100)) {
                start_motion(&gCamera, requests, 0x7F, 0xA, 0x28, 2);
                start_motion(&gCamera, requests, -1, 0xA, 0x28, 0);
            }
        }
        if (D_8002DBE4 == 6) {
            requests = &gCameraMotion;
            if (requests->request != 0x80 && (gInputPressed & 0x200)) {
                start_motion(&gCamera, requests, 0x80, 0xA, 0x28, 2);
                start_motion(&gCamera, requests, -1, 0xA, 0x28, 1);
            }
        }
        if (gActorSlots.first == 3 && gCameraMotion.first == -1) {
            if (gCameraMotion.request != 0x81) {
                start_motion(&gCamera, &gCameraMotion, 0x100, 0xA, 0x28, 0);
            }
        }
        if (D_8002DBE4 == 3 && gCameraMotion.second == -1) {
            if (gCameraMotion.request != 0x82) {
                start_motion(&gCamera, &gCameraMotion, 0x101, 0xA, 0x28, 1);
            }
        }
    }
check_pending:
    /* Only act on a fresh D-pad press when the game is ready for one. */
    if (!((gQueuedInput | gInputPressed) & 0x700) || !actor_slot_switch_ready()) {
        return;
    }
    if ((u16)gQueuedInput & 0x400) {
        ActorSlots *pending;
        pending = &gActorSlots;
        if (pending->first != -1 || (secondId = pending->second) != pending->first) {
            clear_slot_actors(0);
        } else {
            restore_slot_actors(0);
            if (pending->first == secondId && pending->second == pending->first) {
                restore_second_slot_actor(1, 0);
            }
        }
    }
    if (gInputPressed & 0x200) {
        if (D_8002DBE4 != -1) {
            if (gInputHeld & 0x800) {
                unload_second_slot_actor(0);
            }
        } else {
            restore_second_slot_actor(1, 0);
            if (!(gInputHeld & 0x800)) {
                gSlotRestoreMotionPending = 1;
            }
        }
    }
    if (gInputPressed & 0x100) {
        if (gActorSlots.first != -1) {
            if (gInputHeld & 0x800) {
                unload_first_slot_actor(0);
            }
        } else {
            restore_first_slot_actor(1, 0);
            if (!(gInputHeld & 0x800)) {
                gSlotRestoreMotionPending = 1;
            }
        }
    }
}
