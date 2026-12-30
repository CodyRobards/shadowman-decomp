s32 __osDisableInt(void); void __osRestoreInt(s32); u32 osGetCount(void);
extern u32 gOsTimerLastCount; extern u64 gOsTimerBaseTime;
u64 osGetTime(void) {
 s32 mask;
 u32 elapsed;
 u64 base;
 mask=__osDisableInt();
 elapsed=osGetCount()-gOsTimerLastCount;
 base=gOsTimerBaseTime;
 __osRestoreInt(mask);
 return base+elapsed;
}
