typedef struct { f32 x, y, z; } WeaponEffectVec2;

/* Body/camera record fields this function touches (layouts as in
 * emit_fixed_weapon_effect_toward_camera): world position at +0x24,
 * actor id byte at +0x71. */
typedef struct {
    u8 pad00[0x24];
    WeaponEffectVec2 position;
    u8 pad30[0x41];
    s8 id;
} WeaponBodyCamera2;

void emit_weapon_effect_toward_target(s32 *, WeaponEffectVec2 *);
extern s32 D_8003374C;
extern WeaponBodyCamera2 *gBody;
extern WeaponBodyCamera2 gCamera;

/**
 * Emits the fixed weapon effect (emitter record at 0x8003374C) toward the
 * camera when the body is the camera's actor (the id bytes at +0x71 match).
 * The target is a copy of the camera position with y raised by the float
 * constant at 0x214CF8. Unlike its siblings
 * emit_fixed_weapon_effect_toward_camera and
 * emit_selected_weapon_effect_toward_camera, this does not update the body
 * yaw afterwards. Called through a table (no direct callers found).
 */
void emit_weapon_effect_toward_raised_camera_position(void) {
    WeaponEffectVec2 targetPos;

    if (gBody->id == gCamera.id) {
        targetPos = gCamera.position;
        targetPos.y += *(f32 *)0x214CF8;
        emit_weapon_effect_toward_target(&D_8003374C, &targetPos);
    }
}
