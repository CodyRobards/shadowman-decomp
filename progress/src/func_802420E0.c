typedef struct { char pad[0xC]; s8 f[1]; } S;
typedef struct { s32 flags; char pad[0xC]; } E;
extern S gPaletteAnimState;
extern E *D_8005E90C;
u8 stream_read_u8(s32);
s32 stream_read_s16(s32);
void func_802420E0(s32 arg0) {
    u16 count;
    u8 id;

    count = stream_read_s16(arg0);
    while (count--) {
        id = stream_read_u8(arg0);
        gPaletteAnimState.f[id] = stream_read_u8(arg0);
        D_8005E90C[id].flags |= 0x800000;
    }
}
