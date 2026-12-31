static __inline__ int __repair_inline(s32 a, s32 b) { return a < b; }
typedef struct {
    u8 count;
    u8 n1;
    u8 flags;
    u8 pad3;
    void *p4;
    void *p8;
} Part;

typedef struct {
    u8 pad0[0xC];
    u8 unkC[8];
    void *m14;
    void *m18;
    void *m1C;
    void *m20;
    void *m24;
    void *m28;
    Part *parts;
    u16 m30;
    u16 m32;
    u16 m34;
    u16 m36;
    u16 m38;
    u16 m3A;
    u16 m3C;
    u16 pad3E;
    u16 m40;
    u16 m42;
    u16 m44;
    u16 m46;
    u16 m48;
    u16 m4A;
    u16 pad4C[2];
    u16 m50;
    u16 m52;
} Obj;

typedef struct {
    u8 pad0[8];
    Obj *obj;
    u8 padC[4];
    s32 *m10;
    s16 m14;
} Holder;

void *alloc_zeroed_block();
void *mem_block_alloc_zeroed();
void empty_pre_archive_load_hook();
s32 init_stream_reader();
void close_stream();
s32 stream_at_end();
void read_stream_bytes();
void compute_shape_bounds();
void load_delta_vec3s();
void load_triangle_records();
void load_s16_vec3s();
void load_s16_pairs();
void load_color_records();
void load_float_points();
s8 stream_read_u8();
s16 stream_read_s16();
s32 stream_read_u32();
void load_texture_package();
extern s32 D_8002D400;
extern s32 D_8002D404;
extern s32 gLevelStream;
extern s32 gMaxVertexRange;
extern u8 gMaxVertexRangeLocked;

/**
 * Loads a streamed level object into its holder: reads the chunk header counts, allocates one zeroed
 * block carved into triangle, vertex, colour and point sub-buffers, fills them from the stream
 * (splitting delta vertices by part for 'EMan' chunks), then computes the shape bounds.
 */
void load_object_into_holder(Holder *holder, u8 useTrackedAlloc) {
    s32 s16PairCount;
    s32 colorCount;
    s32 floatPointCount;
    s32 size1;
    s32 size2;
    s32 hasParts;
    s32 a;
    s32 b;
    s32 s16Vec3Count;
    s32 deltaVertexCount;
    s32 size3;
    s32 size4;
    s32 size5;
    s32 totalSize;
    s32 r;
    s32 tag;
    s32 savedLevelStream;
    Obj *obj;
    u8 *ptr;
    u8 *mem;
    s32 size0;
    u32 i;
    s32 partCount;
    s32 temp;
    u8 *base;

    hasParts = 0;
    deltaVertexCount = 0;
    if (holder->m14 == -1) {
        holder->obj = NULL;
        return;
    }
    empty_pre_archive_load_hook(holder->m10, holder->m14);
    r = init_stream_reader(holder->m10, holder->m14);
    tag = stream_read_u32(r);
    if (tag == 0x454D7063) {
        load_texture_package(holder, r);
        return;
    }
    switch (tag) {
    case 0x454D616E:
        hasParts = 1;
        break;
    case 0x454D7063:
    case 0x454D7368:
        break;
    }
    switch (hasParts) {
    case 0:
        stream_read_u32(r);
        break;
    case 1:
        stream_read_u32(r);
        break;
    }
    a = stream_read_s16(r);
    b = stream_read_s16(r);
    s16Vec3Count = stream_read_s16(r);
    floatPointCount = stream_read_s16(r);
    colorCount = stream_read_s16(r);
    s16PairCount = stream_read_s16(r);
    if (gMaxVertexRange < b && gMaxVertexRangeLocked == 0) {
        gMaxVertexRange = b;
    }
    switch (hasParts) {
    case 0:
        deltaVertexCount = b;
        break;
    case 1:
        deltaVertexCount = 0;
        break;
    }
    size0 = 0;
    temp = ((a * 9 * 2 + 3) & ~3) + 0x54;
    size1 = temp;temp=0;
    size2 = size1 + ((deltaVertexCount * 6 + 3) & ~3);
    size3 = size2 + ((s16Vec3Count * 6 + 3) & ~3);
    size4 = size3 + ((s16PairCount * 4 + 3) & ~3);
    size5 = size4 + ((colorCount * 8 + 3) & ~3);
    totalSize = size5 + ((floatPointCount * 16 + 3) & ~3);
    if (useTrackedAlloc) {
        mem = alloc_zeroed_block(totalSize, 2, 0);
    } else {
        mem = mem_block_alloc_zeroed(totalSize, 2, 0);
    }
    obj = (Obj *)(mem + size0);
    obj->m14 = mem + 0x54;
    obj->m18 = mem + size1;
    obj->m20 = mem + size2;
    obj->m24 = mem + size3;
    obj->m28 = mem + size4;
    obj->m1C = mem + size5;
    obj->m30 = a;
    obj->m32 = b;
    obj->m36 = s16Vec3Count;
    obj->m38 = s16PairCount;
    obj->m3A = colorCount;
    obj->m34 = floatPointCount;
    obj->m3C = 15;
    D_8002D400++;
    D_8002D404 += totalSize;
    obj->m46 = stream_read_s16(r);
    obj->m48 = stream_read_s16(r);
    obj->m4A = stream_read_s16(r);
    obj->m40 = stream_read_s16(r);
    obj->m42 = stream_read_s16(r);
    obj->m44 = stream_read_s16(r);
    if (obj->m44 != 0) {
        obj->m44 += 2;
    }
    if (obj->m40 != 0) {
        obj->m40 += 2;
    }
    if (obj->m42 != 0) {
        obj->m42 += 2;
    }
    savedLevelStream = gLevelStream;
    gLevelStream = r;
    load_triangle_records(obj->m14, obj->m30);
    load_s16_vec3s(obj->m20, obj->m36);
    load_float_points(obj->m1C, obj->m34);
    load_color_records(obj->m28, obj->m3A);
    load_s16_pairs(obj->m24, obj->m38);
    if (hasParts == 0) {
        obj->parts = NULL;
        load_delta_vec3s(obj->m18, obj->m32);
    } else {
        stream_read_u32(r);
        if (useTrackedAlloc) {
            partCount = stream_read_s16(r);
            obj->parts = alloc_zeroed_block(partCount * 12, 2, 0);
            obj->parts->count = partCount;
            obj->parts->n1 = stream_read_s16(r);
            obj->parts->p4 = alloc_zeroed_block(obj->parts->n1, 2, 0);
            ptr = alloc_zeroed_block((6 * obj->m32) * obj->parts->count, 2, 0);
        } else {
            partCount = stream_read_s16(r);
            obj->parts = mem_block_alloc_zeroed(partCount * 12, 2, 0);
            obj->parts->count = partCount;
            obj->parts->n1 = stream_read_s16(r);
            obj->parts->p4 = mem_block_alloc_zeroed(obj->parts->n1, 2, 0);
            ptr = mem_block_alloc_zeroed((6 * obj->m32) * obj->parts->count, 2, 0);
        }
        read_stream_bytes(obj->parts->p4, 1, obj->parts->n1, r);
        for (i = 0; i < obj->parts->count; i++) {
            obj->parts[i].flags = stream_read_u8(r);
        }
        for (i = 0; i < obj->parts->count; i++) {
            obj->parts[i].count = obj->parts->count;
            if (obj->parts[i].flags & 1) {
                obj->parts[i].p8 = ptr;
                load_delta_vec3s(obj->parts[i].p8, obj->m32);
                ptr += obj->m32 * 6;
            }
        }
        obj->m18 = obj->parts->p8;
    }
    if (stream_at_end(r) == 0 && stream_read_u32(r) == 0x41544558) {
        obj->m50 = stream_read_s16(r);
        obj->m52 = stream_read_s16(r);
    }
    gLevelStream = savedLevelStream;
    close_stream(r);
    compute_shape_bounds(obj, obj->unkC);
    holder->obj = obj;
}

