#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <Bluepad32.h>
#include "Robot.h"



void Startup();

void onConnectedController(ControllerPtr ctl);

void onDisconnectedController(ControllerPtr ctl);

void processControllers();






#endif