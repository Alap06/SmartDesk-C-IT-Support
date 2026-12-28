#ifndef EQUIPMENT_H
#define EQUIPMENT_H

#include "utils.h"

// Create new equipment record
Equipment *equipment_create(int id, const char *name, EquipmentType type,
                           const char *brand, const char *serial_number,
                           int assigned_employee_id, time_t acquisition_date,
                           int status, const char *maintenance_history);

// Get equipment by ID
Equipment *equipment_get_by_id(Equipment *equip, int count, int id);

// Update equipment status
int equipment_update_status(Equipment *equip, int count, int eq_id, int new_status);

// Assign equipment to employee
int equipment_assign(Equipment *equip, int count, int eq_id, int employee_id);

// Unassign equipment from employee
int equipment_unassign(Equipment *equip, int count, int eq_id);

// Search equipment by type
int equipment_search_by_type(Equipment *equip, int count, EquipmentType type, Equipment **result);

// Search equipment by employee
int equipment_search_by_employee(Equipment *equip, int count, int employee_id, Equipment **result);

// Display equipment info
void equipment_print(const Equipment *e);

// Display all equipment
void equipment_print_all(Equipment *equip, int count);

// Increment incident count for equipment
void equipment_incident(Equipment *equip, int count, int eq_id);

// Export equipment data to CSV
int equipment_export(Equipment *equip, int count, const char *filename);

#endif // EQUIPMENT_H