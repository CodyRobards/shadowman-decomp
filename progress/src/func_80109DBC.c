typedef struct { f32 x, y, z; } Vec3_9DBC;
Vec3_9DBC *memBlockAllocZeroed();
s32 func_80104E4C();
void func_80109870();
void play_sound_at();
u32 randomNext(void);
s32 stream_read_u8();
s16 stream_read_s16();
s32 stream_read_u32();
extern u32 D_8005EA0C;
extern s32 D_8004DF44;
extern s32 D_8005E9FC;

void func_80109DBC(void) {
    s16 n;
    Vec3_9DBC *p;
    u8 saved;
    u8 count;
    u8 r;
    s16 a;
    u8 b;
    u32 *g;

    if (D_8004DF44 != -1) {
        func_80104E4C(D_8005E9FC, D_8004DF44, 0);
        n = stream_read_u32(D_8005E9FC);
        stream_read_u32(D_8005E9FC);
        g = &D_8005EA0C;
        saved = ((u8 *)g)[3];
        p = memBlockAllocZeroed(n * 12, 2, 0);
        while (--n != -1) {
            D_8005EA0C = stream_read_u8(D_8005E9FC);
            p->x = stream_read_u32(D_8005E9FC);
            p->y = stream_read_u32(D_8005E9FC);
            p->z = stream_read_u32(D_8005E9FC);
            switch (stream_read_u8(D_8005E9FC)) {
            case 0:
                play_sound_at(p, 0x7F, stream_read_s16(D_8005E9FC));
                break;
            case 1:
                count = stream_read_u8(D_8005E9FC);
                a = stream_read_s16(D_8005E9FC);
                b = stream_read_u8(D_8005E9FC);
                r = (s32)randomNext() % count;
                while (--count != 0xFF) {
                    if (count == r) {
                        func_80109870(p, stream_read_s16(D_8005E9FC), a, b);
                    } else {
                        stream_read_s16(D_8005E9FC);
                    }
                }
                break;
            }
            p++;
        }
        D_8005EA0C = saved;
    }
}


