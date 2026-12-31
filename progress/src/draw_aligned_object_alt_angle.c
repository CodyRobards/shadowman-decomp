typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    u8 pad0[0x54];
    Vec3 position;
    u8 pad60[0x6C - 0x60];
    u8 direction[4];
} AlignedObjectSource;

typedef struct {
    u8 unk0[0x18];
    f32 angleX;
    f32 angleY;
    f32 angleZ;
    Vec3 position;
    f32 scale;
    u8 matrix[0x30];
    s32 model;
    s32 unk68;
    s32 unk6C;
    u8 tintIndex;
    u8 pad71[0xF];
    s32 modelList;
    u8 pad84[0xC];
} TempDrawObject;

extern s32 D_8002C7B4;
s32 acquire_object(s32);
s32 get_model(s32, f32);
f32 compute_life_scale(void *, f32, f32);
void build_direction_matrix(void *, void *);
void draw_object(void *, s32, s32, s32);

/**
 * Draws one aligned object: fills a temporary draw_object record with the
 * source object's position, model 0x17, zero Euler angles except a fixed
 * Y angle, and a scale faded by the object's remaining life, builds the
 * orientation matrix from the source's direction vector, then draws it.
 * Does nothing if acquire_object cannot supply the model list.
 */
void draw_aligned_object_alt_angle(AlignedObjectSource *sourceObject) {
    TempDrawObject tempDrawObject;

    tempDrawObject.modelList = acquire_object(D_8002C7B4);
    if (tempDrawObject.modelList != 0) {
        tempDrawObject.position = sourceObject->position;
        tempDrawObject.model = get_model(0x17, 0.0f);
        tempDrawObject.angleZ = 0.0f;
        tempDrawObject.angleX = 0.0f;
        tempDrawObject.angleY = *(f32 *)0x21697C;
        tempDrawObject.unk6C = 0;
        tempDrawObject.unk68 = 0;
        tempDrawObject.tintIndex = 0xFF;
        tempDrawObject.scale = compute_life_scale(sourceObject, 1.0f, 0.95f);
        build_direction_matrix(sourceObject->direction, tempDrawObject.matrix);
        draw_object(&tempDrawObject, 2, 6, -1);
    }
}
