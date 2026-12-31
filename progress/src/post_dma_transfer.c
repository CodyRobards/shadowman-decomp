typedef struct PostDmaMesg_s {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    void *unk_10;
} PostDmaMesg;

typedef struct PostDmaMesgQueue_s {
    void *mtqueue;
    void *fullqueue;
    s32 validCount;
    s32 first;
    s32 msgCount;
    void *msg;
} PostDmaMesgQueue;

s32 jam_message_to_queue(PostDmaMesgQueue *, void *, s32);
s32 send_message(PostDmaMesgQueue *, void *, s32);
extern PostDmaMesgQueue D_8004B278;

s32 post_dma_transfer(PostDmaMesg *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6)
{
    s32 result;

    arg0->unk_10 = arg6;
    arg0->unk_00 = arg2;
    arg0->unk_0C = arg3;
    arg0->unk_08 = arg4;
    arg0->unk_04 = arg5;
    if (D_8004B278.validCount >= D_8004B278.msgCount) {
        __builtin_mips_debug_break_1_2();
    }
    if (arg1 == 1) {
        result = jam_message_to_queue(&D_8004B278, arg0, 0);
    } else {
        result = send_message(&D_8004B278, arg0, 0);
    }
    if (result != 0) {
        __builtin_mips_debug_break_1_2();
    }
    return result != 0;
}
