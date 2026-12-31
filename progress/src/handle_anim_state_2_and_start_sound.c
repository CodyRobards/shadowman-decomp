typedef struct { char pad40[0x40]; unsigned char soundClass; char pad41[0x15]; signed char animState; char pad57[0x59]; float savedPosX; } ActorSoundView;
typedef struct { char pad[0x10]; int unk10; } BodySoundView;
extern ActorSoundView *gActor;
extern BodySoundView *gBody;
extern void forward_actor_sound_command(int, ActorSoundView *, BodySoundView *);
/**
 * Reaction-entry helper for the current actor (called from apply_actor_damage's
 * death cleanup, process_actor_damage_reaction and the wander state in
 * update_actor_aim_behaviour). If the actor's animState (+0x56, the -1/0/1/2 state
 * play_actor_state_animation plays) is 2, it zeroes the body word at +0x10 and
 * resets the actor's saved position X (+0xB0) to a ROM float constant. Then,
 * unless the actor's sound-class byte (+0x40) is 0x38 (no sound node), it sends
 * command 1 to manage_actor_sound_node via forward_actor_sound_command to
 * start or refresh the actor's sound node.
 */
void handle_anim_state_2_and_start_sound(void) {
    switch (gActor->animState) {
    case -1:
    case 0:
    case 1:
        break;
    case 2:
        gBody->unk10 = 0;
        gActor->savedPosX = *(float *)0x214150;
        break;
    }
    if (gActor->soundClass != 0x38) {
        forward_actor_sound_command(1, gActor, gBody);
    }
}
