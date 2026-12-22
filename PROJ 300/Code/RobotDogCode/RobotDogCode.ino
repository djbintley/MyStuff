#include "Robot.h"
#include "Controller.h"
/*
PWM Breakout Channels

0  - Front Left Wheel -
1  - Front Left Wheel +

2  - Front Right Wheel +
3  - Front Right Wheel -

4  - Rear Left Wheel -
5  - Rear Left Wheel +

6  - Rear Right Wheel +
7  - Rear Right Wheel -

8  - Front Left Shoulder - Second from bottom left - invert + 10 degrees
9  - Front Left Knee - Third from bottom right +3

10 - Front Right Shoulder - Second from bottom right    
11 - Front Right Knee   - Bottom right - invert (5)

12 - Rear Left Shoulder    -  (+5)
13 - Rear Left Knee

14 - Rear Right Shoulder - Invert (-5)
15 - Rear Right Knee - Invert 
*/


// TODO:
//Webcam?
//Callibrate angletoPWM()


//Robot robot;

void setup(){
    // initialize digital pin LED_BUILTIN as an output.
    pinMode(LED_BUILTIN, OUTPUT);
    digitalWrite(LED_BUILTIN, HIGH);  
    Serial.begin(115200);
    Startup();
    delay(500);
    Serial.print("Reset reason: ");
    Serial.println(esp_reset_reason());
    Wire.begin(21, 22);
    Wire.setClock(100000); // 100kHz 
    Wire.setTimeOut(10);
    // Setup the Bluepad32 callbacks
    BP32.setup(&onConnectedController, &onDisconnectedController);
    BP32.enableVirtualDevice(false);
    BP32.forgetBluetoothKeys();
}

void loop(){
    // This call fetches all the controllers' data.
    bool dataUpdated = BP32.update();
    if (dataUpdated) processControllers();
    vTaskDelay(1);
    delay(20);
    //calibrationMode();
    //PositionMode();
}

/*
int x = 30;
int y = -200;

void PositionMode(){
    if(Serial.available()){
        char c = Serial.read();
        
        if(c == 'w') {
            for(int i = 0; i <5; i++){
            y+=1;
            robot.SetPos(x, y);
            delay(50);
            }
        }

        if(c == 's') {
            for(int i = 0; i <5; i++){
            y-=1;
            robot.SetPos(x, y);
            delay(50);
            }
        }

        if(c == 'd') {
            for(int i = 0; i <5; i++){
            x-=1;
            robot.SetPos(x, y);
            delay(50);
            }
        }
        if(c == 'a') {
            for(int i = 0; i <5; i++){
            x+=1;
            robot.SetPos(x, y);
            delay(50);
            }
        }

        Serial.print("X: ");
        Serial.print(x);
        Serial.print(", Y: ");
        Serial.println(y);
    }
}

int currentServo = 8;  //Start at first servo
int angle = 90;

void calibrationMode(){
    if(Serial.available()){
            char c = Serial.read();
            if (c == ' '){
            }else{
            if(c == 'n') currentServo++;
            if(c == 'p') currentServo--;

            if(c == 'u') angle += 5;
            if(c == 'd') angle -= 5;

            angle = constrain(angle,0,180);
            currentServo = constrain(currentServo,8,15);

            Serial.print("Servo: ");
            Serial.print(currentServo);
            Serial.print(" Angle: ");
            Serial.println(angle);

            robot.debugSetServo(currentServo, angle);
        }
    }
}
*/