typedef struct { u8 pad[0x200]; f32 angleX; f32 angleY; u8 pad208[4]; f32 targetX; f32 targetY; } CameraAnglesState;
typedef struct { s32 unk0; f32 smoothingRate; } S_282C_t;
extern CameraAnglesState gScriptQueueState;
extern S_282C_t D_80030C68;
f32 fabsf(f32);
#define K(a) (*(f32 *)(a))

/**
 * Eases the camera's current angles (+0x200/+0x204) toward its target
 * angles (+0x20C/+0x210), X first inside a do-while(0) block. Negative
 * targets are wrapped up by one full turn, each step moves the current
 * angle by the remaining difference divided by the smoothing rate, and
 * when the difference is more than half a turn the angle instead moves
 * the short way around the wrap (wrapping the current angle back into
 * range afterwards).
 */
void smooth_camera_angles(void)
{
    f32 diff;
    f32 dist;

    do { if (gScriptQueueState.targetX < 0.0f) {
        gScriptQueueState.targetX += K(0x218CAC);
    }
    if (gScriptQueueState.targetY < 0.0f) {
        gScriptQueueState.targetY += K(0x218CB0);
    }
    diff = gScriptQueueState.targetX - gScriptQueueState.angleX;
    dist = fabsf(diff); } while (0);
    if (diff >= 0.0f) {
        if (dist > K(0x218CB4)) {
            gScriptQueueState.angleX -= (K(0x218CB8) - dist) / D_80030C68.smoothingRate;
            if (gScriptQueueState.angleX < 0.0f) {
                gScriptQueueState.angleX += K(0x218CB8);
            }
        } else {
            gScriptQueueState.angleX += dist / D_80030C68.smoothingRate;
        }
    } else {
        if (dist > K(0x218CBC)) {
            gScriptQueueState.angleX += (K(0x218CC0) - dist) / D_80030C68.smoothingRate;
            if (gScriptQueueState.angleX > K(0x218CC4)) {
                gScriptQueueState.angleX -= K(0x218CC0);
            }
        } else {
            gScriptQueueState.angleX -= dist / D_80030C68.smoothingRate;
        }
    }
    diff = gScriptQueueState.targetY - gScriptQueueState.angleY;
    dist = fabsf(diff);
    if (diff >= 0.0f) {
        if (dist > K(0x218CC8)) {
            gScriptQueueState.angleY -= (K(0x218CCC) - dist) / D_80030C68.smoothingRate;
            if (gScriptQueueState.angleY < 0.0f) {
                gScriptQueueState.angleY += K(0x218CCC);
            }
        } else {
            gScriptQueueState.angleY += dist / D_80030C68.smoothingRate;
        }
    } else {
        if (dist > K(0x218CD0)) {
            gScriptQueueState.angleY += (K(0x218CD4) - dist) / D_80030C68.smoothingRate;
            if (gScriptQueueState.angleY > K(0x218CD8)) {
                gScriptQueueState.angleY -= K(0x218CD4);
            }
        } else {
            gScriptQueueState.angleY -= dist / D_80030C68.smoothingRate;
        }
    }
}
