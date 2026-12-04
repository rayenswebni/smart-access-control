//Employee data structure

#pragma once

struct Employee {
  const char* uid;
  const char* name;
  const char* employeeCode;
};

// Temporary employee registry for simulation
inline Employee employees[] = {
  {"01:02:03:04", "Alex Morgan", "EMP001"},
  {"11:22:33:44", "Sarah Johnson", "EMP002"},
  {"55:66:77:88", "David Smith", "EMP003"}
};

constexpr int employeeCount =
  sizeof(employees) / sizeof(employees[0]);
