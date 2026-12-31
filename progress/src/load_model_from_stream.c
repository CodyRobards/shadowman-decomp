void *alloc_zeroed_block(s32, s32, s32);
void *mem_block_alloc_zeroed(s32, s32, s32);
void mem_block_free(void *);
void *init_stream_reader(s32, s16);
void close_stream(void *);
void read_stream_bytes(void *, s32, s32, void *);
u16 stream_read_s16(void *);
s32 stream_read_u32(void *);
extern u16 gModelTriPoolCount;

typedef struct { s16 v0, v1, v2; } ModelTri;
typedef struct { u8 b[0xC]; } ModelVertex;
typedef struct {
    s32 word0;
    u16 short4, short6, short8;
    u8 pad_0A[2];
    s32 wordsC[12];
} ModelPart;
typedef struct {
    u16 numVerts;
    u16 numParts;
    u16 numTriIndices;
    u8 pad_06[2];
    ModelVertex *verts;
    ModelPart *parts;
    u16 *triIndices;
    ModelTri *tris;
    s32 *vertsWords;
} ModelData;
typedef struct {
    u8 pad_00[8];
    ModelData *model;
    u8 pad_0C[4];
    s32 streamId;
    s16 streamArg;
} ModelOwner;

/**
 * Loads a model from the stream identified by the owner's streamId/streamArg
 * and stores it in owner->model. The stream header gives the vertex, part
 * and triangle-index counts plus the size of the pooled triangle table
 * (gModelTriPoolCount). One block holds the per-vertex words, the 12-byte
 * vertices and the parts; the index array and triangles are separate.
 * After reading, the pooled triangles are expanded through the index
 * array into model->tris. When altAllocator is set the model and main
 * block come from alloc_zeroed_block instead of mem_block_alloc_zeroed (the
 * index/triangle allocations always use alloc_zeroed_block).
 */
void load_model_from_stream(ModelOwner *owner, u8 altAllocator) {
    ModelData *model;
    void *file;
    u8 *blockCursor;
    s32 blockSize;
    u32 i;
    ModelPart *part;
    ModelTri *triPool;

    if (altAllocator) {
        model = alloc_zeroed_block(sizeof(ModelData), 2, 0);
    } else {
        model = mem_block_alloc_zeroed(sizeof(ModelData), 2, 0);
    }
    file = init_stream_reader(owner->streamId, owner->streamArg);
    stream_read_u32(file);
    model->numVerts = stream_read_s16(file);
    model->numParts = stream_read_s16(file);
    model->numTriIndices = stream_read_s16(file);
    gModelTriPoolCount = stream_read_s16(file);
    blockSize = model->numVerts * 0x10;
    blockSize += model->numParts * sizeof(ModelPart);
    if (altAllocator) {
        blockCursor = alloc_zeroed_block(blockSize, 2, 0);
    } else {
        blockCursor = mem_block_alloc_zeroed(blockSize, 2, 0);
    }
    model->vertsWords = (s32 *)blockCursor;
    blockCursor += model->numVerts * sizeof(s32);
    model->verts = (ModelVertex *)blockCursor;
    blockCursor += model->numVerts * sizeof(ModelVertex);
    model->parts = (ModelPart *)blockCursor;
    model->triIndices = alloc_zeroed_block(model->numTriIndices * sizeof(u16), 2, 0);
    model->tris = alloc_zeroed_block(gModelTriPoolCount * sizeof(ModelTri), 2, 0);
    read_stream_bytes(model->vertsWords, 4, model->numVerts, file);
    read_stream_bytes(model->verts, 0xC, model->numVerts, file);
    part = model->parts;
    for (i = 0; i < model->numParts; i++, part++) {
        part->word0 = stream_read_u32(file);
        part->short4 = stream_read_s16(file);
        part->short6 = stream_read_s16(file);
        part->short8 = stream_read_s16(file);
        read_stream_bytes(part->wordsC, 4, 0xC, file);
    }
    read_stream_bytes(model->triIndices, 2, model->numTriIndices, file);
    triPool = alloc_zeroed_block(gModelTriPoolCount * sizeof(ModelTri), 2, 0);
    read_stream_bytes(triPool, 6, gModelTriPoolCount, file);
    for (i = 0; i < gModelTriPoolCount; i++) {
        model->tris[i] = triPool[model->triIndices[i]];
    }
    mem_block_free(triPool);
    close_stream(file);
    owner->model = model;
}
