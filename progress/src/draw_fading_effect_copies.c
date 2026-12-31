void build_euler_matrix(f32 *, f32 (*)[3]);
void set_model_color(s32, s32, s32, s32);
void draw_object(void *, s32, s32, s32);
s32 acquire_object(s32);
s32 get_model(s32, s32);
s32 build_direction_matrix(void *, f32 (*)[3]);
f32 compute_life_scale(void *, f32, f32);
extern s32 gEffectFlashObjectId;
extern s32 gEffectChainObjectId;

/*
 * Draws one effect record. In state 0 the effect is drawn as a chain of
 * copies stepping backward along its direction (position - 2*direction per
 * copy, rotation - 2*rotationStep), each copy fading by 255/5; the copy
 * count is 1 + 3. In any other state the effect is drawn twice with a
 * brightness derived from the remaining/total life ratio, tinting the
 * model grey and offsetting every rotation angle between the two draws
 * by the constant at 0x216A90.
 */
void draw_fading_effect_copies(void *arg0)
{
    S_draw_fading_effect_copies_source *src = (S_draw_fading_effect_copies_source *) arg0;
    S_draw_fading_effect_copies_frame frame;
    u32 brightnessLevel;
    u32 alphaStep;
    u32 rawBrightness;
    f32 scaledLife;
    f32 threshold;
    f32 scaleConstant;

    if (src->state == 0) {
        frame.position = src->position;
        frame.rotation = src->rotation;
        frame.model = get_model(0x24, 0);
        frame.unused6C = 0;
        frame.unused68 = 0;
        frame.alpha = 0xFF;
        frame.object = acquire_object(gEffectChainObjectId);
        frame.scale = compute_life_scale(src, 1.0f, 0.95f);
        build_direction_matrix(&src->direction, frame.matrix);
        if (frame.object != 0) {
            draw_object(&frame, 2, 6, -1);
            frame.steppedPosition.x = src->position.x - (2.0f * src->direction.x);
            frame.steppedPosition.y = src->position.y - (2.0f * src->direction.y);
            frame.steppedPosition.z = src->position.z - (2.0f * src->direction.z);
            frame.steppedRotation.x = src->rotation.x - (2.0f * src->rotationStep.x);
            brightnessLevel = frame.alpha;
            frame.steppedRotation.y = src->rotation.y - (2.0f * src->rotationStep.y);
            alphaStep = brightnessLevel / 5;
            frame.steppedRotation.z = src->rotation.z - (2.0f * src->rotationStep.z);
            {
                u8 i; u8 level = brightnessLevel;
                for (i = 0; i < 3; i++) {
                    frame.steppedPosition.x = frame.steppedPosition.x - (2.0f * src->direction.x);
                    frame.steppedPosition.y = frame.steppedPosition.y - (2.0f * src->direction.y);
                    frame.steppedPosition.z = frame.steppedPosition.z - (2.0f * src->direction.z);
                    frame.steppedRotation.x = frame.steppedRotation.x - (2.0f * src->rotationStep.x);
                    frame.steppedRotation.y = frame.steppedRotation.y - (2.0f * src->rotationStep.y);
                    frame.steppedRotation.z = frame.steppedRotation.z - (2.0f * src->rotationStep.z);
                    frame.position = frame.steppedPosition;
                    frame.rotation = frame.steppedRotation;
                    frame.alpha = (u8) (level - alphaStep);
                    level = level - alphaStep;
                    draw_object(&frame, 2, 6, -1);
                }
            }
        }
    } else {
        /* Brightness = low byte of (lifeRemaining/lifeTotal)*const84, converted
         * with the signed float-to-int split against the threshold at 0x216A88. */
        scaledLife = (src->lifeRemaining / src->lifeTotal) * *(f32 *)0x216A84;
        threshold = *(f32 *)0x216A88;
        if (!(threshold <= scaledLife)) {
            rawBrightness = (s32) scaledLife;
        } else {
            rawBrightness = ((s32) (scaledLife - threshold)); rawBrightness = rawBrightness | 0x80000000;
        }
        brightnessLevel = rawBrightness & 0xFF;
        if (brightnessLevel != 0) {
            frame.position = src->position;
            frame.rotation = src->rotation;
            frame.model = get_model(0x23, 0);
            frame.unused6C = 0;
            frame.unused68 = 0;
            frame.alpha = 0xFF;
            frame.object = acquire_object(gEffectFlashObjectId);
            scaleConstant = *(f32 *)0x216A8C;
            frame.scale = scaleConstant - ((src->lifeRemaining / src->lifeTotal) * scaleConstant);
            build_euler_matrix(&frame.rotation.x, frame.matrix);
            set_model_color(brightnessLevel, brightnessLevel, brightnessLevel, brightnessLevel);
            draw_object(&frame, 6, 0x46, -1);
            frame.rotation.x = frame.rotation.x + *(f32 *)0x216A90;
            frame.rotation.y = frame.rotation.y + *(f32 *)0x216A90;
            frame.rotation.z = frame.rotation.z + *(f32 *)0x216A90;
            build_euler_matrix(&frame.rotation.x, frame.matrix);
            draw_object(&frame, 6, 0x46, -1);
        }
    }
}
