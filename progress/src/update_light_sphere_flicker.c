s32 random_next(void);
extern u16 D_80052776;

/* Light-sphere flicker state (only the fields this step touches). */
typedef struct LightSphereFlickerState {
    u8 pad_00[0x18];
    f32 intensity;      /* +0x18: current light intensity */
    u8 pad_1C[0x24];
    s16 flickerState;   /* +0x40: which intensity level is active (0 or 1) */
    u16 timer;          /* +0x42: countdown to the next toggle */
    u8 pad_44[4];
    f32 intensityA;     /* +0x48: intensity while flickerState is 0 */
    f32 intensityB;     /* +0x4C: intensity while flickerState is 1 */
} LightSphereFlickerState;

/**
 * Advances a light sphere's flicker: counts its timer down by the low
 * halfword of gFrameTicks (the separate u16 at D_80052776); when the
 * countdown expires it toggles between the two stored intensities, copies
 * the active one into the current intensity, and re-arms the timer with a
 * random 0-7 tick jitter. Called before the light is tested for visibility
 * and applied to vertices.
 */
void update_light_sphere_flicker(LightSphereFlickerState *light) {
    u16 t;

    t = light->timer - D_80052776;
    light->timer = t;
    if ((s16)t <= 0) {
        light->flickerState = (light->flickerState == 0);
    }
    if (light->flickerState == 0) {
        light->intensity = light->intensityA;
    } else {
        light->intensity = light->intensityB;
    }
    light->timer = light->timer + (random_next() & 7);
}
