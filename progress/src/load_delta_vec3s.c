s32 stream_read_s16(s32);
extern s32 gLevelStream;

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} Vec80232DD0;

void load_delta_vec3s(Vec80232DD0 *v, s32 count) {
    u16 x, y, z;

    x = y = z = 0;
    do {
        count--;
        v->x = x + stream_read_s16(gLevelStream);
        v->y = y + stream_read_s16(gLevelStream);
        v->z = z + stream_read_s16(gLevelStream);
        x = v->x;
        y = v->y;
        z = v->z;
        v++;
    } while (count != 0);
}

