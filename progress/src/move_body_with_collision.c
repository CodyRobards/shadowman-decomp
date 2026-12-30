typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    f32 radius;
    Vec3 start;
    Vec3 dir;
    Vec3 vel;
    s32 mode;
    void *params;
    u8 pad30[0x14];
    u16 hit;
    Vec3 pos;
    Vec3 out;
    void *list;
    u8 pad64[4];
} Trace;
typedef struct {
    s32 mode;
    Vec3 off;
    f32 radius;
    s16 kind;
    u8 pad16[0x42];
} Params;
typedef struct { u8 pad0[0x24]; Vec3 pos; u8 pad30[4]; u8 list[4]; } Actor;
typedef struct { u8 pad0[0x3C]; u8 radius; u8 pad3D[0x2F]; } Row;
typedef struct { u8 pad0[0x40]; u8 type; } Ent;
typedef struct { u8 pad0[0x138]; s8 timer; } Act;
extern Actor *gBody;
extern Ent *gActor;
extern const Row gWeaponInfo[];
extern s32 gFrameTicks;
void set_identity_matrix(void *);
void reset_contact_entry_count(void *);
void begin_contact_query(Vec3 *, f32);
void gather_sphere_contacts(Vec3 *, f32);
void sweep_with_collision_response(Trace *, f32);

/**
 * Move the actor body along its velocity (the vector the caller passes in
 * `velocity`, stored in the body record) with a collision sweep. A sphere
 * of radius |velocity|/2 + 225 around the half-step endpoint is queried,
 * then sweep_with_collision_response traces the full step. With no hit the
 * body takes the whole step and the action timer counts down toward 0; on
 * a hit the body stops at the collision position, the velocity's x/z are
 * replaced by the response output, and the timer instead counts up.
 * The identity-matrix build at the top has no reader in this function but
 * is kept as in the original. Returns 0.
 */
s32 move_body_with_collision(void *unused, Act *act, Vec3 *velocity) {
    Trace trace;
    Params sweepParams;
    f32 mtx[4][4];
    Vec3 startPos;
    Vec3 halfStep;
    Vec3 sweepEnd;
    f32 sweepRadius;

    startPos = gBody->pos;
    set_identity_matrix(mtx);
    halfStep.x = velocity->x * 0.5f;
    halfStep.y = velocity->y * 0.5f;
    halfStep.z = velocity->z * 0.5f;
    sweepEnd.x = gBody->pos.x + halfStep.x;
    sweepEnd.y = gBody->pos.y + halfStep.y;
    sweepEnd.z = gBody->pos.z + halfStep.z;
    trace.radius = gWeaponInfo[gActor->type].radius;
    trace.start.x = startPos.x;
    trace.start.y = startPos.y;
    trace.start.z = startPos.z;
    trace.dir.x = velocity->x;
    trace.dir.y = velocity->y;
    trace.dir.z = velocity->z;
    trace.vel.x = velocity->x * (f32)gFrameTicks;
    trace.vel.y = velocity->y * (f32)gFrameTicks;
    trace.vel.z = velocity->z * (f32)gFrameTicks;
    sweepRadius = sqrt(halfStep.x * halfStep.x + halfStep.y * halfStep.y + halfStep.z * halfStep.z) + 225.0;
    trace.mode = 1;
    sweepParams.mode = 1;
    trace.list = gBody->list;
    trace.hit = 0;
    sweepParams.off.x = 0.0f;
    sweepParams.off.y = 140.0f;
    sweepParams.off.z = 0.0f;
    sweepParams.radius = gWeaponInfo[gActor->type].radius;
    sweepParams.kind = 4;
    trace.params = &sweepParams;
    reset_contact_entry_count(gBody->list);
    begin_contact_query(&sweepEnd, sweepRadius);
    gather_sphere_contacts(&sweepEnd, sweepRadius);
    sweep_with_collision_response(&trace, 1.0f);
    if (trace.hit == 0) {
        gBody->pos.x += velocity->x;
        gBody->pos.y += velocity->y;
        gBody->pos.z += velocity->z;
        if (act->timer - gFrameTicks < 0) {
            act->timer = 0;
        } else {
            act->timer -= gFrameTicks;
        }
    } else {
        velocity->x = trace.out.x;
        velocity->z = trace.out.z;
        gBody->pos.x = trace.pos.x;
        gBody->pos.y += velocity->y;
        gBody->pos.z = trace.pos.z;
        act->timer += gFrameTicks;
    }
    return 0;
}
