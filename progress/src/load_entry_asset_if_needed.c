s32 load_asset_if_needed(s16, void *);
extern char D_8002C2A0[];
void load_entry_asset_if_needed(s32 arg0)
{
  char *base = D_8002C2A0;
  s32 *p = (s32 *) (base + (arg0 * 12));
  s16 id = *((s16 *) (((char *) p) + 10));
  if (id != (-1))
  {
 do { p[1] = load_asset_if_needed(id, p); *((u8 *) (((char *) p) + 8)) = 1; return; } while (0);
  }
  if ((*p) == 0)
  {
    p[1] = load_asset_if_needed(id, p);
    *((u8 *) (((char *) p) + 8)) = 1;
  }
  else
  {
    *p = 0;
    p[1] = 0;
  }
}

