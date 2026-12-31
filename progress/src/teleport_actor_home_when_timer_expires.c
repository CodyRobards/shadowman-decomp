/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 random_next();
s32 commit_actor_attack(u8, void *);
/* The actor node as seen here: attackType at +0x3B is passed to
 * commit_actor_attack, position at +0x70 receives the savedPosition
 * triple at +0xB0 when the timer expires, and teleportTimer at +0xA0
 * is the countdown (loaded as u16, tested sign-extended). */
typedef struct {
    u8 pad00[0x3B];
    u8 attackType;
    u8 pad3C[0x70 - 0x3C];
    f32 position[3];
    u8 pad7C[0xA0 - 0x7C];
    u16 teleportTimer;
    u8 padA2[0xB0 - 0xA2];
    f32 savedPosition[3];
} TeleportHomeActorNode;
/* Body transform: the float at +0x10 is set on timer expiry (and to a
 * second constant when the body is low relative to savedPosition.y),
 * rotation at +0x18, world position at +0x24. */
typedef struct {
    u8 pad00[0x10];
    f32 field10;
    u8 pad14[0x18 - 0x14];
    f32 rotation[3];
    f32 position[3];
} TeleportHomeBody;
extern u16 D_80052776;
extern TeleportHomeBody *gBody;
extern TeleportHomeActorNode *gActor;

/**
 * Counts down the actor's teleport timer by the high halfword of
 * gFrameTicks (D_80052776). When it crosses zero, the actor returns
 * home: its savedPosition is copied into position, its attack is
 * committed (attackType), the timer is re-armed to 15 + random_next() % 31,
 * and the body float at +0x10 is set from a ROM constant. That body
 * float is then overridden with a second ROM constant whenever the
 * body Y minus a ROM constant falls below savedPosition.y. Called
 * through the actor behaviour table (no direct callers).
 */
void teleport_actor_home_when_timer_expires(void) {
    u16 timerAfterTick;

    timerAfterTick = gActor->teleportTimer - D_80052776;
    gActor->teleportTimer = timerAfterTick;
    if ((timerAfterTick << 0x10) <= 0) {
        gActor->position[0] = gActor->savedPosition[0];
        gActor->position[1] = gActor->savedPosition[1];
        gActor->position[2] = gActor->savedPosition[2];
        commit_actor_attack(gActor->attackType, gActor);
        gActor->teleportTimer = 0xF;
        gActor->teleportTimer = (u16) (gActor->teleportTimer + (random_next() % 31));
        gBody->field10 = *(f32 *)0x214614;
    }
    if ((gBody->position[1] - *(f32 *)0x214618) < gActor->savedPosition[1]) {
        gBody->field10 = *(f32 *)0x21461C;
    }
}
