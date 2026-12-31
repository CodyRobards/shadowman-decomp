extern char gWeaponEmitter[];
typedef struct { f32 x; f32 y; f32 z; } WeaponAimVec;
typedef struct { u8 pad00[0x24]; WeaponAimVec pos; } CameraAimView;
extern CameraAimView gCamera;
void emit_weapon_effect_toward_target(void *, WeaponAimVec *);

/**
 * Aims the weapon emitter effect at the camera: the target point is the
 * camera position (gCamera + 0x24) with its Y raised by the float constant
 * at 0x214FFC, passed to emit_weapon_effect_toward_target with
 * gWeaponEmitter. Reached through a pointer/table rather than a direct call.
 */
void emit_weapon_effect_toward_camera(void) {
    WeaponAimVec aimTarget;
    aimTarget = gCamera.pos;
    aimTarget.y += *(f32 *)0x214FFC;
    emit_weapon_effect_toward_target(gWeaponEmitter, &aimTarget);
}
