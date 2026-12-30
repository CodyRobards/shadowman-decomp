extern s32 gRspTaskQueue;
void func_80105CAC(void);
void func_80105D30(void);
void func_80105E18(void);
void func_80105EB0(void);
void func_80105EE8(void *);
void func_80106010(void);
s32 receiveMessage(void *, void **, s32);

void rsp_task_dispatch_loop(void) {
    void *sp10;

    for (;;) {
        receiveMessage(&gRspTaskQueue, &sp10, 1);
        switch ((s32)sp10) {
        case 1: func_80105E18(); break;
        case 0: func_80105EB0(); break;
        case 2: func_80105CAC(); break;
        case 3: func_80105D30(); break;
        default: func_80105EE8(sp10); break;
        }
        func_80106010();
    }
}
