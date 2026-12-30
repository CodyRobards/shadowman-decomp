typedef struct { short a,b,c; } R;
s16 stream_read_s16(s32);
extern s32 gLevelStream;
void load_s16_vec3s(R *arg0, s32 arg1) {
    s32 *__base_D_8005E9FC;
    R *p = arg0;
    s32 n = arg1;
    do {
        do { do { n -= 1;
        __base_D_8005E9FC = &gLevelStream;
        p->a = stream_read_s16(*__base_D_8005E9FC);
        p->b = stream_read_s16(*__base_D_8005E9FC);
        p->c = stream_read_s16(*__base_D_8005E9FC); } while (0);
        p++; } while (0);
    } while (n != 0);
}
