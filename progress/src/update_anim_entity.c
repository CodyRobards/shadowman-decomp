typedef struct { f32 x, y, z; } AnimVec;
typedef struct {
    u8 pad00[0x3C];
    u16 flags;
} AnimModel;
typedef struct {
    AnimModel *model;
    u8 pad04[8];
    s32 value;
} AnimFrame;
typedef struct {
    u8 pad00[8];
    u16 end;
} AnimTrackLimit;
typedef struct AnimTrack AnimTrack;
typedef struct {
    u8 pad00[0x10];
    AnimTrackLimit *limit;
} AnimTrackEntry;
typedef struct {
    u32 flags;
    s32 frameTicks;
    s32 frameCount;
    u8 pad0C[4];
    AnimFrame *frames;
    AnimVec drift;
    u8 pad20[4];
    AnimTrackEntry *tracks;
} AnimConfig;
typedef struct {
    s32 frame;
    s32 ticks;
    s32 trackIndex;
    s32 frameMode;
    AnimConfig *config;
    s16 counter;
    u8 backwards;
} AnimState;
typedef struct {
    u32 mode;
    f32 speed;
    AnimTrack *track;
    f32 time;
    AnimVec position;
    AnimVec previous;
    AnimVec delta;
} AnimMotion;
typedef struct {
    u8 pad00[0x18];
    AnimVec drift;
    AnimVec position;
    u8 pad30[0x34];
    AnimModel *model;
    AnimState *anim;
    AnimMotion *motion;
    u8 pad70[0x10];
    s32 frameValue;
} AnimEntity;

extern s32 gFrameTicks;
void sample_anim_track(AnimTrack *, f32, AnimVec *);
void update_model_frame_value(u8 *);
void update_anim_frame_events(void *, void *);

#define SAMPLE_MOTION(m) \
    (m)->previous = (m)->position; \
    sample_anim_track((m)->track, (m)->time, &(m)->position); \
    (m)->delta.x = (m)->position.x - (m)->previous.x; \
    (m)->delta.y = (m)->position.y - (m)->previous.y; \
    (m)->delta.z = (m)->position.z - (m)->previous.z

/**
 * Advance one animated entity by a single frame.
 *
 * Integrates the entity's drift from the config's drift rate, steps the frame animation
 * (looping, clamping or ping-ponging according to state->frameMode) and installs the frame's
 * model and value on the entity and on the model, samples the configured motion track to
 * refresh the motion's position and per-frame delta, and finally fires the animation's frame
 * events. Does nothing for a stage the config's flags do not request.
 */
void update_anim_entity(AnimEntity *entity) {
    AnimState *state = entity->anim;
    AnimConfig *config = state->config;
    AnimMotion *motion;
    AnimTrackEntry *trackEntry;
    s32 frame;
    s32 ticks;
    f32 end;

    if (config->flags & 1) {
        entity->drift.x += config->drift.x * gFrameDelta;
        entity->drift.y += config->drift.y * gFrameDelta;
        entity->drift.z += config->drift.z * gFrameDelta;
    }
    if (config->flags & 2) {
        if (state->frameMode != 0) {
            if (state->frameMode == 1) {
                if (config->frameTicks < (state->ticks += gFrameTicks)) {
                    state->ticks -= config->frameTicks;
                    if (++state->frame >= config->frameCount) {
                        state->frame -= config->frameCount;
                        state->counter = 0;
                    }
                }
            } else if (state->frameMode == 2) {
                if (config->frameTicks < (state->ticks += gFrameTicks)) {
                    state->ticks -= config->frameTicks;
                    frame = ++state->frame;
                    goto clamp_frame;
                }
            } else if (state->frameMode == 3) {
                state->ticks += gFrameTicks;
                ticks = 3 * config->frameTicks;
                if (ticks < state->ticks) {
                    state->ticks -= ticks;
                    if (state->backwards) {
                        if (--state->frame < 0) {
                            state->frame = 0;
                        }
                    } else if (++state->frame >= config->frameCount) {
                        state->frame = config->frameCount - 1;
                        state->backwards = 1;
                    }
                }
            }
        } else {
            frame = state->frame;
        clamp_frame:
            if (frame >= config->frameCount) {
                state->frame = config->frameCount - 1;
            }
        }
        config->frames[state->frame].model->flags = entity->model->flags;
        entity->model = config->frames[state->frame].model;
        entity->frameValue = config->frames[state->frame].value;
        update_model_frame_value((u8 *)entity);
    }
    if (config->flags & 4) {
        trackEntry = &config->tracks[state->trackIndex];
        motion = entity->motion;
        switch (motion->mode) {
            case 3:
                SAMPLE_MOTION(motion);
                motion->mode = 4;
                state->counter = 0;
                break;
            case 4:
                motion->delta.x = 0.0f;
                motion->delta.y = 0.0f;
                motion->delta.z = 0.0f;
                motion->mode = 0;
                break;
            case 0:
                motion->delta.x = 0.0f;
                motion->delta.y = 0.0f;
                motion->delta.z = 0.0f;
                break;
            case 2:
                motion->time += gFrameDelta * motion->speed;
                end = (f32)((s32)trackEntry->limit->end - 10);
                if (end <= motion->time) {
                    motion->time = end;
                    motion->mode = 0;
                    state->counter = 0;
                }
                goto sample;
            case 1:
                motion->time += gFrameDelta * motion->speed;
                end = (f32)((s32)trackEntry->limit->end - 10);
                if (end < motion->time) {
                    motion->time = 0.0f;
                    state->counter = 0;
                }
sample:
                SAMPLE_MOTION(motion);
                break;
        }
    }
    update_anim_frame_events(state, entity);
}
