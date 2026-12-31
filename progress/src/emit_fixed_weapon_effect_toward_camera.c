typedef struct {
    f32 x, y, z;
} WeaponEffectVec;

/* Body/camera record fields this function touches (layouts as in
 * emit_selected_weapon_effect_toward_camera): yaw angle at +0x1C,
 * world position at +0x24, actor id byte at +0x71. */
typedef struct {
    u8 pad00[0x1C];
    f32 yaw;
    u8 pad20[4];
    WeaponEffectVec position;
    u8 pad30[0x41];
    s8 id;
} WeaponBodyCamera;

f32 yaw_between_points(void *, void *);
void emit_weapon_effect_toward_target(s32 *, WeaponEffectVec *);
extern s32 D_8003374C;
extern WeaponBodyCamera *gBody;
extern WeaponBodyCamera gCamera;

/* Emits the fixed weapon effect toward the camera when the body is the
 * camera's actor (the id bytes at +0x71 match). The target is a copy of
 * the camera position with y raised by the float constant at 0x214CF0;
 * afterwards the body yaw at +0x1C is set from yaw_between_points plus
 * the constant at 0x214CF4. (Sibling of
 * emit_selected_weapon_effect_toward_camera, which picks emitter A/B.) */
/**
 * When the body actor id matches the camera's, emits the fixed weapon effect (emitter record at
 * 0x8003374C) toward a target copied from the camera position with y raised by a constant, then sets
 * the body yaw toward the camera plus a constant.
 */
void emit_fixed_weapon_effect_toward_camera(void) {
    WeaponEffectVec targetPos;

    if (gBody->id == gCamera.id) {
        targetPos = gCamera.position;
        targetPos.y += *(f32 *)0x214CF0;
        emit_weapon_effect_toward_target(&D_8003374C, &targetPos);
        gBody->yaw = yaw_between_points(&gBody->position, &gCamera.position) + *(f32 *)0x214CF4;
    }
}
