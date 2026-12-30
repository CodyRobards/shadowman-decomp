typedef struct { s8 a[4]; s32 b; } Row;
extern s8 stream_read_u8(s32);
extern s32 stream_read_color24(s32);
extern s32 gLevelStream;
void load_color_records(Row *arg0, s32 arg1) {
    s32 *__base_D_8005E9FC;
    Row *p = arg0;
    s32 n = arg1;
    do {
        do {
            n -= 1;
            __base_D_8005E9FC = &gLevelStream;
            p->a[0] = stream_read_u8(*__base_D_8005E9FC);
            p->a[1] = stream_read_u8(*__base_D_8005E9FC);
            p->a[2] = stream_read_u8(*__base_D_8005E9FC);
            p->b = stream_read_color24(*__base_D_8005E9FC);
            p = (Row *)((s8 *)p + 8);
        } while (0);
    } while (n != 0);
}
