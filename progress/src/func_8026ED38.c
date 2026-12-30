s32 memBlockAllocZeroed();
s32 init_stream_reader();
s32 close_stream();
s32 stream_read_u8();
s16 stream_read_s16();
f32 stream_read_f32();
extern s32 D_800312B4[];

typedef struct {
    u8 pad0[8];
    s32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    u8 pad28[4];
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Entry8026ED38;

Entry8026ED38 *func_8026ED38(s32 arg0, s16 arg1) {
    s32 p;
    s32 n;
    s32 id;
    Entry8026ED38 *buf;
    Entry8026ED38 *e;

    if (arg0 != 0 && arg1 != -1) {
        p = init_stream_reader(arg0, arg1);
        n = stream_read_u8(p) & 0xFF;
        buf = (Entry8026ED38 *) memBlockAllocZeroed(n * sizeof(Entry8026ED38), 2, 0);
        e = buf;
        while (n--) {
            id = stream_read_u8(p) & 0xFF;
            if (id) {
                e->unk8 = D_800312B4[id - 1];
            }
            e->unkC = stream_read_f32(p);
            e->unk10 = stream_read_f32(p);
            e->unk14 = stream_read_f32(p);
            e->unk18 = stream_read_f32(p);
            e->unk1C = stream_read_f32(p);
            e->unk20 = stream_read_f32(p);
            e->unk24 = stream_read_f32(p);
            e->unk2C = stream_read_s16(p);
            e->unk2E = stream_read_s16(p);
            e->unk30 = stream_read_s16(p);
            e->unk34 = stream_read_s16(p);
            e++;
        }
        close_stream(p);
        return buf;
    }
}

