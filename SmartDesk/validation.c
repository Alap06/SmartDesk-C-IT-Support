#include "validation.h"
#include <ctype.h>
#include <string.h>

// Validate username (alphanumeric, 3-20 chars)
int validate_username(const char *username) {
    if (!username || strlen(username) < 3 || strlen(username) > 20) {
        return 0;
    }
    int i;
    for (i = 0; username[i]; i++) {
        if (!isalnum((unsigned char)username[i])) {
            return 0;
        }
    }
    return 1;
}

// Validate password (3-30 chars, at least one letter and one number)
int validate_password(const char *password) {
    if (!password || strlen(password) < 3 || strlen(password) > 30) {
        return 0;
    }
    int has_letter = 0, has_digit = 0;
    int i;
    for (i = 0; password[i]; i++) {
        if (isalpha((unsigned char)password[i])) has_letter = 1;
        if (isdigit((unsigned char)password[i])) has_digit = 1;
    }
    return (has_letter && has_digit);
}

// Validate ticket title (not empty, under max length)
int validate_title(const char *title) {
    if (!title || strlen(title) == 0) {
        return 0;
    }
    if (strlen(title) > MAX_TITLE) {
        return 0;
    }
    return 1;
}

// Validate description (not completely empty, just whitespace check)
int validate_description(const char *desc) {
    if (!desc) return 0;
    if (strlen(desc) == 0) return 0;
    // Check if it's just whitespace
    int i;
    for (i = 0; desc[i]; i++) {
        if (!isspace((unsigned char)desc[i])) {
            return 1; // Has non-whitespace content
        }
    }
    return 0; // Only whitespace
}

// Validate category string -> enum
int validate_category(const char *category, TicketCategory *out_category) {
    if (!category) return 0;
    
    if (strcmp(category, "Hardware") == 0 || strcmp(category, "hardware") == 0) {
        *out_category = CATEGORY_HARDWARE;
        return 1;
    } else if (strcmp(category, "Software") == 0 || strcmp(category, "software") == 0) {
        *out_category = CATEGORY_SOFTWARE;
        return 1;
    } else if (strcmp(category, "Network") == 0 || strcmp(category, "network") == 0) {
        *out_category = CATEGORY_NETWORK;
        return 1;
    } else if (strcmp(category, "Security") == 0 || strcmp(category, "security") == 0) {
        *out_category = CATEGORY_SECURITY;
        return 1;
    } else if (strcmp(category, "Other") == 0 || strcmp(category, "other") == 0) {
        *out_category = CATEGORY_OTHER;
        return 1;
    }
    return 0;
}

// Validate priority string -> enum
int validate_priority(const char *priority, TicketPriority *out_priority) {
    if (!priority) return 0;
    
    if (strcmp(priority, "Low") == 0 || strcmp(priority, "low") == 0) {
        *out_priority = PRIORITY_LOW;
        return 1;
    } else if (strcmp(priority, "Medium") == 0 || strcmp(priority, "medium") == 0) {
        *out_priority = PRIORITY_MEDIUM;
        return 1;
    } else if (strcmp(priority, "High") == 0 || strcmp(priority, "high") == 0) {
        *out_priority = PRIORITY_HIGH;
        return 1;
    } else if (strcmp(priority, "Critical") == 0 || strcmp(priority, "critical") == 0) {
        *out_priority = PRIORITY_CRITICAL;
        return 1;
    }
    return 0;
}

// Validate status string -> enum
int validate_status(const char *status, TicketStatus *out_status) {
    if (!status) return 0;
    
    if (strcmp(status, "Open") == 0 || strcmp(status, "open") == 0) {
        *out_status = STATUS_OPEN;
        return 1;
    } else if (strcmp(status, "Pending") == 0 || strcmp(status, "pending") == 0) {
        *out_status = STATUS_PENDING;
        return 1;
    } else if (strcmp(status, "Assigned") == 0 || strcmp(status, "assigned") == 0) {
        *out_status = STATUS_ASSIGNED;
        return 1;
    } else if (strcmp(status, "In Progress") == 0 || strcmp(status, "in progress") == 0) {
        *out_status = STATUS_IN_PROGRESS;
        return 1;
    } else if (strcmp(status, "Resolved") == 0 || strcmp(status, "resolved") == 0) {
        *out_status = STATUS_RESOLVED;
        return 1;
    } else if (strcmp(status, "Closed") == 0 || strcmp(status, "closed") == 0) {
        *out_status = STATUS_CLOSED;
        return 1;
    }
    return 0;
}

// Validate equipment type string -> enum
int validate_equipment_type(const char *type, EquipmentType *out_type) {
    if (!type) return 0;
    
    if (strcmp(type, "Laptop") == 0 || strcmp(type, "laptop") == 0) {
        *out_type = EQUIP_LAPTOP;
        return 1;
    } else if (strcmp(type, "Desktop") == 0 || strcmp(type, "desktop") == 0) {
        *out_type = EQUIP_DESKTOP;
        return 1;
    } else if (strcmp(type, "Monitor") == 0 || strcmp(type, "monitor") == 0) {
        *out_type = EQUIP_MONITOR;
        return 1;
    } else if (strcmp(type, "Printer") == 0 || strcmp(type, "printer") == 0) {
        *out_type = EQUIP_PRINTER;
        return 1;
    } else if (strcmp(type, "Server") == 0 || strcmp(type, "server") == 0) {
        *out_type = EQUIP_SERVER;
        return 1;
    } else if (strcmp(type, "Network Device") == 0 || strcmp(type, "network device") == 0) {
        *out_type = EQUIP_NETWORK_DEVICE;
        return 1;
    } else if (strcmp(type, "Mobile") == 0 || strcmp(type, "mobile") == 0) {
        *out_type = EQUIP_MOBILE;
        return 1;
    }
    return 0;
}

// Validate integer within range
int validate_integer_range(int value, int min, int max, const char *label) {
    if (value < min || value > max) {
        printf("Invalid %s: %d (must be between %d and %d)\n", label, value, min, max);
        return 0;
    }
    return 1;
}

// Validate equipment name not empty
int validate_equip_name(const char *name) {
    if (!name || strlen(name) == 0) {
        printf("Equipment name cannot be empty.\n");
        return 0;
    }
    if (strlen(name) > MAX_EQUIP_NAME) {
        printf("Equipment name too long (max %d chars).\n", MAX_EQUIP_NAME);
        return 0;
    }
    return 1;
}

// Validate serial number format (alphanumeric, 5-30 chars)
int validate_serial_number(const char *serial) {
    if (!serial || strlen(serial) < 5 || strlen(serial) > 30) {
        return 0;
    }
    int i;
    for (i = 0; serial[i]; i++) {
        if (!isalnum((unsigned char)serial[i]) && serial[i] != '-') {
            return 0;
        }
    }
    return 1;
}

// Get category from string (with error handling - returns display name)
const char *category_to_string(TicketCategory category) {
    switch (category) {
        case CATEGORY_HARDWARE: return "Hardware";
        case CATEGORY_SOFTWARE: return "Software";
        case CATEGORY_NETWORK: return "Network";
        case CATEGORY_SECURITY: return "Security";
        case CATEGORY_OTHER: return "Other";
        default: return "Unknown";
    }
}

// Get priority from string (with error handling - returns display name)
const char *priority_to_string(TicketPriority priority) {
    switch (priority) {
        case PRIORITY_LOW: return "Low";
        case PRIORITY_MEDIUM: return "Medium";
        case PRIORITY_HIGH: return "High";
        case PRIORITY_CRITICAL: return "Critical";
        default: return "Unknown";
    }
}

// Get status from string (with error handling - returns display name)
const char *status_to_string(TicketStatus status) {
    switch (status) {
        case STATUS_OPEN: return "Open";
        case STATUS_PENDING: return "Pending";
        case STATUS_ASSIGNED: return "Assigned";
        case STATUS_IN_PROGRESS: return "In Progress";
        case STATUS_RESOLVED: return "Resolved";
        case STATUS_CLOSED: return "Closed";
        default: return "Unknown";
    }
}

// Get equipment type from string (with error handling - returns display name)
const char *equipment_type_to_string(EquipmentType type) {
    switch (type) {
        case EQUIP_LAPTOP: return "Laptop";
        case EQUIP_DESKTOP: return "Desktop";
        case EQUIP_MONITOR: return "Monitor";
        case EQUIP_PRINTER: return "Printer";
        case EQUIP_SERVER: return "Server";
        case EQUIP_NETWORK_DEVICE: return "Network Device";
        case EQUIP_MOBILE: return "Mobile";
        case EQUIP_OTHER: return "Other";
        default: return "Unknown";
    }
}

// Safe read of integer input
int safe_read_int(void) {
    char buf[64];
    safe_read_string(buf, sizeof(buf), "");
    return atoi(buf);
}

// Safe read of string input with length limit
void safe_read_string(char *buf, int buf_size, const char *prompt) {
    printf("%s", prompt);
    if (fgets(buf, buf_size, stdin) != NULL) {
        // Remove trailing newline
        int len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') {
            buf[len - 1] = '\0';
        }
        if (len > 0 && buf[len - 1] == '\r') {
            buf[len - 1] = '\0';
        }
    }
}