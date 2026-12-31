typedef struct { f32 x, y, z; } Vec3f;
typedef struct {
    u8 pad00[0x24];
    Vec3f pos;
    u8 pad30[4];
    f32 mtx[9];
} BodyObject;
typedef struct {
    u8 pad00[0x40];
    u8 type;
    u8 pad41[7];
    s32 flags;
    u8 pad4C[0x44];
    u16 sweepGate90;
} ActorState;
typedef struct {
    u8 pad00[0x38];
    f32 height;
    u8 radius;
    u8 pad3D[0x2F];
} WeaponInfoEntry;
void transform_vector(f32, f32, f32, Vec3f *, f32 *);
s32 trace_line_of_sight(Vec3f *, Vec3f *, f32, s32);
extern WeaponInfoEntry gWeaponInfo[];
extern s32 gTraceActive;
extern BodyObject *gBody;
extern s32 gTraceResult;
extern ActorState *gActor;
extern Vec3f gSavedBodyPos;

/**
 * Checks the space ahead of the actor's body with a sphere sweep from its
 * position (raised by the weapon height) along its facing direction for
 * one weapon radius. If the sweep hits something, or actor flag 8 is set,
 * the body position is reverted to the saved position.
 */
void revert_body_pos_if_blocked_ahead(void) {
    Vec3f start;
    Vec3f end;
    f32 radius;

    if (gActor->sweepGate90 != 0) {
        start.x = gBody->pos.x;
        start.z = gBody->pos.z;
        start.y = gBody->pos.y + gWeaponInfo[gActor->type].height;
        radius = gWeaponInfo[gActor->type].radius;
        transform_vector(0.0f, 0.0f, radius, &end, gBody->mtx);
        end.x += start.x;
        end.y += start.y;
        end.z += start.z;
        gTraceActive = 1;
        trace_line_of_sight(&start, &end, radius, 3);
        gTraceActive = 0;
        if (gTraceResult == 1 || (gActor->flags & 8)) {
            gBody->pos = gSavedBodyPos;
        }
    }
}
