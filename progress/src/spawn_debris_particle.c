typedef struct { s32 w[3]; } Words3;
void *spawn_particle(void *, void *, void *);
extern char D_80036C60[];

/**
 * Spawns a debris particle from the D_80036C60 template at the given
 * position/velocity and configures it as a tumbling debris chunk:
 * texture, rotation triple, spin triple, scale, and life (stored as
 * both duration and life). State and frame are reset to 0. The second
 * argument is unused by this function (callers still pass a value).
 * Returns the particle, or NULL when the free pool was empty.
 */
void *spawn_debris_particle(s32 texture, s32 unused, void *position, void *velocity, Words3 *rotation, Words3 *spin, f32 scale, f32 life)
{
  Words3 *particle;
  particle = spawn_particle(position, velocity, D_80036C60);
  if (particle != NULL)
  {
    *(s32 *)((char *) particle + 0x6C) = texture;
    *(Words3 *)((char *) particle + 0x24) = *rotation;
    *(Words3 *)((char *) particle + 0x30) = *spin;
    *(f32 *)((char *) particle + 0x4C) = scale;
    *(f32 *)((char *) particle + 0x50) = life;
    *(f32 *)((char *) particle + 0x54) = life;
    *(s8 *)((char *) particle + 0x73) = 0;
    *(s32 *)((char *) particle + 0x58) = 0;
  }
  return particle;
}
