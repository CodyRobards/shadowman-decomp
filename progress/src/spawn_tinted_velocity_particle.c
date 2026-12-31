void *spawn_particle();
extern char D_80036D08[];
typedef struct { u8 pad[0x50]; f32 duration,life; u8 pad2[0x10]; u8 r; s8 g,b; } Rec;
/**
 * Spawns a particle at position with the given velocity (template
 * D_80036D08) via spawn_particle and, if one was allocated, sets its
 * duration/life from the ROM float constants at 0x21621C/0x216220
 * (read by absolute address: that ROM segment is not mapped here)
 * and tints it (r=180, g=10, b=5). Used by create_effect kind 11.
 * Returns the particle, or NULL when the pool was empty.
 */
void *spawn_tinted_velocity_particle(void *position, void *velocity) {
    Rec *particle = spawn_particle(position, velocity, D_80036D08);
    if (particle != NULL) {
        particle->duration=*(f32 *)0x21621C;
        particle->life=*(f32 *)0x216220;
        particle->r=0xB4;
        particle->g=10;
        particle->b=5;
    }
    return particle;
}
