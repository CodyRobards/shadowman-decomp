void *allocZeroedBlock(s32, s32, s32);
void *memBlockAllocZeroed(s32, s32, s32);
void memBlockFree(void *);
void *func_80104C50(s32, s16);
void func_80104DE0(void *);
void read_stream_bytes(void *, s32, s32, void *);
u16 stream_read_s16(void *);
s32 stream_read_u32(void *);
extern u16 D_8002D440;

typedef struct { s16 x, y, z; } Tri_8023CA64;
typedef struct { u8 b[0xC]; } Vtx_8023CA64;
typedef struct {
    s32 unk0;
    u16 unk4, unk6, unk8;
    u8 pad_0A[2];
    s32 unkC[12];
} Part_8023CA64;
typedef struct {
    u16 numVerts;
    u16 numParts;
    u16 numIds;
    u8 pad_06[2];
    Vtx_8023CA64 *verts;
    Part_8023CA64 *parts;
    u16 *ids;
    Tri_8023CA64 *tris;
    s32 *words;
} Model_8023CA64;
typedef struct {
    u8 pad_00[8];
    Model_8023CA64 *model;
    u8 pad_0C[4];
    s32 unk10;
    s16 unk14;
} Owner_8023CA64;

void func_8023CA64(Owner_8023CA64 *owner, u8 flag) {
    Model_8023CA64 *model;
    void *file;
    u8 *p;
    s32 size;
    u32 i;
    Part_8023CA64 *part;
    Tri_8023CA64 *tmp;

    if (flag) {
        model = allocZeroedBlock(sizeof(Model_8023CA64), 2, 0);
    } else {
        model = memBlockAllocZeroed(sizeof(Model_8023CA64), 2, 0);
    }
    file = func_80104C50(owner->unk10, owner->unk14);
    stream_read_u32(file);
    model->numVerts = stream_read_s16(file);
    model->numParts = stream_read_s16(file);
    model->numIds = stream_read_s16(file);
    D_8002D440 = stream_read_s16(file);
    size = model->numVerts * 0x10;
    size += model->numParts * sizeof(Part_8023CA64);
    if (flag) {
        p = allocZeroedBlock(size, 2, 0);
    } else {
        p = memBlockAllocZeroed(size, 2, 0);
    }
    model->words = (s32 *)p;
    p += model->numVerts * sizeof(s32);
    model->verts = (Vtx_8023CA64 *)p;
    p += model->numVerts * sizeof(Vtx_8023CA64);
    model->parts = (Part_8023CA64 *)p;
    model->ids = allocZeroedBlock(model->numIds * sizeof(u16), 2, 0);
    model->tris = allocZeroedBlock(D_8002D440 * sizeof(Tri_8023CA64), 2, 0);
    read_stream_bytes(model->words, 4, model->numVerts, file);
    read_stream_bytes(model->verts, 0xC, model->numVerts, file);
    part = model->parts;
    for (i = 0; i < model->numParts; i++, part++) {
        part->unk0 = stream_read_u32(file);
        part->unk4 = stream_read_s16(file);
        part->unk6 = stream_read_s16(file);
        part->unk8 = stream_read_s16(file);
        read_stream_bytes(part->unkC, 4, 0xC, file);
    }
    read_stream_bytes(model->ids, 2, model->numIds, file);
    tmp = allocZeroedBlock(D_8002D440 * sizeof(Tri_8023CA64), 2, 0);
    read_stream_bytes(tmp, 6, D_8002D440, file);
    for (i = 0; i < D_8002D440; i++) {
        model->tris[i] = tmp[model->ids[i]];
    }
    memBlockFree(tmp);
    func_80104DE0(file);
    owner->model = model;
}

