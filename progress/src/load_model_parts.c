/* Stream offsets of one model's sections in the level file, plus the
 * model slot it was loaded into and the alternate-points flag. */
typedef struct {
    s32 pointsOffset;
    s32 floatPointsOffset;
    s32 deltaPointsOffset;
    s32 trianglesOffset;
    s32 effectsOffset;
    s32 uvOffset;
    s32 colorOffset;
    u8 slot;
    u8 useAltPoints;
    u8 pad1E[0xA];
} ModelPartOffsets;
/* Loaded model part buffers and their counts, filled by load_model_parts. */
typedef struct {
    u8 pad0[0x14];
    s32 triangles;
    s32 deltaPoints;
    s32 floatPoints;
    s32 points;
    s32 uvs;
    s32 colors;
    u8 pad2C[4];
    u16 triCount;
    u16 deltaPointCount;
    u16 floatPointCount;
    u16 pointCount;
    u16 uvCount;
    u16 colorCount;
    u8 pad3C[2];
    u8 loaded;
} ModelParts;
/* Level/destination record handed to the effect loader. */
typedef struct {
    u8 pad0[0x10];
    s32 effects;
    u8 pad14[8];
    s16 effectBank;
} LevelDest;
s32 stream_seek_to(s32 *, s32, s32);
int stream_get_saved_pos(char *);
s32 compute_group_bounds();
s32 load_delta_vec3s();
s32 load_triangle_records();
s32 load_s16_vec3s();
s32 load_s16_pairs();
s32 load_color_records();
s32 load_float_points();
s32 stream_read_s16();
s32 load_effect_records();
s32 load_s16_vec3s_alt();
extern s32 *gLevelStream;
extern ModelPartOffsets *gModelEntries;
extern s32 D_8007BF20[];
extern s32 D_8007BF30[];

/**
 * Loads every part of model objectId from the level stream into the buffer
 * pointers already assigned to model for the given slot: effect records
 * (when the entry has an effects offset), float points, points (in the
 * alternate format when the entry's flag is set), delta points, triangles,
 * UVs and colours. It then computes the model's bounds, records the slot in
 * the entry, marks the model loaded and restores the stream position.
 */
void load_model_parts(s32 objectId, s32 slot, ModelParts *model, LevelDest *dest)
{
    s32 savedPos;

    savedPos = stream_get_saved_pos((char *)gLevelStream);
    if (gModelEntries[objectId].effectsOffset != 0) {
        stream_seek_to(gLevelStream, gModelEntries[objectId].effectsOffset, 0);
        load_effect_records(dest->effects, dest->effectBank, D_8007BF20[slot], D_8007BF30[slot]);
    }
    stream_seek_to(gLevelStream, gModelEntries[objectId].floatPointsOffset, 0);
    stream_read_s16(gLevelStream);
    load_float_points(model->floatPoints, model->floatPointCount);
    stream_seek_to(gLevelStream, gModelEntries[objectId].pointsOffset, 0);
    if (gModelEntries[objectId].useAltPoints == 1) {
        load_s16_vec3s_alt(model->points, model->pointCount);
    } else {
        load_s16_vec3s(model->points, model->pointCount);
    }
    stream_seek_to(gLevelStream, gModelEntries[objectId].deltaPointsOffset, 0);
    load_delta_vec3s(model->deltaPoints, model->deltaPointCount);
    stream_seek_to(gLevelStream, gModelEntries[objectId].trianglesOffset, 0);
    load_triangle_records(model->triangles, model->triCount);
    stream_seek_to(gLevelStream, gModelEntries[objectId].uvOffset, 0);
    load_s16_pairs(model->uvs, model->uvCount);
    stream_seek_to(gLevelStream, gModelEntries[objectId].colorOffset, 0);
    load_color_records(model->colors, model->colorCount);
    compute_group_bounds(model);
    gModelEntries[objectId].slot = slot;
    model->loaded = 1;
    stream_seek_to(gLevelStream, savedPos, 0);
}
