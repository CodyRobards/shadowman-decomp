extern s32 D_80061A20; extern u32 D_80069720;
typedef struct { unsigned char pad[4]; int value; } R;
void func_80237708(void) {
  s32 *list; u32 n;
  list = &D_80061A20;
  n = 0;
  if (D_80069720) {
    do {
      n++;
      *((s8 *)(*(char **)list + 3)) = 0;
      ((R *)*(void **)list)->value = ((R *)list)->value;
      list += 2;
    } while (n < D_80069720);
  }
}
