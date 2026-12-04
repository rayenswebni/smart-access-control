
#include "access_controller.h"
#include "../../config.h"

AccessController::AccessController(
  AttendanceManager& attendance,
  DisplayController& display,
  DoorController& door,
  IndicatorsController& indicators
)
  : attendance(attendance),
    display(display),
    door(door),
    indicators(indicators) {
}

Employee* AccessController::findEmployee(
  const String& uid
) {
  for (int i = 0; i < employeeCount; i++) {
    if (uid.equalsIgnoreCase(employees[i].uid)) {
      return &employees[i];
    }
  }

  return nullptr;
}

void AccessController::grantAccess(
  Employee* employee,
  Direction direction
) {
  Serial.println("Access GRANTED");

  if (direction == ENTRY) {
    Serial.println("Attendance: ENTERED");

    display.showMessage(
      "WELCOME",
      employee->name,
      MESSAGE_HOLD_MS
    );
  } else {
    Serial.println("Attendance: EXITED");

    display.showMessage(
      "GOODBYE",
      employee->name,
      MESSAGE_HOLD_MS
    );
  }

  indicators.showGranted(GRANTED_LED_MS);

  door.unlock();
}

void AccessController::denyAccess(
  const char* reason
) {
  Serial.println("Access DENIED");

  Serial.print("Reason: ");
  Serial.println(reason);

  display.showMessage(
    "ACCESS DENIED",
    reason,
    MESSAGE_HOLD_MS
  );

  indicators.showDenied(DENIED_LED_MS);
}

void AccessController::processCard(
  const String& uid,
  Direction direction
) {
  Serial.println();
  Serial.println("==========================");

  Serial.print("UID: ");
  Serial.println(uid);

  Serial.print("Direction: ");
  Serial.println(
    direction == ENTRY ? "ENTRY" : "EXIT"
  );

  // Step 1: Identify employee
  Employee* employee = findEmployee(uid);

  if (employee == nullptr) {
    denyAccess("Unknown card");

    Serial.println("==========================");
    return;
  }

  Serial.print("Employee: ");
  Serial.println(employee->name);

  // Step 2: Get employee index
  int employeeIndex =
    static_cast<int>(employee - employees);

  // Step 3: Validate attendance
  AccessResult result = attendance.authorize(
    employeeIndex,
    direction
  );

  // Step 4: Execute result
  if (result == GRANTED) {
    grantAccess(employee, direction);
  } else {
    denyAccess(
      direction == ENTRY
        ? "Already inside"
        : "Not inside"
    );
  }

  Serial.println("==========================");
}
