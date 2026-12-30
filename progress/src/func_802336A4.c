u8 stream_read_u8(s32);
s16 stream_read_s16(s32);
f32 stream_read_f32(s32);
extern s32 gLevelStream;
typedef struct { s16 a,b; f32 x[6]; } Row;
void func_802336A4(Row *arg0, s32 arg1) {
    s32 *__base_D_8005E9FC;
    Row *p = arg0;
    s32 n = arg1;
    do {
        n -= 1;
        __base_D_8005E9FC = &gLevelStream;
        p->a = stream_read_u8(*__base_D_8005E9FC);
        p->b = stream_read_s16(*__base_D_8005E9FC);
        p->x[0] = stream_read_f32(*__base_D_8005E9FC);
        p->x[1] = stream_read_f32(*__base_D_8005E9FC);
        p->x[2] = stream_read_f32(*__base_D_8005E9FC);
        p->x[3] = stream_read_f32(*__base_D_8005E9FC);
        p->x[4] = stream_read_f32(*__base_D_8005E9FC);
        p->x[5] = stream_read_f32(*__base_D_8005E9FC);
        do { p++; } while (0);
    } while (n != 0);
}

