/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 random_next();
void commit_actor_attack();
/* Actor body transform: rotation angles (pitch, yaw, roll) at +0x18 and
 * world position at +0x24, as in teleport_actor_to_random_spot. */
typedef struct { u8 pad0[0x18]; f32 rotation[3]; f32 position[3]; } TeleportBody;
/* Teleporting actor node (layout as in teleport_actor_to_random_spot,
 * plus homePosition): savedYaw at +0x2C is restored into the body yaw
 * after the attack is committed, attackType at +0x3B starts that attack,
 * position at +0x70 receives the home spot, atRandomSpot (+0x90) is
 * cleared to mark the actor home, teleportTimer (+0xA0) is re-armed, and
 * homePosition (+0xB0) is the saved spot copied into position. */
typedef struct { u8 pad0[0x2C]; u16 savedYaw; u8 pad2E[0xD]; u8 attackType; u8 pad3C[0x34]; f32 position[3]; u8 pad7C[0x14]; u16 atRandomSpot; u8 pad92[0xC]; s16 teleportRange; s16 teleportTimer; u8 padA2[0xE]; f32 homePosition[3]; f32 basePosition[3]; } TeleportActorNode;
extern TeleportBody *gBody;
extern TeleportActorNode *gActor;

/**
 * Teleports the actor back home: clears atRandomSpot, copies the saved
 * homePosition into the actor position, re-arms the teleport timer
 * (15..78 frames), commits the actor's attack, then restores the body
 * yaw to the actor's saved yaw. Counterpart to
 * teleport_actor_to_random_spot, called by update_actor_teleport_state
 * when the actor is away from home and its timer expires.
 */
void teleport_actor_home(void) {
    gActor->atRandomSpot = 0;
    gActor->position[0] = gActor->homePosition[0];
    gActor->position[1] = gActor->homePosition[1];
    gActor->position[2] = gActor->homePosition[2];
    gActor->teleportTimer = (s16) ((random_next() & 0x3F) + 0xF);
    commit_actor_attack(gActor->attackType);
    gBody->rotation[1] = (f32) gActor->savedYaw;
}
