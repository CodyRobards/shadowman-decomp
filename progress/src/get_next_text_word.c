s32 text_delimiter_code(s32);

/**
 * Copies the next word from a text string into wordOut (NUL-terminated),
 * stopping at a delimiter (see text_delimiter_code) or the string end.
 * Stores the word length in *wordLengthOut and returns the word's width
 * in pixels: for each copied character it adds the character's advance
 * from the width table (byte for char code - 0x1F, plus 1). The
 * do-while(0) wrappers are kept as in the matching source.
 * charWidthTable stays s32: retyping it to u8* flips an addu operand
 * order and scores 5 instead of matching.
 */
s16 get_next_text_word(s32 charWidthTable, u8 *srcText, u8 *wordOut, s16 *wordLengthOut)
{
  s16 totalWidth;
  s16 wordLength;
  s32 currentChar;
  u8 nextChar;
  totalWidth = 0;
  wordLength = 0;
  nextChar = *srcText;
  srcText += 1;
  if (nextChar != 0)
  {
    for (;;)
    {
      currentChar = ((long) nextChar) & 0xFF;
      if (text_delimiter_code(currentChar) == 0)
      {
        *wordOut = nextChar;
        do { wordOut += 1; } while (0);
        wordLength += 1;
        do
        {
          nextChar = *srcText;
          srcText += 1; totalWidth += (*((u8 *) ((currentChar + charWidthTable) - 0x1F))) + 1;
        }
        while (0);
        if (nextChar != 0)
        {
          continue;
        }
      }
      break;
    }
  }
  *wordOut = 0;
  *wordLengthOut = wordLength;
  return totalWidth;
}
