#ifndef VALIDATION_H
#define VALIDATION_H

#include "utils.h"

// Validate username (alphanumeric, 3-20 chars)
int validate_username(const char *username);

// Validate password (3-30 chars, at least one letter and one number)
int validate_password(const char *password);

// Validate ticket title (not empty, under max length)
int validate_title(const char *title);

// Validate description (not completely empty)
int validate_description(const char *desc);

// Validate category string
int validate_category(const char *category, TicketCategory *out_category);

// Validate priority string
int validate_priority(const char *priority, TicketPriority *out_priority);

// Validate status string
int validate_status(const char *status, TicketStatus *out_status);

// Validate equipment type
int validate_equipment_type(const char *type, EquipmentType *out_type);

// Validate integer within range
int validate_integer_range(int value, int min, int max, const char *label);

// Validate equipment name not empty
int validate_equip_name(const char *name);

// Validate serial number format (alphanumeric, 5-30 chars)
int validate_serial_number(const char *serial);

// Get category from string (with error handling)
const char *category_to_string(TicketCategory category);

// Get priority from string (with error handling)
const char *priority_to_string(TicketPriority priority);

// Get status from string (with error handling)
const char *status_to_string(TicketStatus status);

// Get equipment type from string (with error handling)
const char *equipment_type_to_string(EquipmentType type);

// Safe read of integer input
int safe_read_int(void);

// Safe read of string input with length limit
void safe_read_string(char *buf, int buf_size, const char *prompt);

#endif // VALIDATION_H