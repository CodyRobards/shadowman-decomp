extern u8 gEntryTotals[2];
extern char D_21A15C[];
void set_entry_totals_from_table_entry(s32 arg0)
{
  char *base = D_21A15C;
  char *p = base + (arg0 * 0x14);
  u8 a = p[3];
  p = (char *)(u32)p[7];
  gEntryTotals[0] = a;
 do { gEntryTotals[1] = (u8)(u32)p; } while (0);
}
