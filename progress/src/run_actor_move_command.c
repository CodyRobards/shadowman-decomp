/* Actor state (gActor) fields used here: main actor state at +0x3B,
 * a 0/1 flag at +0x98 toggled when move command 2 completes, the move
 * command at +0x9E (-1 idle, picked up by run_actor_move_step), and the
 * yaw saved from the body at +0xB8. */
typedef struct {
    u8 pad0[0x3B];
    u8 actorState;
    u8 pad3C[0x98 - 0x3C];
    u16 toggleFlag;
    u8 pad9A[4];
    s16 moveCommand;
    u8 padA0[0x18];
    f32 savedYaw;
} MoveCommandActor;
typedef struct { u8 pad[0x1C]; f32 yaw; } MoveCommandBody;
extern MoveCommandBody *gBody;
extern MoveCommandActor *gActor;
void update_object_rotation_matrix(void *);
s32 play_actor_anim(s32, s32);
s32 set_state_if_anim_done(s32);
s32 actor_near_body(f32);
void attack_target_if_misaligned(void);
void update_body_movement_toward_target(void);

/**
 * Run one frame of the actor's current move command (gActor->moveCommand,
 * dispatched while the actor is in state 2). Restores the body yaw from
 * the saved yaw and rebuilds its rotation matrix, then: commands 1, 2, 3
 * and 5 play animations 1, 3, 2 and 5 (command 2 also toggles toggleFlag)
 * and return the command to -1 once the animation finishes; commands 0
 * (animation 5) and 4 instead move toward the target, attacking if
 * misaligned, until the body is near the target, which also ends the
 * command.
 */
void run_actor_move_command(void) {
    gBody->yaw = gActor->savedYaw;
    update_object_rotation_matrix(gBody);
    switch (gActor->moveCommand) {
    case 5:
        play_actor_anim(5, 100);
        if ((u8)set_state_if_anim_done(gActor->actorState) == 1) {
            gActor->moveCommand = -1;
        }
        break;
    case 2:
        play_actor_anim(3, 100);
        if ((u8)set_state_if_anim_done(gActor->actorState) == 1) {
            if (gActor->toggleFlag == 0) {
                gActor->toggleFlag = 1;
            } else {
                gActor->toggleFlag = 0;
            }
            gActor->moveCommand = -1;
        }
        break;
    case 1:
        play_actor_anim(1, 100);
        if ((u8)set_state_if_anim_done(gActor->actorState) == 1) {
            gActor->moveCommand = -1;
        }
        break;
    case 3:
        play_actor_anim(2, 100);
        if ((u8)set_state_if_anim_done(gActor->actorState) == 1) {
            gActor->moveCommand = -1;
        }
        break;
    case 0:
        play_actor_anim(5, 100);
        /* fallthrough */
    case 4:
        if ((u8)actor_near_body(*(f32 *)0x2153B8) == 1) {
            gActor->moveCommand = -1;
        } else {
            attack_target_if_misaligned();
            update_body_movement_toward_target();
        }
        break;
    }
}
