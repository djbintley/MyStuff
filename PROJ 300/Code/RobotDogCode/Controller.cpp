#include "Controller.h"

Robot robot;
bool StartStopFlag;
ControllerPtr myControllers[BP32_MAX_GAMEPADS];

int State = 0;
int Colour = 0;

int r = 0;
int g = 0;
int b = 255;

int bodyx = 0;
int bodyy = -170;

void Startup(){
  robot.begin();
  delay(500);
  robot.stand();
  robot.drive(0,0);
}

// This callback gets called any time a new gamepad is connected.
// Up to 4 gamepads can be connected at the same time.
void onConnectedController(ControllerPtr ctl) {
  bool foundEmptySlot = false;
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == nullptr) {
      Serial.printf("CALLBACK: Controller is connected, index=%d\n", i);
      // Additionally, you can get certain gamepad properties like:
      // Model, VID, PID, BTAddr, flags, etc.
      State = 0;
      StartStopFlag = true;
      ControllerProperties properties = ctl->getProperties();
      myControllers[i] = ctl;
      foundEmptySlot = true;
      break;
      }
    }

    if (!foundEmptySlot) {
      Serial.println("CALLBACK: Controller connected, but could not found empty slot");
    }
}

void onDisconnectedController(ControllerPtr ctl) {
  bool foundController = false;

  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myControllers[i] == ctl) {
      Serial.printf("CALLBACK: Controller disconnected from index=%d\n", i);
      //robot.drive(0,0);
      //robot.stand();
      StartStopFlag = true;
      myControllers[i] = nullptr;
      foundController = true;
      break;
    }
  }

    if (!foundController) {
      Serial.println("CALLBACK: Controller disconnected, but not found in myControllers");
    }
}

// ========= SEE CONTROLLER VALUES IN SERIAL MONITOR ========= //

void dumpGamepad(ControllerPtr ctl) {
  Serial.printf(
  "idx=%d, dpad: 0x%02x, buttons: 0x%04x, axis L: %4d, %4d, axis R: %4d, %4d, brake: %4d, throttle: %4d, "
  "misc: 0x%02x, gyro x:%6d y:%6d z:%6d, accel x:%6d y:%6d z:%6d\n",
  ctl->index(),        // Controller Index
  ctl->dpad(),         // D-pad
  ctl->buttons(),      // bitmask of pressed buttons
  ctl->axisX(),        // (-511 - 512) left X Axis
  ctl->axisY(),        // (-511 - 512) left Y axis
  ctl->axisRX(),       // (-511 - 512) right X axis
  ctl->axisRY(),       // (-511 - 512) right Y axis
  ctl->brake(),        // (0 - 1023): brake button
  ctl->throttle(),     // (0 - 1023): throttle (AKA gas) button
  ctl->miscButtons(),  // bitmask of pressed "misc" buttons
  ctl->gyroX(),        // Gyro X
  ctl->gyroY(),        // Gyro Y
  ctl->gyroZ(),        // Gyro Z
  ctl->accelX(),       // Accelerometer X
  ctl->accelY(),       // Accelerometer Y
  ctl->accelZ()        // Accelerometer Z
  );
}

// ========= GAME CONTROLLER ACTIONS SECTION ========= //

void processGamepad(ControllerPtr ctl) {

  //DPAD UP
  if (ctl->dpad() & 0x01) {
    for(int i = 0; i <5; i++){
      bodyy+=1;
      robot.SetPos(bodyx, bodyy);
      delay(10);
    }
  }

  //DPAD DOWN
  if (ctl->dpad() & 0x02) {
    for(int i = 0; i <5; i++){
      bodyy-=1;
      robot.SetPos(bodyx, bodyy);
      delay(10);
    }
  }

  //DPAD RIGHT
  if (ctl->dpad() & 0x04) {
    for(int i = 0; i <5; i++){
      bodyx-=1;
      robot.SetPos(bodyx, bodyy);
      delay(10);
    }
  }

  //DPAD LEFT
  if (ctl->dpad() & 0x08) {
    for(int i = 0; i <5; i++){
      bodyx+=1;
      robot.SetPos(bodyx, bodyy);
      delay(10);
    }
  }

  //RIGHT BUMPER - STAND
  if (ctl->buttons() & 0x0020) {
    ctl->playDualRumble(0, 50, 0x80, 0x40);
    robot.stand();
  }

  //RIGHT JOYSTICK - WALKING
  if((ctl->axisRY()) < -150){
    robot.walk();
  }

  //LEFT JOYSTICK - DRIVING
  int x = ctl->axisX();
  int y = ctl->axisY();

  int deadzone = 50;

  if (abs(x) < deadzone) x = 0;
  if (abs(y) < deadzone) y = 0;

  int forward = -y;
  int turn = x;

  turn    = turn * 0.5;
  // scale to -255 to 255
  forward = map(forward, -512, 512, -255, 255);
  turn    = map(turn, -512, 512, -255, 255);

  // differential drive
  int left  = forward + turn;
  int right = forward - turn;

  // constrain
  left  = constrain(left, -255, 255);
  right = constrain(right, -255, 255);

  robot.drive(left, right);

  
  //Print Values
  static unsigned long lastPrint = 0;

  if (millis() - lastPrint > 100){
      dumpGamepad(ctl);
      lastPrint = millis();
  }


  //RAINBOW!!
  if(Colour == 0){
      r+=3;
      if(r > 252)
          Colour = 1;
  }
  if(Colour == 1){
      b-=3;
      if(b < 3)
          Colour = 2;
  }
  if(Colour == 2){
      g+=3;
      if(g > 252)
          Colour = 3;
  }
  if(Colour == 3){
      r-=3;
      if(r < 3)
          Colour = 4;
  }
  if(Colour == 4){
      b+=3;
      if(b > 252)
          Colour = 5;
  }
  if(Colour == 5){
      g-=3;
      if(g < 3)
          Colour = 0;
  }
  ctl->setColorLED(r, g, b);
  


}



void processControllers() {
  for (auto myController : myControllers) {
    if (myController && myController->isConnected() && myController->hasData()) {
      if (myController->isGamepad()) {
         processGamepad(myController);
      }
      else {
        Serial.println("Unsupported controller");
      }
    }
  }
}










