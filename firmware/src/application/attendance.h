//Employee entry/exit state

#pragma once

#include <Arduino.h>
#include "../models/employee.h"

enum Direction {
  ENTRY,
  EXIT
};

enum AccessResult {
  GRANTED,
  DENIED
};

class AttendanceManager {
public:
  AttendanceManager();

  AccessResult authorize(
    int employeeIndex,
    Direction direction
  );

  bool isInside(int employeeIndex) const;

private:
  bool attendance[employeeCount] = {};
};
