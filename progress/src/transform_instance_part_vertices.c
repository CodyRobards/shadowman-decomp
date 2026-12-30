typedef struct {
    char pad00[4];
    s16 vertCount;
    s16 childCount;
    s16 firstVert;
    u16 childStart;
} ModelPartRow;

typedef struct {
    s16 pad00[3];
    s16 vertCount;
    s16 firstVert;
    s16 pad0A;
    u8 mtx[0x30];
} ModelChildRow;

typedef struct {
    s32 pad00[2];
    ModelPartRow *parts;
    ModelChildRow *children;
} InstanceModelInfo;

typedef struct {
    u8 bytes[0x40];
} PartMatrix;

typedef struct {
    u8 bytes[8];
} VertexElem;

typedef struct {
    char pad00[0x3E];
    s16 partCount;
    PartMatrix *partMatrices;
    s32 unk44;
    InstanceModelInfo *info;
    VertexElem *srcElems;
} InstanceData8023;

typedef struct {
    char pad00[0x28];
    VertexElem *dstElems;
} ModelRecord8023;

void transform_model_row_vertices(s8 *, f32 *, s16, s8 *);

/**
 * Transform the instance's source elements by each model part's (and each
 * child's) matrix into the model record's destination elements. For every
 * part row: the row's vertCount vertices at firstVert are transformed by
 * the part matrix (0x40-byte stride), then each child in
 * children[childStart .. childStart+childCount) transforms its own
 * vertCount vertices at its firstVert by the child's 3x4 matrix.
 * Called by build_transition_lists_for_instance when srcElems is nonzero.
 */
void transform_instance_part_vertices(ModelRecord8023 *modelRecord, InstanceData8023 *inst) {
    PartMatrix *partMatrix = inst->partMatrices;
    InstanceModelInfo *info = inst->info;
    VertexElem *dstElems = modelRecord->dstElems;
    s32 partIndex;
    ModelPartRow *part = info->parts;

    for (partIndex = 0; partIndex < inst->partCount; partIndex++, partMatrix++, part++) {
        u8 *unusedChild;
        ModelChildRow *childBase;
        u16 childStart;
        s32 childIndex;
        s32 childCount;
        s32 childLimit, firstVert;

        transform_model_row_vertices((s8 *)&dstElems[part->firstVert], (f32 *)partMatrix, part->vertCount, (s8 *)&inst->srcElems[part->firstVert]);
        childIndex = 0;
        childStart = part->childStart;
        childCount = part->childCount;
        childBase = &info->children[childStart];
        if (childIndex < childCount) {
            s32 limit = part->childCount;
            ModelChildRow *childPart = childBase;
            for (; childIndex < limit; childIndex++, childPart++) {
                s32 vertCount = childPart->vertCount;
                s32 childFirstVert = childPart->firstVert;
                transform_model_row_vertices((s8 *)&dstElems[childFirstVert], (f32 *)childPart->mtx, vertCount, (s8 *)&inst->srcElems[childFirstVert]);
            }
        }
    }
}
