typedef struct { f32 x, y, z; } V3;
typedef struct { f32 m[3][3]; } M3;
typedef struct { char pad[4]; s32 count; } PeriodicEffectTimer;
typedef struct { char p0[0x24]; V3 pos; char p30[4]; M3 rotation; char p58[0x14]; PeriodicEffectTimer *timer; char p70[0xC]; s16 delay; } PeriodicEffectSpawner;
void play_sound(s32, V3 *, s32);
void transform_vector(f32, f32, f32, V3 *, M3 *);
void spawn_effect_at(V3 *, V3 *, void *, s32, s32, s32);
extern char D_21788C[];
static inline void add(V3 *a, V3 *b) { a->x += b->x; a->y += b->y; a->z += b->z; }
static inline void set(V3 *a, f32 x, f32 y, f32 z) { a->x = x; a->y = y; a->z = z; }
static inline void rot(V3 *o, V3 *v, M3 *m) { transform_vector(v->x, v->y, v->z, o, m); }
static inline void zax(V3 *o, M3 *m, f32 k) { o->x = m->m[0][2] * k; o->y = m->m[1][2] * k; o->z = m->m[2][2] * k; }
static inline s32 dl(PeriodicEffectSpawner *o) { s32 n = o->delay; if (n == 0) n = 200; return n; }

/**
 * Periodic effect emitter behaviour: each frame it decrements the
 * timer (spawner->timer, spawner is at holder+8); when the timer
 * expires it reloads it from spawner->delay (200 frames if delay is 0),
 * spawns effect D_21788C at spawner->pos + spawner rotation * (0,35,-30)
 * aimed along the rotation's third column scaled by -32, and plays
 * sound 0x1A9 at the spawner position. The backwardOffset vector
 * (-32 on Z) is computed but only its -32 constant feeds the direction.
 */
void update_periodic_effect_object(char *holder) {
    PeriodicEffectSpawner *spawner = *(PeriodicEffectSpawner **)(holder + 8);
    PeriodicEffectTimer *timer = spawner->timer;
    if (--timer->count <= 0) {
        V3 spawnPosition, effectDirection, backwardOffset;
        M3 *objectMatrix;
        if (spawner->delay) timer->count = spawner->delay; else timer->count = 200;
        objectMatrix = &spawner->rotation; transform_vector(0.0f, 35.0f, -30.0f, &spawnPosition, objectMatrix);
        spawnPosition.x += spawner->pos.x; spawnPosition.y += spawner->pos.y; spawnPosition.z += spawner->pos.z;
        backwardOffset.x = backwardOffset.y = 0.0f; backwardOffset.z = -32.0f;
        effectDirection.x = objectMatrix->m[0][2] * -32.0f; effectDirection.y = objectMatrix->m[1][2] * -32.0f; effectDirection.z = objectMatrix->m[2][2] * -32.0f;
        spawn_effect_at(&spawnPosition, &effectDirection, D_21788C, 0, 2, 0);
        play_sound(0x1A9, &spawner->pos, 0);
    }
}
