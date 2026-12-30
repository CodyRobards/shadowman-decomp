typedef struct { u8 pad0[0x40]; u8 type; u8 pad41[0x5B]; s16 timer; u8 pad9E[0x1E]; f32 vel; } P856E0;
typedef struct { u8 pad0[0x30]; f32 height; u8 pad34[0x38]; } T856E0;
typedef struct { u8 pad0[0x1C]; f32 y; } O856E0;
extern P856E0 *gActor;
extern u16 D_80052776;
extern O856E0 *gBody;
extern const T856E0 gWeaponInfo[];
f32 trace_aim_probe(f32, f32, f32);
void set_actor_state(s32);
f32 fabsf(f32);

void update_actor_altitude(void) {
    f32 up, down;
    gActor->timer -= D_80052776;
    if (gActor->timer <= 0) {
        
        gActor->timer = 10;
        up = trace_aim_probe(-200.0f, gWeaponInfo[gActor->type].height, 600.0f);
        if (up == 0.0f) up = 600.0f;
        down = trace_aim_probe(200.0f, gWeaponInfo[gActor->type].height, 600.0f);
        if (down == 0.0f) down = 600.0f;
        if (up < 600.0f || down < 600.0f) {
            if (fabsf(up - down) > 100.0f || gActor->vel < 2.0f) {
                if (up < down) {
                    gActor->vel = -2.0f;
                } else {
                    gActor->vel = 2.0f;
                }
            }
            gBody->y += gActor->vel;
            set_actor_state(2);
        }
    }
}
