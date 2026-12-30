s32 init_stream_reader(void *, s32);
void close_stream(s32);
void read_stream_bytes(void *, s32, s32, s32);
void sprintf(void *, void *, s32);
s32 resolve_name_id(void *, void *);
void load_sound_by_name(s32, void *, s32, s32);
void func_802D5F24(s32, s32);
extern u8 D_201450[];
extern u8 D_21B1A0[];
extern u8 gSoundArchive[];
extern s32 D_8007C8F4;
extern u32 D_8007C900[];
extern s32 D_8007DA60;

void load_wave_bank_by_name(s32 arg0)
{
    u8 sp10[0x40];
    u32 sp50;
    u32 sp54;
    s32 temp_s0;
    s32 temp_v0;
    u32 var_s0;

    sprintf(sp10, D_21B1A0, arg0);
    temp_s0 = resolve_name_id(sp10, D_201450) & 0xFFFF;
    if (temp_s0 != 0xFFFF) {
        load_sound_by_name(0, sp10, 1, 0x7F);
        temp_v0 = init_stream_reader(gSoundArchive, temp_s0);
        read_stream_bytes(&sp50, 4, 1, temp_v0);
        func_802D5F24(temp_v0, 0x45564157);
        func_802D5F24(temp_v0, 0x4D41524B);
        read_stream_bytes(&sp54, 4, 1, temp_v0);
        sp54 = sp54 >> 2;
        var_s0 = 0;
        while (var_s0 < sp54) {
            read_stream_bytes(&D_8007C900[var_s0], 4, 1, temp_v0);
            var_s0 += 1;
        }
        D_8007C900[var_s0] = -1;
        close_stream(temp_v0);
        D_8007C8F4 = 0;
        D_8007DA60 = 0;
    }
}

