typedef struct { f32 x, y, z; } AimVec71C9C;
typedef struct { u8 pad00[0x44]; u32 flags; u8 pad48[0x24]; f32 attackTimer; } ActorAim71C9C;
typedef struct { u8 pad00[0x24]; AimVec71C9C pos; u8 pad30[4]; f32 rotationMatrix[9]; } BodyAim71C9C;
extern BodyAim71C9C *gBody;
extern AimVec71C9C gAimOrigin;
extern AimVec71C9C gAttackAimTarget;
extern ActorAim71C9C *gActor;
void transform_vector(f32, f32, f32, void *, void *);
void record_actor_aim_points(AimVec71C9C, AimVec71C9C, f32);
void set_actor_state(u8);

/**
 * Aim-and-record variant used through the actor behaviour table: while the
 * actor's attack timer (+0x6C) still holds its default constant, build the
 * aim origin (body position raised by aimHeight) and the aim target (the
 * body-space offset (bodyOffsetX, 0, bodyOffsetZ) rotated by the body's
 * rotation matrix, added to the origin), then record both points. Otherwise
 * reset the attack timer to the default, clear flag bit 0x400 (aim points
 * recorded) and switch the actor to fallbackState. Returns the attack timer.
 */
f32 record_actor_aim_from_body_offset(f32 bodyOffsetX, f32 aimHeight, f32 bodyOffsetZ, u8 fallbackState) {
    f32 attackTimer = gActor->attackTimer;
    if (attackTimer == *(f32 *)0x213FCC) {
        gAimOrigin.x = gBody->pos.x;
        gAimOrigin.y = gBody->pos.y + aimHeight;
        gAimOrigin.z = gBody->pos.z;
        transform_vector(bodyOffsetX, 0.0f, bodyOffsetZ, &gAttackAimTarget, gBody->rotationMatrix);
        gAttackAimTarget.x = gAimOrigin.x + gAttackAimTarget.x;
        gAttackAimTarget.y = gAimOrigin.y + gAttackAimTarget.y;
        gAttackAimTarget.z = gAimOrigin.z + gAttackAimTarget.z;
        attackTimer = gActor->attackTimer;
        record_actor_aim_points(gAimOrigin, gAttackAimTarget, *(f32 *)0x213FD0);
    } else {
        gActor->attackTimer = *(f32 *)0x213FCC;
        gActor->flags &= ~0x400;
        set_actor_state(fallbackState);
    }
    return attackTimer;
}
