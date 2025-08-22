/******************************** RC Controller ************************************************/
void RCin() {
  Ystick = pulseIn(3, HIGH, 25000);  // Y Stick
  Xstick = pulseIn(2, HIGH, 25000);  // X Stick
  //  SwitchA = pulseIn(4, HIGH, 25000);  // SwitchA

  if (Ystick == 0)
  {
    Ystick = 64;
  }
  else
  {
    Ystick = map(Ystick, 1000, 2000, 127, 0);
  }
  if (Xstick == 0)
  {
    Xstick = 64;
  }
  else
  {
    Xstick = map(Xstick, 1000, 2000, 127, 0);
  }

  roboclaw.ForwardBackwardMixed(address, Ystick);
  roboclaw.LeftRightMixed(address, Xstick);
}
