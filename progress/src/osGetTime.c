s32 __osDisableInt(void); void __osRestoreInt(s32); u32 osGetCount(void);
extern u32 gOsTimerLastCount; extern u64 gOsTimerBaseTime;
/**
 * Libultra timer read: returns the 64-bit OS tick time as gOsTimerBaseTime plus the hardware count
 * ticks elapsed since gOsTimerLastCount was snapshotted. Interrupts are disabled while the count and
 * base are sampled so the pair stays consistent, then restored.
 */
u64 osGetTime(void) {
 s32 savedInterruptState;
 u32 ticksElapsed;
 u64 baseTime;
 savedInterruptState=__osDisableInt();
 ticksElapsed=osGetCount()-gOsTimerLastCount;
 baseTime=gOsTimerBaseTime;
 __osRestoreInt(savedInterruptState);
 return baseTime+ticksElapsed;
}
