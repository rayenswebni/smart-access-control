//Coordinates authorization and feedback
#pragma once

#include <Arduino.h>

#include "../models/employee.h"
#include "attendance.h"

#include "../hardware/display.h"
#include "../hardware/door.h"
#include "../hardware/indicators.h"

class AccessController {
public:
  AccessController(
    AttendanceManager& attendance,
    DisplayController& display,
    DoorController& door,
    IndicatorsController& indicators
  );

  void processCard(
    const String& uid,
    Direction direction
  );

private:
  AttendanceManager& attendance;
  DisplayController& display;
  DoorController& door;
  IndicatorsController& indicators;

  Employee* findEmployee(const String& uid);

  void grantAccess(
    Employee* employee,
    Direction direction
  );

  void denyAccess(const char* reason);
};
