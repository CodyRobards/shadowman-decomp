typedef struct { u32 w0; u32 w1; } Gfx_802245B8;
typedef struct {
    u8 pad_00[0x3C];
    union { u16 half; s32 word; } flags;
    u32 dl40;
    u32 dl44;
    u32 dl48;
    u32 seg4C;
} Obj_802245B8;
extern s32 gView;
extern s32 gLightCount;
extern u32 gLoadedObject;
extern Gfx_802245B8 *gDisplayListPosLayer0;
extern Gfx_802245B8 *gDisplayListPos;
extern Gfx_802245B8 *gDisplayListPosLayer2;
s32 build_view_matrix(s32, f32 *);
void *alloc_fixed_matrix(void);
void convert_float_matrix_to_fixed(f32 *, void *);
Gfx_802245B8 *alloc_display_list(s32);
Gfx_802245B8 *emit_light_commands(Gfx_802245B8 *, f32 *);
void queue_pending_other_mode_l_layer0(u16);
void queue_pending_other_mode_l_layer1(u16);
void queue_pending_other_mode_l_layer2(u16);
void emit_othermode_layer0(u16);
void emit_othermode_layer1(u16);
void emit_othermode_layer2(u16);

#define CMD(pkt, a, b) { Gfx_802245B8 *_g = (pkt); _g->w0 = (a); _g->w1 = (u32)(b); }

/**
 * Builds a model's display list from its combined view matrix: makes the
 * fixed-point matrix, emits light commands when flag 8 is set and lights
 * exist, writes the segment/matrix/end commands, and for type-1 objects
 * enqueues each layer's display list (with its other-mode word) onto the
 * layer 0/1/2 queues.
 */
void build_and_enqueue_model_display_list(void *unused, Obj_802245B8 *modelObj) {
    f32 combinedMatrix[16];
    s32 setOtherModeA = 0;
    s32 setOtherModeB = 0;
    void *fixedMatrix;
    Gfx_802245B8 *modelDisplayList;
    Gfx_802245B8 *dlWritePos;

    if (build_view_matrix(gView + 0x3C, combinedMatrix) == 0) {
        return;
    }
    fixedMatrix = alloc_fixed_matrix();
    if (fixedMatrix == 0) {
        return;
    }
    convert_float_matrix_to_fixed(combinedMatrix, fixedMatrix);
    if ((modelObj->flags.half & 8) && gLightCount != 0) {
        modelDisplayList = alloc_display_list(gLightCount + 6);
        if (modelDisplayList == 0) {
            return;
        }
        dlWritePos = emit_light_commands(modelDisplayList, combinedMatrix);
        setOtherModeA = 0x38;
    } else {
        modelDisplayList = alloc_display_list(4);
        if (modelDisplayList == 0) {
            return;
        }
        dlWritePos = modelDisplayList;
        setOtherModeB |= 0x38;
    }
    if (modelObj->flags.half & 1) {
        setOtherModeA |= 7;
    } else {
        setOtherModeB |= 7;
    }
    CMD(dlWritePos++, 0xDB060004, modelObj->seg4C);
    if (modelObj->flags.word & 0x80) {
        CMD(dlWritePos++, 0xDB060008, gLoadedObject);
    }
    CMD(dlWritePos++, 0xDA380000, fixedMatrix);
    CMD(dlWritePos++, 0xDF000000, 0);
    if ((modelObj->flags.word & 0x7F) == 1) {
        if (modelObj->dl40 != 0) {
            queue_pending_other_mode_l_layer0(setOtherModeA);
            emit_othermode_layer0(setOtherModeB);
            CMD(gDisplayListPosLayer0++, 0xDE000000, modelDisplayList);
            CMD(gDisplayListPosLayer0++, 0xDE000000, modelObj->dl40);
        }
        if (modelObj->dl44 != 0) {
            queue_pending_other_mode_l_layer1(setOtherModeA);
            emit_othermode_layer1(setOtherModeB);
            CMD(gDisplayListPos++, 0xDE000000, modelDisplayList);
            CMD(gDisplayListPos++, 0xDE000000, modelObj->dl44);
        }
        if (modelObj->dl48 != 0) {
            queue_pending_other_mode_l_layer2(setOtherModeA);
            emit_othermode_layer2(setOtherModeB);
            CMD(gDisplayListPosLayer2++, 0xDE000000, modelDisplayList);
            CMD(gDisplayListPosLayer2++, 0xDE000000, modelObj->dl48);
        }
    }
}
