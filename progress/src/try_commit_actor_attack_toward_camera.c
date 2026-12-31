extern s32 gCamera;
extern char *gActor;
extern void commit_actor_attack(s32, void *);

/**
 * If the current actor's flag word at +0x44 has bit 0x40000000 set and its byte at +0x4C is zero,
 * copies the camera position (gCamera+0x24) into the actor's position at +0x70, commits an attack
 * toward it with state attackState&0xFF via commit_actor_attack, and returns 1; otherwise returns 0
 * without acting.
 */
s32 try_commit_actor_attack_toward_camera(s32 attackState) {
    char *actor = gActor;
    char *camera;
    if (*(s32 *)(actor + 0x44) & 0x40000000) {
        if (*(s8 *)(actor + 0x4C) != 0) {
            return 0;
        }
        camera = (char *)&gCamera;
        *(f32 *)(actor + 0x70) = *(f32 *)(camera + 0x24);
        *(f32 *)(actor + 0x74) = *(f32 *)(camera + 0x28);
        *(f32 *)(actor + 0x78) = *(f32 *)(camera + 0x2C);
        commit_actor_attack(attackState & 0xFF, actor);
        return 1;
    }
    return 0;
}

