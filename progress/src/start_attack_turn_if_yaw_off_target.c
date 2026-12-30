f32 get_actor_yaw_difference();
void commit_actor_attack(u8);
f32 absolute_yaw_difference(f32, f32);
void turn_body_yaw(f32);
extern ShadowmanActorBody *gBody;
extern S_D_80075568_Layout gCamera;

/* Actor node fields this attack-start helper uses (same layout as the
 * header's ShadowmanActorNode, plus the s8 turnStep at +0x5C that
 * commit_actor_attack writes):
 *   savedYaw    +0x2C u16 yaw captured earlier
 *   attackType  +0x3B byte handed to commit_actor_attack
 *   flags44     +0x44 bitfield; bit 0x40 set here selects the alternate
 *               yaw tolerance in commit_actor_attack
 *   turnStep    +0x5C s8 per-tick body-yaw turn in degrees
 *   position    +0x70 aim target commit_actor_attack aims the body at */
typedef struct {
    u8 pad00[0x2C];
    u16 savedYaw;
    u8 pad2E[0xD];
    u8 attackType;
    u8 pad3C[8];
    s32 flags44;
    u8 pad48[0x14];
    s8 turnStep;
    u8 pad5D[0x13];
    f32 position[3];
} ActorAttackTurnNode;

extern ActorAttackTurnNode *gActor;

/**
 * Start an attack turn if the actor is not facing its target yaw.
 * Computes the wrapped yaw difference (body yaw minus the actor's +0x84
 * target yaw, normalized to 0..360 by get_actor_yaw_difference); when it
 * falls outside the acceptable band (RO-data limits at 0x214260/0x214264),
 * the camera position is copied into the actor's aim position, flag 0x40
 * is set, the attack is committed (aiming the body at that position), and
 * the body yaw is turned by the actor's turnStep. Called right after
 * play_actor_anim at the start of an attack.
 */
void start_attack_turn_if_yaw_off_target(void) {
    f32 yawDifference = get_actor_yaw_difference();
    ActorAttackTurnNode *actor;

    if (yawDifference < *(f32 *)0x214260 || *(f32 *)0x214264 < yawDifference) {
        actor = gActor;
        actor->flags44 |= 0x40;
        actor->position[0] = gCamera.pos.x;
        actor->position[1] = gCamera.pos.y;
        actor->position[2] = gCamera.pos.z;
        commit_actor_attack(actor->attackType);
        absolute_yaw_difference(gBody->rotation[1], (f32)gActor->savedYaw);
        turn_body_yaw((f32)gActor->turnStep);
    }
}
