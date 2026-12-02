int func_801128D4(int *a0, int a1, int a2, volatile int a3)
{
  {
    long long phantom_wide = a1;
  }
  switch (a3)
  {
    case 0:
 do { *((unsigned *) (a0[8] + ((a1 * 3) * 8))) = a2 & (~7); break; } while (0);
      do
    {
      case 1:
        *((unsigned *) ((a0[8] + ((a1 * 3) * 8)) + 4)) = a2 & (~7);

      break;
    }
    while (0);

    case 2:
      *((unsigned short *) ((a0[8] + ((a1 * 3) * 8)) + 8)) = a2;
      break;

    case 3:

    case 4:

    case 5:

    case 6:

    case 7:

    default:
      break;

  }

}
