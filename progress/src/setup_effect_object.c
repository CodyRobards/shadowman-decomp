s32 random_next();
s32 transform_and_draw_object();
s32 set_model_color();
s32 apply_model_color();
s32 get_effect_index();
s32 update_effect_part_rotation();
s32 acquire_object();

typedef struct { u8 type; s32 id; s32 frame; u8 opaque; u8 fixed; u8 alpha; u8 bank; u8 spin; } Part;
typedef struct { u8 count; Part *parts; } Entry;
typedef struct { s32 unk0; Entry *entries; u8 pad8[0x30]; } Set;
typedef struct { u8 pad0[0x28]; u8 *color; u8 pad2C[0xE]; u16 count; u16 flags; } Model;
typedef struct {
    u8 pad0[0x18];
    f32 rx, ry, rz;
    u8 pad24[0xC];
    f32 scale;
    u8 pad34[0x30];
    Model *model;
    u8 pad68[8];
    u8 alpha;
    u8 pad71[0xF];
    s32 tex;
} Obj;
typedef struct { u8 pad0[8]; Obj *obj; u8 padC[8]; s16 slot; } Arg;
typedef struct {
    u8 pad0[0x30];
    s32 set[4];
    f32 entry[3];
    f32 scale[2];
    f32 alpha[2];
    s32 scalePart[2];
    s32 alphaPart[2];
} State;
typedef struct { s32 pad[2]; s32 tex; s32 padC; } TexRec;
extern Set *gEffectSets[];
extern TexRec gModelTable[];
extern State gEffectState;
Model *get_model(s32, f32);

/**
 * Creates and configures the draw object for one effect slot: walks the parts of the effect set
 * selected for that slot, acquires a texture and model for each part, applies the slot's scale and
 * alpha settings (or the part's fixed values), sets the model's color and orientation including random
 * spin, then transforms and draws it.
 */
void setup_effect_object(Arg *arg) {
    s32 slot = arg->slot;
    Set *set;
    Entry *entry;
    Part *part;
    Obj *obj;
    u32 i;
    s32 j;
    u8 *color;

    if (gEffectState.set[slot] == -1) {
        return;
    }
    set = &gEffectSets[gEffectState.set[slot]][get_effect_index(slot)];
    if (set == NULL) {
        return;
    }
    entry = &set->entries[(u32) gEffectState.entry[slot]];
    if (entry == NULL) {
        return;
    }
    for (i = 0; i < entry->count; i++) {
        part = &entry->parts[i];
        obj = arg->obj;
        obj->tex = acquire_object(gModelTable[part->id].tex);
        obj->model = get_model(part->id, part->frame);
        if (obj->tex == 0 || obj->model == NULL) {
            return;
        }
        if (gEffectState.scalePart[slot] == -1) {
            obj->scale = gEffectState.scale[slot];
        } else if (gEffectState.scalePart[slot] >= 0 && i == gEffectState.scalePart[slot]) {
            obj->scale = gEffectState.scale[slot];
        } else {
            obj->scale = 1.0f;
        }
        if (gEffectState.alphaPart[slot] == -1) {
            obj->alpha = (u32) gEffectState.alpha[slot];
        } else if (gEffectState.alphaPart[slot] >= 0 && i == gEffectState.alphaPart[slot]) {
            obj->alpha = (u32) gEffectState.alpha[slot];
        } else {
            obj->alpha = 0xFF;
        }
        if (part->fixed == 1) {
            obj->alpha = part->alpha;
        }
        if (part->opaque == 1) {
            set_model_color(0xFF, 0xFF, 0xFF, 0xFF);
            apply_model_color(obj->model);
            obj->model->flags &= ~8;
        } else {
            obj->model->flags |= 8;
        }
        if (obj->alpha != 0xFF) {
            Model *model = obj->model;
            color = model->color;
            for (j = 0; j < model->count; j++) {
                color[7] = obj->alpha;
            }
        }
        if (slot == 1) {
            obj->rx = 180.0f;
            obj->ry = 0.0f;
            obj->rz = 0.0f;
        } else {
            obj->rx = 0.0f;
            obj->ry = 180.0f;
            obj->rz = 0.0f;
        }
        if (part->spin & 1) {
            obj->rx = random_next() % 360;
        }
        if (part->spin & 2) {
            obj->ry = random_next() % 360;
        }
        if (part->spin & 4) {
            obj->rz = random_next() % 360;
        }
        update_effect_part_rotation(slot, obj, i);
        if (part->type == 3) {
            obj->tex += part->bank * 0x10;
        }
        transform_and_draw_object(obj, arg->slot);
    }
}
