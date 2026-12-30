typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad[0x1C]; f32 f1C; } Info;
typedef struct { u8 pad[8]; Info *info; u8 pad2[0x14]; } Entry;
typedef struct { u8 pad[0x50]; u8 flags; u8 pad51; s16 id; Vec3 pos; u8 pad60[0xC]; Vec3 vel; } Obj;
extern f32 gCamera[];
extern Entry gWeaponSpawnDefs[];
void vec3_normalize(Vec3 *a, f32 b);
void quat_from_vectors(void *a, void *b, void *c);
void quat_limit_w(void *a, f32 b);
void quat_rotate_vec(void *a, void *b, void *c);

/**
 * If the effect's flag bit 1 is set, turn its velocity toward the camera position: build the direction
 * to the camera, normalize the current velocity, make the quaternion rotating it onto that direction,
 * clamp its w component to at least the given limit (bounding the turn per call), rotate the
 * normalized velocity by it, and rescale by the spawn definition's speed factor. Called per frame by
 * update_effect_trail_history.
 */
void steer_velocity_toward_camera(Obj *effect, f32 minQuatW) {
    Vec3 toCamera;
    Vec3 normalizedVelStorage;
    f32 turnQuat[4];
    Vec3 *normalizedVel;

    if (effect->flags & 2) {
        do { toCamera.x = gCamera[9] - effect->pos.x; } while (0);
        { do { do { toCamera.y = gCamera[10] - effect->pos.y; } while (0); } while (0); }
        {
            f32 gz, pz;
            do { gz = gCamera[11]; do { pz = effect->pos.z; } while (0); } while (0);
            do { normalizedVel = &normalizedVelStorage; } while (0); toCamera.z = gz - pz;
        }
        *normalizedVel = effect->vel;
        vec3_normalize(normalizedVel, minQuatW);
        quat_from_vectors(normalizedVel, &toCamera, turnQuat);
        quat_limit_w(turnQuat, minQuatW);
        quat_rotate_vec(turnQuat, normalizedVel, &effect->vel);
        {
            effect->vel.x = effect->vel.x * *(f32 *)0x216314 * gWeaponSpawnDefs[effect->id].info->f1C;
            effect->vel.y = effect->vel.y * *(f32 *)0x216314 * gWeaponSpawnDefs[effect->id].info->f1C;
            effect->vel.z = effect->vel.z * *(f32 *)0x216314 * gWeaponSpawnDefs[effect->id].info->f1C;
        }
    }
}




