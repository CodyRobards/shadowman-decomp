s32 copy_cstring();
s32 bounded_str_copy();
void load_wave_bank_by_name();
extern char gWaveBankNamePrefix[];
extern char gWaveBankNameSeparator[];
extern char gWaveBankNameMiddle[];
extern char gWaveBankNameSuffix[];

/**
 * Build the WAVE/KRAM sound-bank name for a text entry and load the bank.
 * The entry's name string (at textEntry+1) is woven into a fixed template:
 * prefix + first two chars + separator + middle + next two chars +
 * separator + whole name + suffix, then load_wave_bank_by_name() opens it.
 * The first argument is unused (the caller passes D_80045B60).
 */
void load_wave_bank_for_text_entry(s32 arg0, s32 textEntry)
{
  char bankName[0x28];
  u8 pad[0x18];
  s32 nameLen;
  struct S6 { char x[6]; };
  struct S2 { char x[2]; };
  struct S5 { char x[5]; };
  if (0) { pad[0] = 0; }
  *((struct S6 *) bankName) = *((struct S6 *) gWaveBankNamePrefix);
  nameLen = str_len(bankName);
  bounded_str_copy(&bankName[nameLen], textEntry + 1, 2);
  bankName[nameLen + 2] = 0;
  nameLen = str_len(bankName);
  *((struct S2 *) (&bankName[nameLen])) = *((struct S2 *) gWaveBankNameSeparator);
  nameLen = str_len(bankName);
  *((struct S6 *) (&bankName[nameLen])) = *((struct S6 *) gWaveBankNameMiddle);
  nameLen = str_len(bankName);
  bounded_str_copy(&bankName[nameLen], textEntry + 3, 2);
  bankName[nameLen + 2] = 0;
  nameLen = str_len(bankName);
  *((struct S2 *) (&bankName[nameLen])) = *((struct S2 *) gWaveBankNameSeparator);
  copy_cstring(&bankName[str_len(bankName)], textEntry + 1);
  {
    char *nameCursor = bankName;
    nameLen = str_len(nameCursor);
    *((struct S5 *) (nameCursor + nameLen)) = *((struct S5 *) gWaveBankNameSuffix);
  }
  load_wave_bank_by_name(bankName);
}
