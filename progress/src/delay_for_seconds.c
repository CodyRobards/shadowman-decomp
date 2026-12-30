typedef struct {
    void *next, *prev;
    u64 interval, value;
    void *queue, *message;
} Timer227;
extern u64 convert_f32_to_u64(f32);
extern s32 osSetTimer(Timer227 *, u64, u64, void *, void *);
extern s32 receiveMessage(void *, void *, s32);
extern s32 D_80059100;

void delay_for_seconds(f32 seconds)
{
    Timer227 timer;
    u64 ticks = convert_f32_to_u64(seconds * *(f32 *)0x20017C);
    osSetTimer(&timer, ticks, 0, &D_80059100, 0);
    receiveMessage(&D_80059100, 0, 1);
}
