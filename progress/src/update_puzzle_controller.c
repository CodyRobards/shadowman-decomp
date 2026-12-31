typedef struct PuzzleModel PuzzleModel;
typedef struct PuzzleObject PuzzleObject;
typedef struct PuzzleState PuzzleState;

typedef struct {
    f32 x, y, z;
} PuzzleVec;

typedef struct {
    s32 flag[7];
} PuzzleFlags;

typedef struct {
    s16 type;
    s16 pad02;
    PuzzleVec pos;
    f32 unk10, unk14, unk18;
    u8 red, green, blue, pad1f;
    PuzzleVec oldPos;
    PuzzleObject *owner;
    s32 stamp;
    u8 pad34[0x14];
    f32 unk48;
    u8 pad4c[0x10];
} PuzzleEffect;

typedef struct {
    u8 pad00[0x10];
    PuzzleEffect *effects;
} PuzzleRoom;

struct PuzzleState {
    s32 mode, index;
    PuzzleModel *parts[3];
    PuzzleModel *platform, *arm1, *lever, *arm2;
    s8 *sound1, *sound2;
    PuzzleEffect *effect;
    PuzzleVec pos;
    PuzzleModel *emitter;
    f32 brightness, angle, speed;
};

struct PuzzleModel {
    u8 pad00[0x24];
    PuzzleVec pos;
    u8 pad30[4];
    f32 matrix[3][3];
    u8 pad58[0x10];
    s32 *platformState;
    void *state;
    u8 pad70;
    s8 room;
    u8 pad72[8];
    s16 command, group;
    u16 flags;
};

struct PuzzleObject {
    PuzzleObject *next;
    s32 pad04;
    PuzzleModel *model;
    u8 pad0c[8];
    u16 id;
    u16 pad16;
    s32 type;
};

typedef struct {
    s32 mode, index, group;
    u8 ready;
    u8 pad0d[7];
    s32 goal, current;
} PuzzlePart;

extern const PuzzleFlags D_203688;
extern const PuzzleVec D_2036A4;
extern s32 gFrameCounters[];
extern s32 gActiveModelId, D_8002D4B4, gSoundGroupIndex, gFrameCount;
extern PuzzleObject ***gObjectListHeads;
extern PuzzleRoom *gCurrentLevel;
extern PuzzleEffect *gEntityPool;

extern s32 find_free_entity_slot(void);
extern void deactivate_light_pool_entry(void *);
extern void update_puzzle_mechanism(void *);
extern void update_object_rotation_matrix(void *);
extern s32 play_sound(s16, s32, s32);
extern s8 *play_sound_at(s32, s32, u16);
extern void stop_sound(s8 *);
extern s32 flag_is_set(s32);
extern void set_flag(s32);

#define PUZZLE_FLOAT(addr) (*(const f32 *)(addr))

static __inline__ void puzzleTransform(PuzzleVec *out, const PuzzleVec *in, f32 m[3][3]) {
    const f32 x = in->x;
    const f32 y = in->y;
    const f32 z = in->z;
    out->x = x * m[0][0] + y * m[0][1] + z * m[0][2];
    out->y = x * m[1][0] + y * m[1][1] + z * m[1][2];
    out->z = x * m[2][0] + y * m[2][1] + z * m[2][2];
}

static __inline__ u32 puzzleByte(f32 value, f32 limit) {
    if (limit <= value) {
        return (s32)(value - limit) | 0x80000000U;
    }
    return (s32)value;
}

/**
 * State machine for a puzzle mechanism (platform, arms, lever and emitter): on init it collects the
 * parts sharing its group and starts their sounds, then rotates the mechanism at ramping speed until
 * all parts are ready, sets the puzzle flag, and slows to a stop. While running it also drives a
 * pooled light effect at the mechanism centre, fading with brightness. Called from
 * initialize_puzzle_objects.
 */
void update_puzzle_controller(PuzzleObject *object) {
    float limit2;
    const PuzzleFlags flags = D_203688;
    PuzzleModel *model = object->model;
    PuzzleState *state = model->state;
    PuzzleObject *node;
    PuzzleModel *partModel;
    PuzzlePart *part;
    PuzzlePart * part_c;
    PuzzleEffect *effect;
    s32 i;
s32 __repair_phase_i;
    s32 room;
    s32 ticks;
    s32 slot;
    f32 angle;
    f32 speed;
    f32 initial;
    f32 minSpeed;
    f32 slowDown;
    f32 period;
    f32 newSpeed;

    PuzzleModel *keepPlatform;
    switch (state->mode) {
    case 0:
        state->index = model->command;
        state->mode = 1;
        { state->angle = (state->index - 1) * PUZZLE_FLOAT(0x2036CC);
        state->speed = PUZZLE_FLOAT(0x2036D0); }
        break;
    case 1:
        node = *gObjectListHeads[model->room];
        room = gSoundGroupIndex;
        i = 0;
        while (node != NULL) {
            if (node->type == 2) {
                partModel = node->model;
                switch ((s16)(node->id - 0x130)) {
                case 0:
                    partModel = node->model;
                    part = partModel->state;
                    if (part->group == state->index) {
                        const PuzzleVec offset = D_2036A4;
                        state->parts[part->index] = partModel;
                        puzzleTransform(&state->pos, &offset, partModel->matrix);
                        state->pos.x += partModel->pos.x;
                        state->pos.y += partModel->pos.y;
                        state->pos.z += partModel->pos.z;
                    }
                    break;
                case 2:
                    if (partModel->group == state->index) {
                        state->platform = partModel;
                        i++;
                    }
                    break;
                case 3:
                    if (partModel->group == state->index) {
                        state->arm1 = partModel;
                        gSoundGroupIndex = partModel->room;
                        state->sound1 = play_sound_at((s32)&partModel->pos, 0x7F, 0x19D);
                        i++;
                    }
                    break;
                case 4:
                    if (partModel->group == state->index) {
                        state->lever = partModel;
                        i++;
                    }
                    break;
                case 5:
                    if (partModel->group == state->index) {
                        state->arm2 = partModel;
                        gSoundGroupIndex = partModel->room;
                        state->sound2 = play_sound_at((s32)&partModel->pos, 0x7F, 0x19E);
                        i++;
                    }
                    break;
                case 14:
                    if (partModel->command == state->index) {
                        state->effect = NULL;
                        state->emitter = partModel;
                        state->brightness = PUZZLE_FLOAT(0x203714);
                    }
                    break;
                }
            }
            node = node->next;
        }
        gSoundGroupIndex = room;
        if (i != 4) {
            state->mode = 6;
        } else if (!state->parts[0]) {
            state->mode = 6;
        } else if (!state->parts[1]) {
            state->mode = 6;
        } else if (!state->parts[2]) {
            state->mode = 6;
        } else if (flag_is_set(flags.flag[state->index])) {
            for (i = 0; i < 3; i++) {
                part_c = state->parts[i]->state;
                part_c->current = part_c->goal;
            }
            state->mode = 5;
            state->brightness = 0.0f;
            state->angle = PUZZLE_FLOAT(0x203718);
            stop_sound(state->sound1);
            stop_sound(state->sound2);
            *state->platform->platformState = 1;
            update_puzzle_mechanism(state);
            update_object_rotation_matrix(state->platform);
        } else {
            state->mode = 3;
        }
        break;
    case 3:
        if (model->command == 3) {
            __repair_phase_i = D_8002D4B4 - 1;
            if ((u32)__repair_phase_i < 3U) {
                state->parts[__repair_phase_i]->command = 1;
            }
            model->command = 0;
        }
        {
            f32 newSpeed;
            limit2 = state->speed;
            initial = PUZZLE_FLOAT(0x20371C);
            if (limit2 < initial) {
                newSpeed = limit2 + gFrameDelta * PUZZLE_FLOAT(0x203720);
                state->speed = newSpeed;
                if (initial < newSpeed) {
                    state->speed = initial;
                }
            }
        }
        state->angle += state->speed * gFrameDelta;
        if (PUZZLE_FLOAT(0x203724) <= state->angle) {
            state->angle -= PUZZLE_FLOAT(0x203724);
        }
        update_puzzle_mechanism(state);
        if (((PuzzlePart *)state->parts[0]->state)->ready &&
            ((PuzzlePart *)state->parts[1]->state)->ready &&
            ((PuzzlePart *)state->parts[2]->state)->ready) {
            state->mode = 4;
            play_sound(-1, (s32)&state->arm1->pos, 0);
            play_sound(0x1A5, (s32)&state->arm1->pos, 0);
            stop_sound(state->sound1);
            stop_sound(state->sound2);
            set_flag(flags.flag[state->index]);
        }
        break;
    case 4:
        ticks = gFrameCounters[1];
        if (ticks != 0) {
            minSpeed = PUZZLE_FLOAT(0x203728);
            slowDown = PUZZLE_FLOAT(0x20372C);
            period = PUZZLE_FLOAT(0x203730);
            do {
                speed = state->speed;
                if (minSpeed < speed) {
                    speed -= slowDown;
                    angle = state->angle + speed;
                    state->speed = speed;
                    state->angle = angle;
                    if (period <= angle) {
                        state->angle = angle - period;
                    }
                } else {
                    speed = state->angle;
                    angle = speed + minSpeed;
                    state->angle = angle;
                    limit2 = PUZZLE_FLOAT(0x203734);
                    if (period <= angle) {
                        state->angle = angle - period;
                    }
                    if (speed < limit2 && limit2 <= state->angle) {
                        state->mode = 5;
                        if (state->effect && state->effect->owner == object) {
                            deactivate_light_pool_entry(state->effect);
                            if (state->emitter) {
                                state->emitter->flags |= 4;
                            }
                        }
                        *state->platform->platformState = 1;
                    }
                }
            } while (--ticks != 0);
        }
        update_puzzle_mechanism(state);
        break;
    case 2:
    case 5:
    case 6:
        break;
    }

    if (state->mode != 3 && !(0.0f < state->brightness)) {
        return;
    }
    effect = state->effect;
    if (model->room == gActiveModelId && gEntityPool == gCurrentLevel->effects &&
        (!effect || effect->owner != object)) {
        slot = find_free_entity_slot();
        if (slot != -1) {
            f32 x, y, z;
            f32 prevX, prevY, prevZ;
            f32 decay, scale;
            f32 initVal = PUZZLE_FLOAT(0x203738);
            effect = &gEntityPool[slot];
            state->effect = effect;
            prevX = effect->pos.x;
            prevY = effect->pos.y;
            prevZ = effect->pos.z;
            effect->owner = object;
            effect->unk18 = initVal;
            effect->unk48 = initVal;
            effect->oldPos.x = prevX;
            effect->oldPos.y = prevY;
            effect->oldPos.z = prevZ;
            x = state->pos.x;
            effect->pos.x = x;
            y = state->pos.y;
            effect->pos.y = y;
            z = state->pos.z;
            decay = PUZZLE_FLOAT(0x20373C);
            scale = PUZZLE_FLOAT(0x203740);
            *(volatile s16 *)&effect->type = 6;
            effect->unk10 = scale;
            effect->unk14 = decay;
            effect->red = 255;
            effect->green = 255;
            effect->blue = 255;
            effect->pos.z = z;
        }
    }
    if (effect != NULL) {
        effect->stamp = gFrameCount + 1;
        if (state->mode != 3) {
            f32 zeroLimit;
            {
                f32 value = state->brightness;
                f32 limit = PUZZLE_FLOAT(0x203744);
                u32 t;
                if (!(limit <= value)) t = (s32)value;
                else t = (s32)(value - limit) | 0x80000000;
                effect->red = t;
            }
            {
                f32 value = state->brightness;
                f32 limit = PUZZLE_FLOAT(0x203748);
                u32 t;
                if (!(limit <= value)) t = (s32)value;
                else t = (s32)(value - limit) | 0x80000000;
                effect->green = t;
            }
            {
                f32 value = state->brightness;
                f32 limit = PUZZLE_FLOAT(0x20374C);
                u32 t;
                if (!(limit <= value)) t = (s32)value;
                else t = (s32)(value - limit) | 0x80000000;
                effect->blue = t;
            }
            state->brightness -= (f32)gFrameCounters[1];
            do { do { zeroLimit = 0.0f; } while (0); } while (0);
            if (state->brightness <= zeroLimit) {
                deactivate_light_pool_entry(state->effect);
                if (state->emitter) {
                    state->emitter->flags |= 4;
                }
            }
        }
    }
}

