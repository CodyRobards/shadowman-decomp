typedef struct { s16 time; s16 unk2; s8 v[6]; } Key6A8;
typedef struct { s16 unk0[5]; s16 a, b, c, d, e, f; } Out6A8;
extern Out6A8 gViewportConfig;
/**
 * Finds the keyframe segment of the zero-terminated key list (each key: s16 time, s16 unused, six s8
 * values) bracketing `atTime`, clamping to the first/last key outside the range, and linearly
 * interpolates the six values into gViewportConfig fields a-f (fields e and f biased by +8). Called by
 * set_video_mode before recalculate_vi_mode_ranges.
 */
void interpolate_viewport_config(Key6A8 *keys, s32 atTime)
{
    s32 keyCount;
    s32 idx;
    s32 lowerIdx;
    s32 upperIdx;
    f32 fraction;

    upperIdx = lowerIdx = 0;
    gViewportConfig.a = 0;
    gViewportConfig.b = 0;
    gViewportConfig.c = 0;
    gViewportConfig.d = 0;
    for (idx = 0; keys[idx].time != 0; idx++) {
    }
    keyCount = idx;
    if (atTime < keys[0].time) {
        lowerIdx = upperIdx = 0;
    }
    if (atTime >= keys[keyCount - 1].time) {
        lowerIdx = upperIdx = keyCount - 1;
    }
    for (idx = 0; idx < keyCount - 1; idx++) {
        if (atTime >= keys[idx].time && atTime < keys[idx + 1].time) {
            lowerIdx = idx;
            upperIdx = idx + 1;
        }
    }
    if (upperIdx == lowerIdx) {
        fraction = 0.0f;
    } else {
        fraction = (f32) (atTime - keys[lowerIdx].time) / (f32) (keys[upperIdx].time - keys[lowerIdx].time);
    }
    gViewportConfig.a = keys[lowerIdx].v[0] + fraction * (keys[upperIdx].v[0] - keys[lowerIdx].v[0]);
    gViewportConfig.b = keys[lowerIdx].v[1] + fraction * (keys[upperIdx].v[1] - keys[lowerIdx].v[1]);
    gViewportConfig.c = keys[lowerIdx].v[2] + fraction * (keys[upperIdx].v[2] - keys[lowerIdx].v[2]);
    gViewportConfig.d = keys[lowerIdx].v[3] + fraction * (keys[upperIdx].v[3] - keys[lowerIdx].v[3]);
    gViewportConfig.e = (keys[lowerIdx].v[4] + 8) + fraction * (keys[upperIdx].v[4] - keys[lowerIdx].v[4]);
    gViewportConfig.f = (keys[lowerIdx].v[5] + 8) + fraction * (keys[upperIdx].v[5] - keys[lowerIdx].v[5]);
}

