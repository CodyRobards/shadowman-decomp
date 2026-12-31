typedef struct { f32 x, y, z; } Vec3f;
typedef struct { u8 pad0[0xD]; u8 unkD; u8 padE[0x1A]; f32 radius; u8 pad2C[0x40]; } EntityType;
typedef struct {
  u8 pad0[0x2C]; s16 unk2C; u8 pad2E[0xD]; u8 mode; u8 unk3C; u8 pad3D; s8 unk3E; u8 pad3F;
  u8 type; u8 pad41[3]; s32 flags; s32 flags2; s8 reactionCooldown; u8 pad4D; s8 hitCount; u8 pad4F[5];
  s8 unk54; u8 pad55[7]; u8 unk5C; u8 pad5D[0x23]; f32 unk80;
} ActorState;
typedef struct {
  u8 pad0[0xC]; Vec3f vel; Vec3f rot; Vec3f pos; u8 pad30[0x3C]; ActorState *state; u8 pad70; s8 team;
} ActorObject;
typedef struct ActorNode { struct ActorNode *next; s32 unk4; ActorObject *obj; } ActorNode;
void calc_angles_to_target(Vec3f *, Vec3f *, f32 *);
void build_yaw_matrix(f32);
void transform_vector(f32, f32, f32, f32 *, void *);
extern EntityType gWeaponInfo[];
extern u8 gYawMatrix[];
extern ActorNode ***gTeamListHeads;
extern ActorObject *gBody;
extern ActorState *gActor;

/**
 * Resolves the melee exchange between the body and every other actor in the body's team list. It
 * returns unless the body's own state is in a mode that can act and its entity type has a collision
 * radius, then walks the list for an actor inside twice that radius; for a candidate it orders the
 * two states so the one with the larger float at 0x80 takes the hit (unless the other actor is in
 * state 3), checks that state can be struck, and inside the actual reach records the hit (bumps its
 * hit counter and sets its hit flag) while kicking the body with a four-unit velocity impulse built
 * from the yaw to the other actor, turned 90 degrees sideways when the target sits behind the body.
 * Once a flagged victim has taken more than 50 hits and its reaction cooldown is clear, that state
 * is also dropped into mode 5 with a 75-tick cooldown, a yaw of the other actor's facing plus or
 * minus 90 degrees, a signed speed from the body's entity type, and a cleared hit counter.
 */
void resolve_melee_hits(void)
{
  f32 angles[3];
  f32 velocity[3];
  ActorState *attacker;
  ActorState *victim;
  ActorState *otherState;
  ActorObject *actor;
  ActorNode *node;
  u32 reactionYaw;
  f32 reach;
  f32 reachSq;
  f32 dx;
  f32 dy;
  f32 dz;
  f32 distSq;
  f32 relYaw;
f32 __repair_phase_t;

  attacker = gBody->state;
  if (attacker->mode == 3 || attacker->mode == 0xF || attacker->mode == 0) return;
  if (!(attacker->flags2 & 0x2000)) {
    if (!(attacker->flags & 0x80) || (attacker->flags2 & 0x80) || attacker->mode == 0x10 || attacker->mode == 6 || attacker->mode == 0xE || attacker->mode == 0xD || attacker->mode == 9 || gWeaponInfo[attacker->type].radius == 0.0f) return;
  }
  for (node = *gTeamListHeads[gBody->team]; node != NULL; node = node->next) {
    if (node->next == NULL) break;
    actor = node->obj;
    otherState = actor->state;
    if (actor == gBody) continue;
    if (otherState->mode == 0 || otherState->mode == 3) continue;
    if (!(otherState->flags & 0x80) || (otherState->flags2 & 0x80)) continue;
    reach = gWeaponInfo[otherState->type].radius;
    if (!(reach > 0.0f)) continue;
    reach *= 2.0f;
    reachSq = reach * reach;
    dx = actor->pos.x - gBody->pos.x;
    dy = actor->pos.y - gBody->pos.y;
    dz = actor->pos.z - gBody->pos.z;
    distSq = dx * dx + dy * dy + dz * dz;
    if (otherState->flags2 & 0x2000) reachSq *= 1.5f;
    if (distSq <= reachSq) {
      victim = otherState;
      if (victim->unk3C != 3 && attacker->unk80 > victim->unk80) {
        attacker = victim;
        victim = gBody->state;
      }
      if (victim->mode == 3 || victim->mode == 0xF || victim->mode == 0 || victim->mode == 0xE || victim->mode == 0xD) return;
      if (!(victim->flags2 & 0x2000) && (victim->mode == 9 || victim->mode == 6)) return;
      if (attacker->unk3C == 3 && victim->unk3C == 3 && !(attacker->flags & 0x1000) && !(victim->flags & 0x1000)) return;
      if (!(victim->flags & 0x1000) && victim->unk3C == 3) return;
      reach = gWeaponInfo[victim->type].radius;
      if (distSq < reach * reach) {
        victim->hitCount++;
        victim->flags |= 0x20;
        calc_angles_to_target(&gBody->pos, &actor->pos, angles);
        relYaw = gBody->rot.y - angles[1];
        relYaw += 180.0f;
        if (relYaw < 0.0f) relYaw += 360.0f;
        if (relYaw > 360.0f) relYaw -= 360.0f;
        if (relYaw > 140.0f && relYaw < 220.0f) {
          if (relYaw > 180.0f) angles[1] -= 90.0f;
          else angles[1] += 90.0f;
        }
        build_yaw_matrix(angles[1]);
        transform_vector(0.0f, 0.0f, -4.0f, velocity, gYawMatrix);
        gBody->vel.x = velocity[0];
        gBody->vel.y = velocity[1];
        gBody->vel.z = velocity[2];
        if ((victim->flags & 8) && victim->hitCount > 0x32 && victim->reactionCooldown == 0) {
          victim->reactionCooldown = 0x4B;
          __repair_phase_t = actor->rot.y;
          if (__repair_phase_t - angles[1] + 180.0f > 180.0f) {
            __repair_phase_t += 90.0f;
            victim->unk5C = gWeaponInfo[gActor->type].unkD;
          } else {
            __repair_phase_t -= 90.0f;
            victim->unk5C = -gWeaponInfo[gActor->type].unkD;
          }
          if (__repair_phase_t < 0.0f) __repair_phase_t += 360.0f;
          if (__repair_phase_t > 360.0f) __repair_phase_t -= 360.0f;
          reactionYaw = __repair_phase_t;
          victim->unk54 = 0x1E;
          victim->unk3E = 0x28;
          victim->mode = 5;
          victim->unk2C = reactionYaw;
          victim->hitCount = 0;
          victim->flags &= ~0x40;
        }
      }
    }
  }
}
