void osCreateMesgQueue(void *, void *, s32);
void set_os_event_message(s32, void *, s32);
s32 receive_message(void *, void *, s32);
s32 send_message(void *, void *, s32);
void invalidate_cache_range(s32, s32);
void invalidate_dcache(s32, s32);
s32 start_pi_dma(s32, s32, s32, s32);
extern s32 D_8004B3FC[];

void pi_dma_thread_entry(void)
{
    s32 *msg;

    osCreateMesgQueue(D_8004B3FC, D_8004B3FC + 6, 1);
    set_os_event_message(8, D_8004B3FC, 0xBEEF);
    while (1) {
        s32 *m;
        s32 *m1;

        receive_message(D_8004B3FC - 0x61, &msg, 1);
        m = msg;
        if ((u32)m[0] >= 2) __builtin_mips_debug_break_1_2();
        if (D_8004B3FC[2] != 0) __builtin_mips_debug_break_1_2();
        if (m[3] & 1) __builtin_mips_debug_break_1_2();
        if (m[2] & 7) __builtin_mips_debug_break_1_2();
        if (m[1] == 0 || (m[1] & 1)) __builtin_mips_debug_break_1_2();
        m1 = msg;
        { s32 dram = m1[2];
        if (dram >= 0) __builtin_mips_debug_break_1_2();
        invalidate_cache_range(dram, m1[1]); }
        start_pi_dma(msg[0], msg[3], msg[2], msg[1]);
        receive_message(D_8004B3FC, 0, 1);
        invalidate_dcache(msg[2], msg[1]);
        send_message((void *)msg[4], msg, 1);
    }
}
