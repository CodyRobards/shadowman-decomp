typedef struct { char pad[0x30]; u8 flag; char pad2[3]; } E34;
typedef struct { s16 x; s16 y; s16 z; } S3;
s16 stream_read_s16(s32);
extern E34 gLevels[];
extern s32 gLevelStream;
extern s32 gLevelId;

void load_s16_vec3s_alt(S3 *arg0, s32 arg1) {
    s16 temp_s2;
    s16 temp_v0;

    do {
        arg0->x = stream_read_s16(gLevelStream);
        arg0->y = stream_read_s16(gLevelStream);
        temp_s2 = stream_read_s16(gLevelStream);
        temp_v0 = stream_read_s16(gLevelStream);
        if (gLevels[gLevelId].flag & 1) {
            arg0->z = temp_v0;
        } else {
            arg0->z = temp_s2;
        }
        arg0++;
        arg1 -= 1;
    } while (arg1 != 0);
}

