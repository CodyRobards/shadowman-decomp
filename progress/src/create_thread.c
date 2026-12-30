extern char D_8004CA38[];
s32 memBlockAllocZeroed();
s32 init_thread_control_block();
s32 resume_thread();

s32 create_thread(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  s32 obj;
  s32 base;

  obj = memBlockAllocZeroed(0x230, 3, 0);
  if (arg3 == 0xA && arg2 == 0x7A) {
    base = (s32) D_8004CA38;
  } else {
    base = memBlockAllocZeroed(arg1 * 8, 3, 0);
  }
  init_thread_control_block(obj, arg3, arg0, 0, base + arg1 * 8, arg2);
  resume_thread(obj);
  return obj;
}
