#define CF(addr) (*(f32 *)(addr))
typedef struct
{
  s8 x;
  s8 y;
  u8 pad2[4];
} InputAxes;
typedef struct
{
  u8 pad0[0x190];
  InputAxes axes[4];
  volatile u32 buttons[4];
} InputState;
extern InputState gPadState;
extern u8 D_25D6EC[];
extern u8 *gCurrentView[];
extern s32 gCameraModeIndex[];
extern u16 gActionButtonMap[];
extern volatile f32 gStickXNeg;
extern volatile f32 gStickXPos;
extern volatile f32 gStickYPos;
extern volatile f32 gStickYNeg;
extern u32 gInputHeld;
extern u32 gInputPressed;
/**
 * Polls the selected controller for the frame: stick deflection past a deadzone is converted into the
 * four axis floats gStickXNeg/gStickXPos/gStickYPos/gStickYNeg, and the stick directions plus the
 * buttons bound in gActionButtonMap are ORed into gInputHeld, with the bits newly pressed this frame
 * published in gInputPressed. The four axis floats are cleared unless the game is in the state marked
 * by D_25D6EC. Runs at the start of both menu and gameplay frame updates: menus drive selection from
 * gInputPressed while gameplay reads gInputHeld.
 */
void update_input_state(void)
{
  short index = 0;
  u32 flags = 0;
  s8 value;
  f32 zero;
  u32 previous;
  if (gCameraModeIndex[0] == 2)
  {
    index = gCurrentView[0] == D_25D6EC;
  }
  value = gPadState.axes[(u8) index].y;
  if (value >= 31)
  {
    volatile f32 *axis = &gStickYPos;
    flags = 1;
    *axis = (value < 75) ? (((f32) value) - CF(0x2025bc)) : (CF(0x2025c0));
    gStickYPos *= CF(0x2025c4);
  }
  value = gPadState.axes[(u8) index].y;
  if (value < (-30))
  {
    volatile f32 *axis = &gStickYNeg;
    flags |= 2;
    *axis = (value >= (-74)) ? (((f32) value) + CF(0x2025c8)) : (CF(0x2025cc));
    gStickYNeg *= CF(0x2025d0);
  }
  value = gPadState.axes[(u8) index].x;
  if (value < (-30))
  {
    volatile f32 *axis = &gStickXNeg;
    flags |= 4;
    *axis = (value >= (-74)) ? (((f32) value) + CF(0x2025d4)) : (CF(0x2025d8));
    gStickXNeg *= CF(0x2025dc);
  }
  value = gPadState.axes[(u8) index].x;
  if (value >= 31)
  {
    volatile f32 *axis = &gStickXPos;
    flags |= 8;
    *axis = (value < 75) ? (((f32) value) - CF(0x2025e0)) : (CF(0x2025e4));
    gStickXPos *= CF(0x2025e8);
  }
  if ((gActionButtonMap[5] != 0) && (gPadState.buttons[index] & gActionButtonMap[5]))
  {
    flags |= 0x8000;
  }
  if ((gActionButtonMap[4] != 0) && (gPadState.buttons[index] & gActionButtonMap[4]))
  {
    flags |= 0x40;
  }
  if ((gActionButtonMap[6] != 0) && (gPadState.buttons[index] & gActionButtonMap[6]))
  {
    flags |= 0x400;
  }
  if ((gActionButtonMap[7] != 0) && (gPadState.buttons[index] & gActionButtonMap[7]))
  {
    flags |= 0x2000;
  }
  if ((gActionButtonMap[1] != 0) && (gPadState.buttons[index] & gActionButtonMap[1]))
  {
    flags |= 0x20;
  }
  if ((gActionButtonMap[2] != 0) && (gPadState.buttons[index] & gActionButtonMap[2]))
  {
    flags |= 0x800000;
  }
  if ((gActionButtonMap[3] != 0) && (gPadState.buttons[index] & gActionButtonMap[3]))
  {
    flags |= 0x1000000;
  }
  if ((gActionButtonMap[8] != 0) && (gPadState.buttons[index] & gActionButtonMap[8]))
  {
    flags |= 0x100;
  }
  if ((gActionButtonMap[9] != 0) && (gPadState.buttons[index] & gActionButtonMap[9]))
  {
    flags |= 0x200;
  }
  if ((gActionButtonMap[0] != 0) && (gPadState.buttons[index] & gActionButtonMap[0]))
  {
    flags |= 0x80;
  }
  if ((gActionButtonMap[12] != 0) && (gPadState.buttons[index] & gActionButtonMap[12]))
  {
    flags |= 0x40000;
  }
  if ((gActionButtonMap[13] != 0) && (gPadState.buttons[index] & gActionButtonMap[13]))
  {
    flags |= 0x80000;
  }
  if ((gActionButtonMap[10] != 0) && (gPadState.buttons[index] & gActionButtonMap[10]))
  {
    flags |= 0x10000;
  }
  if ((gActionButtonMap[11] != 0) && (gPadState.buttons[index] & gActionButtonMap[11]))
  {
    flags |= 0x20000;
  }
  if ((gActionButtonMap[14] != 0) && (gPadState.buttons[index] & gActionButtonMap[14]))
  {
    flags |= 0x100000;
  }
  if (gPadState.buttons[index] & 0x1000)
  {
    flags |= 0x4000;
  }
  if (gCurrentView[0] != D_25D6EC)
  {
    zero = CF(0x2025EC);
    gStickYNeg = zero;
    gStickYPos = zero;
    gStickXPos = zero;
    gStickXNeg = zero;
  }
  previous = gInputHeld;
  gInputHeld = flags;
  gInputPressed = flags ^ (previous & flags);
}
