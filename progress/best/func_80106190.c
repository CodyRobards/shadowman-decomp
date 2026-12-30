extern s32 start_next_sp_task(void);
extern void func_801060FC(s32) __attribute__((noreturn));
void func_80106190(void) {
    s32 x = start_next_sp_task();
    func_801060FC(x - 0x5134);
}
