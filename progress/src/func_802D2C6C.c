typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} EvtRec;

s32 init_stream_reader(s32 *, s32);
void close_stream(s32);
void func_802322A4(f32 *);
s16 stream_read_s16(s32);
s32 stream_read_u32(s32);
f32 stream_read_f32(s32);
void create_task();
s32 *func_80261408();
extern char D_2D2A50[];
extern EvtRec D_8007C448[];

s32 func_802D2C6C(s32 *arg0, s16 arg1)
{
    s32 file;
    s32 result;
    s32 i;
    s32 count;
    s32 id;

    result = 0;
    file = init_stream_reader(arg0, arg1);
    if (file != 0) {
        if ((stream_read_u32(file) == 0x45657674) && (stream_read_u32(file) == 0x76303032)) {
            count = stream_read_s16(file);
            for (i = 0; i < count; i++) {
                id = stream_read_s16(file);
                stream_read_u32(file);
                stream_read_s16(file);
                stream_read_s16(file);
                stream_read_s16(file);
                D_8007C448[i].unk0 = stream_read_u32(file);
                D_8007C448[i].unk4 = stream_read_u32(file);
                stream_read_u32(file);
                stream_read_u32(file);
                stream_read_u32(file);
                stream_read_u32(file);
                D_8007C448[i].unk8 = stream_read_f32(file);
                D_8007C448[i].unk10 = stream_read_f32(file);
                D_8007C448[i].unk18 = stream_read_f32(file);
                D_8007C448[i].unkC = stream_read_f32(file);
                D_8007C448[i].unk14 = stream_read_f32(file);
                D_8007C448[i].unk1C = stream_read_f32(file);
                func_802322A4(&D_8007C448[i].unk8);
                create_task(func_80261408()[id], &D_8007C448[i], 0, D_2D2A50, 0x800);
            }
        }
        close_stream(file);
    }
    return result;
}

