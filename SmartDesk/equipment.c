#include "equipment.h"
#include "validation.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Create new equipment record
Equipment *equipment_create(int id, const char *name, EquipmentType type,
                           const char *brand, const char *serial_number,
                           int assigned_employee_id, time_t acquisition_date,
                           int status, const char *maintenance_history) {
    Equipment *e = (Equipment *)malloc(sizeof(Equipment));
    if (!e) {
        fprintf(stderr, "Memory allocation failed for equipment\n");
        exit(EXIT_FAILURE);
    }
    e->id = id;
    safe_strcpy(e->name, name, MAX_EQUIP_NAME);
    e->type = type;
    safe_strcpy(e->brand, brand, MAX_EQUIP_NAME);
    safe_strcpy(e->serial_number, serial_number, MAX_EQUIP_NAME);
    e->assigned_employee_id = assigned_employee_id;
    e->acquisition_date = acquisition_date;
    e->status = status;
    safe_strcpy(e->maintenance_history, maintenance_history ? maintenance_history : "", MAX_DESC);
    e->incidents = 0; // Initialize incident counter
    return e;
}

// Get equipment by ID
Equipment *equipment_get_by_id(Equipment *equip, int count, int id) {
    int i;
    for (i = 0; i < count; i++) {
        if (equip[i].id == id) {
            return &equip[i];
        }
    }
    return NULL;
}

// Update equipment status
int equipment_update_status(Equipment *equip, int count, int eq_id, int new_status) {
    Equipment *e = equipment_get_by_id(equip, count, eq_id);
    if (!e) return 0;
    
    e->status = new_status;
    return 1;
}

// Assign equipment to employee
int equipment_assign(Equipment *equip, int count, int eq_id, int employee_id) {
    Equipment *e = equipment_get_by_id(equip, count, eq_id);
    if (!e) return 0;
    
    e->assigned_employee_id = employee_id;
    return 1;
}

// Unassign equipment from employee (set to 0)
int equipment_unassign(Equipment *equip, int count, int eq_id) {
    Equipment *e = equipment_get_by_id(equip, count, eq_id);
    if (!e) return 0;
    
    e->assigned_employee_id = 0;
    return 1;
}

// Search equipment by type
int equipment_search_by_type(Equipment *equip, int count, EquipmentType type, Equipment **result) {
    int i, j = 0;
    *result = (Equipment *)malloc(count * sizeof(Equipment));
    if (!*result) return 0;
    
    for (i = 0; i < count; i++) {
        if (equip[i].type == type) {
            (*result)[j++] = equip[i];
        }
    }
    
    return j; // Number found
}

// Search equipment by employee
int equipment_search_by_employee(Equipment *equip, int count, int employee_id, Equipment **result) {
    int i, j = 0;
    *result = (Equipment *)malloc(count * sizeof(Equipment));
    if (!*result) return 0;
    
    for (i = 0; i < count; i++) {
        if (equip[i].assigned_employee_id == employee_id) {
            (*result)[j++] = equip[i];
        }
    }
    
    return j;
}

// Display equipment info
void equipment_print(const Equipment *e) {
    printf("  Equipment %d: %s\n"
           "    Type: %s\n"
           "    Brand: %s\n"
           "    Serial: %s\n"
           "    Assigned to Employee: %d\n"
           "    Status: %s\n"
           "    Acquired: %s"
           "    Incidents: %d\n"
           "    Maintenance: %s\n",
           e->id, e->name, equipment_type_to_string(e->type),
           e->brand, e->serial_number,
           e->assigned_employee_id,
           e->status == 1 ? "Active" : (e->status == 0 ? "Maintenance" : "Retired"),
           ctime(&e->acquisition_date),
           e->incidents,
           e->maintenance_history);
}

// Display all equipment
void equipment_print_all(Equipment *equip, int count) {
    int i;
    printf("\n--- Equipment Inventory (%d items) ---\n", count);
    for (i = 0; i < count; i++) {
        equipment_print(&equip[i]);
    }
}

// Increment incident count for equipment
void equipment_incident(Equipment *equip, int count, int eq_id) {
    Equipment *e = equipment_get_by_id(equip, count, eq_id);
    if (e) {
        e->incidents++;
    }
}

// Export equipment data to CSV file
int equipment_export(Equipment *equip, int count, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        fprintf(stderr, "Cannot open file for export: %s\n", filename);
        return -1;
    }
    
    fprintf(f, "Equipment ID,Name,Type,Brand,Serial Number,Assigned Employee,Status,Acquisition Date,Incidents,Maintenance History\n");
    
    int i;
    for (i = 0; i < count; i++) {
        char status_str[20];
        switch (equip[i].status) {
            case 1: strcpy(status_str, "Active"); break;
            case 0: strcpy(status_str, "Maintenance"); break;
            default: strcpy(status_str, "Retired"); break;
        }
        
        fprintf(f, "%d,%s,%s,%s,%s,%d,%s,",
                equip[i].id, equip[i].name,
                equipment_type_to_string(equip[i].type),
                equip[i].brand,
                equip[i].serial_number,
                equip[i].assigned_employee_id,
                status_str);
        
        // Format date
        char date_buf[32];
        strftime(date_buf, sizeof(date_buf), "%Y-%m-%d", localtime(&equip[i].acquisition_date));
        fprintf(f, "%s,", date_buf);
        
        fprintf(f, "%d,", equip[i].incidents);
        
        // Escape commas in maintenance history if needed
        // Simplified: just write as-is
        fprintf(f, "%s\n", equip[i].maintenance_history);
    }
    
    fclose(f);
    return count;
}