s32 func_80103480();
extern s32 *D_8005979C;

typedef struct { u8 pad[4]; u8 w; u8 h; u8 pad2[6]; s32 *data; } M;

void func_8022BE9C(M *m) {
    s32 *src = m->data;
    u32 row;
    u32 col;
    s32 t0 = 4;
    for (row = 0; row < m->h; row++, t0 += 4) {
        for (col = 0; col < m->w; col++) {
            D_8005979C[row * m->w + col] = *(s32 *)((char *)(src + col * m->w) + m->w * 4 - t0);
        }
    }
    func_80103480(m->data, D_8005979C, m->w * m->h * 4);
}
