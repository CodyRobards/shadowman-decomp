/* A model's child part: vertCount vertices starting at firstVert in the
 * model's vertex arrays, placed by the 3x4 matrix at +0x0C (0x30 bytes). */
typedef struct {
    u8 pad0[6];
    u16 vertCount;
    u16 firstVert;
    u8 padA[2];
    u8 mtx[0x30];
} ModelChild;
/* A model part row: vertCount vertices from firstVert, plus its range
 * of childCount children in the model's children array at childStart. */
typedef struct {
    u8 pad0[4];
    u16 vertCount;
    u16 childCount;
    u16 firstVert;
    u16 childStart;
} ModelPart;
/* Per-model part table: partCount rows, with each part's world matrix
 * (0x40 bytes apart) supplied by the instance. */
typedef struct {
    u16 partCount;
    u8 pad2[6];
    ModelPart *parts;
    ModelChild *children;
} ModelInfo;
typedef struct {
    u8 pad0[0x3C];
    u16 flags;
} ModelRecord;
/* The object being drawn: its model record at +0x64, draw flags at
 * +0x78, and a nonzero visible marker at +0x80 gating the whole pass. */
typedef struct {
    u8 pad0[0x64];
    ModelRecord *model;
    u8 pad68[0x10];
    u16 flags;
    u8 pad7A[6];
    s32 visible;
} InstanceObject;
/* One placed instance of a model: per-part matrices at +0x40, the model
 * info table at +0x48, and source element data at +0x4C (consumed by
 * transform_instance_part_vertices when nonzero). */
typedef struct {
    u8 pad0[0x40];
    u8 *matrices;
    u8 pad44[4];
    ModelInfo *info;
    s32 srcElems;
} InstanceData;
typedef struct {
    u8 pad0[0x3C];
    f32 mtx[12];
} ViewMatrix;

extern s32 gLoadedObject;
extern ViewMatrix *gView;
extern ModelRecord *gActiveModel;
extern u8 gCamera[];

void build_transition_display_lists(void *, s32);
void build_instance_vertex_lights(u8 *);
void push_view_matrix(f32 *);
void pop_view_matrix(f32 *);
void multiply_3x4_matrices(f32 *, void *, void *);
s32 transform_and_clip_vertices(u16, void *, u16, s16 *);
void transform_instance_part_vertices(void *, void *);
void update_area_transition_if_active(void);

/**
 * Builds the transition display lists for one model instance, if any of
 * its parts is on screen. Sets gActiveModel from the object, then (when
 * the object's visible marker is nonzero) pushes the view matrix,
 * scales it by a ROM constant, and for every part - and each of its
 * children - combines view x part matrix and transforms/clips the
 * part's vertices. clipAndMask accumulates the AND of per-part clip
 * masks and clipOrFlags the OR of all vertex clip flags. If everything
 * is clipped away (clipAndMask stays nonzero) nothing is built.
 * Otherwise the object's flags supply the transition-face select bit
 * (cleared when no vertex was clipped, i.e. the instance is fully in
 * the frustum), the optional instance element transform and vertex
 * lighting setup run when their conditions call for it, and
 * build_transition_display_lists() emits the lists. The camera object
 * gets an extra update_area_transition_if_active() call while its matrix is pushed.
 */
void build_transition_lists_for_instance(InstanceObject *obj, InstanceData *inst) {
    u8 combinedMtx[0x30];
    s16 clipOrFlags;
    s16 clipAndMask;
    s32 index;
    s32 childIndex;
    ModelInfo *info;
    ModelPart *part;
    ModelChild *child;
    u8 *partMatrices;

    gActiveModel = obj->model;
    info = inst->info;
    if ((gLoadedObject = obj->visible) != 0) {
        push_view_matrix(gView->mtx);
        for (index = 0; index < 12; index++) {
            gView->mtx[index] *= *(f32 *) 0x202628;
        }
        part = info->parts;
        clipAndMask = 0xFF;
        partMatrices = inst->matrices;
        clipOrFlags = 0;
        for (index = 0; index < info->partCount; index++, part++, partMatrices += 0x40) {
            do { multiply_3x4_matrices(gView->mtx, partMatrices, combinedMtx);
            clipAndMask &= transform_and_clip_vertices(part->firstVert, combinedMtx, part->vertCount, &clipOrFlags);
            if (part->childCount != 0) {
                child = &info->children[part->childStart];
                for (childIndex = 0; childIndex < part->childCount; childIndex++, child++) {
                    multiply_3x4_matrices(gView->mtx, child->mtx, combinedMtx);
                    clipAndMask &= transform_and_clip_vertices(child->firstVert, combinedMtx, child->vertCount, &clipOrFlags);
                }
            } } while (0);
        }
        if (obj == (InstanceObject *) gCamera) {
            update_area_transition_if_active();
        }
        pop_view_matrix(gView->mtx);
        if (clipAndMask == 0) {
            clipAndMask = obj->flags;
            if (clipOrFlags == 0 && (clipAndMask & 2)) {
                clipAndMask &= 0xFFFD;
            }
            if (inst->srcElems != 0) {
                transform_instance_part_vertices(gActiveModel, inst);
            }
            if (gActiveModel->flags & 8) {
                build_instance_vertex_lights((u8 *) obj);
            }
            build_transition_display_lists(obj, (clipAndMask >> 1) & 1);
        }
    }
}
