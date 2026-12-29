s32 stream_read_u32(s32);
void func_80241EAC(void);
extern s32 D_8005E9FC;
typedef struct { s8 a, b, c, d; s16 e; s16 pad[3]; } Ent;
extern Ent D_8006A920[8];

void func_80241DC0(void) {
    Ent *p;
    s32 i;

    func_80241EAC();
    stream_read_u32(D_8005E9FC);
    for (i = 0, p = D_8006A920; i < 8; i++, p++) {
        p->a = stream_read_u32(D_8005E9FC);
        p->b = stream_read_u32(D_8005E9FC);
        p->c = stream_read_u32(D_8005E9FC);
        p->d = stream_read_u32(D_8005E9FC);
        p->e = stream_read_u32(D_8005E9FC) * 2;
    }
}

