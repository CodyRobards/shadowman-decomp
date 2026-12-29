/* PC port of the PI/DMA manager thread entry func_8010635C.
 * DMA calls are serviced synchronously by the runtime's func_80106240/62CC
 * replacement, so this thread only needs to own its queue and block. */
typedef unsigned int u32;
extern int osCreateMesgQueue(void *mq, void *buf, int count);
extern int func_80116D80(void *mq, void *msg, int flag);
extern int func_80116FE0(int event, void *mq, u32 msg);

void func_8010635C(void *arg) {
    static u32 q[4];
    static u32 buf[4];
    u32 msg;
    (void)arg;
    osCreateMesgQueue(q, buf, 1);
    func_80116FE0(8, q, 0xbeef);
    for (;;) {
        func_80116D80(q, &msg, 1);
    }
}
