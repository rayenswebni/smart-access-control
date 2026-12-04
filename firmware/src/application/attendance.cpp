
#include "attendance.h"

AttendanceManager::AttendanceManager() {
}

AccessResult AttendanceManager::authorize(
  int employeeIndex,
  Direction direction
) {
  // Validate employee index
  if (
    employeeIndex < 0 ||
    employeeIndex >= employeeCount
  ) {
    return DENIED;
  }

  // ENTRY
  if (direction == ENTRY) {

    // Employee is already inside
    if (attendance[employeeIndex]) {
      return DENIED;
    }

    // Register employee entry
    attendance[employeeIndex] = true;

    return GRANTED;
  }

  // EXIT
  if (direction == EXIT) {

    // Employee is not inside
    if (!attendance[employeeIndex]) {
      return DENIED;
    }

    // Register employee exit
    attendance[employeeIndex] = false;

    return GRANTED;
  }

  return DENIED;
}

bool AttendanceManager::isInside(
  int employeeIndex
) const {
  if (
    employeeIndex < 0 ||
    employeeIndex >= employeeCount
  ) {
    return false;
  }

  return attendance[employeeIndex];
}
