void draw_model_with_view_matrix();
void build_transition_display_lists();
void build_and_enqueue_model_display_list();
s32 transform_and_project_vertices();
extern s32 gLoadedObject;
extern u8 *gView;

typedef struct {
    char pad0[0x32];
    u16 m32;
    char pad34[8];
    u32 m3C;
} Rec;
typedef struct {
    char pad0[0x64];
    Rec *m64;
} Obj;

/**
 * Project and draw a model if one is loaded. Models with flag bits set (record flags & 0x7F) are
 * enqueued directly, bit 2 of the flags halfword takes the view-matrix draw path, and otherwise the 12
 * floats of the view matrix at gView+0x3C are scaled by a constant, the vertices are
 * transformed/projected, and display lists are built with drawMode remapped from the clip result (all
 * inside -> 0, partly clipped -> 1; all clipped returns).
 */
void project_and_draw_model(Obj *modelObject, s32 drawMode) {
    Rec *modelRecord = modelObject->m64;
    s16 viewIndex;

    s32 clipResult;
    f32 *viewFloat;

    if (gLoadedObject != 0) {
        if (modelRecord->m3C & 0x7F) {
            build_and_enqueue_model_display_list(modelObject, modelRecord);
            return;
        }
        if (*(u16 *)((u8 *)modelRecord + 0x3C) & 4) {
            draw_model_with_view_matrix(modelObject, drawMode & 0xFF);
            return;
        }
        for (viewIndex = 0; viewIndex < 0xC; viewIndex++) {
            viewFloat = (f32 *)(gView + viewIndex * 4);
            viewFloat[0xF] = viewFloat[0xF] * *(f32 *)0x200190;
        }
        clipResult = transform_and_project_vertices(modelRecord, 0, modelObject->m64->m32, drawMode & 0xFF);
        switch ((u32)clipResult) {
        case 0:
            return;
        case 1:
            drawMode = 0;
            break;
        case 2:
            drawMode = 1;
            break;
        }
        build_transition_display_lists(modelObject, drawMode & 0xFF);
    }
}

