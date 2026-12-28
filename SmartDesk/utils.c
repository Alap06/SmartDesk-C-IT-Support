#include "utils.h"
#include <ctype.h>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#else
#include <unistd.h>
#include <limits.h>
#endif

// Resolve the data directory used for persistent storage.
// Default: <project>/SmartDesk/data (relative to the executable location).
// Can be overridden by setting the SMARTDESK_DATA_DIR environment variable.
void get_data_dir(char *buf, int buf_size) {
    const char *env = getenv("SMARTDESK_DATA_DIR");
    if (env && env[0] != '\0') {
        snprintf(buf, (size_t)buf_size, "%s", env);
        return;
    }

#ifdef _WIN32
    char exe_path[512];
    DWORD len = GetModuleFileNameA(NULL, exe_path, (DWORD)sizeof(exe_path));
    if (len > 0 && len < (DWORD)sizeof(exe_path)) {
        char *slash = strrchr(exe_path, '\\');
        if (slash) *slash = '\0';
        snprintf(buf, (size_t)buf_size, "%s\\data", exe_path);
        return;
    }
    snprintf(buf, (size_t)buf_size, ".\\data");
#else
    char exe_path[512];
    ssize_t len = readlink("/proc/self/exe", exe_path, sizeof(exe_path) - 1);
    if (len > 0) {
        exe_path[len] = '\0';
        char *slash = strrchr(exe_path, '/');
        if (slash) *slash = '\0';
        snprintf(buf, (size_t)buf_size, "%s/data", exe_path);
        return;
    }
    snprintf(buf, (size_t)buf_size, "./data");
#endif
}

// Pause until the user presses Enter
void pause_screen(void) {
    char buf[64];
    printf("\nPress Enter to continue...");
    fflush(stdout);
    if (fgets(buf, sizeof(buf), stdin) != NULL) {
        if (strchr(buf, '\n') == NULL) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }
    }
}

// Clear any remaining characters on the current input line
void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

// Read an integer from stdin, returns 0 on invalid input
int get_integer_input(void) {
    char buf[64];
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 0;
    }
    if (strchr(buf, '\n') == NULL) {
        clear_input_buffer();
    }
    return atoi(buf);
}

// Print a centered/boxed header
void print_header(const char *title) {
    int len = title ? (int)strlen(title) : 0;
    int i;
    printf("\n");
    for (i = 0; i < len + 4; i++) printf("=");
    printf("\n  %s\n", title ? title : "");
    for (i = 0; i < len + 4; i++) printf("=");
    printf("\n\n");
}

// Print a section title
void print_section(const char *title) {
    printf("\n--- %s ---\n", title ? title : "");
}

// Current time
time_t get_current_time(void) {
    return time(NULL);
}

// Format time into buf using the standard display format
void format_time(time_t t, char *buf, int buf_size) {
    if (!buf || buf_size <= 0) return;
    struct tm tm_info;
#ifdef _WIN32
    localtime_s(&tm_info, &t);
#else
    localtime_r(&t, &tm_info);
#endif
    strftime(buf, (size_t)buf_size, UPDATED_AT_FORMAT, &tm_info);
}

// Case-insensitive comparison helper
static int equal_ignore_case(const char *a, const char *b) {
    if (!a || !b) return 0;
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

// String to role conversion
UserRole string_to_role(const char *role_str) {
    if (equal_ignore_case(role_str, "Employee") || equal_ignore_case(role_str, "1")) {
        return ROLE_EMPLOYEE;
    }
    if (equal_ignore_case(role_str, "Technician") || equal_ignore_case(role_str, "2")) {
        return ROLE_TECHNICIAN;
    }
    if (equal_ignore_case(role_str, "Administrator") || equal_ignore_case(role_str, "Admin") || equal_ignore_case(role_str, "3")) {
        return ROLE_ADMINISTRATOR;
    }
    return ROLE_EMPLOYEE;
}

const char *role_to_string(UserRole role) {
    switch (role) {
        case ROLE_EMPLOYEE: return "Employee";
        case ROLE_TECHNICIAN: return "Technician";
        case ROLE_ADMINISTRATOR: return "Administrator";
        default: return "Unknown";
    }
}

// String to priority conversion
TicketPriority string_to_priority(const char *priority_str) {
    if (equal_ignore_case(priority_str, "Low") || equal_ignore_case(priority_str, "1")) {
        return PRIORITY_LOW;
    }
    if (equal_ignore_case(priority_str, "Medium") || equal_ignore_case(priority_str, "2")) {
        return PRIORITY_MEDIUM;
    }
    if (equal_ignore_case(priority_str, "High") || equal_ignore_case(priority_str, "3")) {
        return PRIORITY_HIGH;
    }
    if (equal_ignore_case(priority_str, "Critical") || equal_ignore_case(priority_str, "4")) {
        return PRIORITY_CRITICAL;
    }
    return PRIORITY_LOW;
}

// String to category conversion
TicketCategory string_to_category(const char *category_str) {
    if (equal_ignore_case(category_str, "Hardware") || equal_ignore_case(category_str, "1")) {
        return CATEGORY_HARDWARE;
    }
    if (equal_ignore_case(category_str, "Software") || equal_ignore_case(category_str, "2")) {
        return CATEGORY_SOFTWARE;
    }
    if (equal_ignore_case(category_str, "Network") || equal_ignore_case(category_str, "3")) {
        return CATEGORY_NETWORK;
    }
    if (equal_ignore_case(category_str, "Security") || equal_ignore_case(category_str, "4")) {
        return CATEGORY_SECURITY;
    }
    return CATEGORY_OTHER;
}

// String to equipment type conversion
EquipmentType string_to_equipment_type(const char *type_str) {
    if (equal_ignore_case(type_str, "Laptop") || equal_ignore_case(type_str, "1")) {
        return EQUIP_LAPTOP;
    }
    if (equal_ignore_case(type_str, "Desktop") || equal_ignore_case(type_str, "2")) {
        return EQUIP_DESKTOP;
    }
    if (equal_ignore_case(type_str, "Monitor") || equal_ignore_case(type_str, "3")) {
        return EQUIP_MONITOR;
    }
    if (equal_ignore_case(type_str, "Printer") || equal_ignore_case(type_str, "4")) {
        return EQUIP_PRINTER;
    }
    if (equal_ignore_case(type_str, "Server") || equal_ignore_case(type_str, "5")) {
        return EQUIP_SERVER;
    }
    if (equal_ignore_case(type_str, "Network Device") || equal_ignore_case(type_str, "6")) {
        return EQUIP_NETWORK_DEVICE;
    }
    if (equal_ignore_case(type_str, "Mobile") || equal_ignore_case(type_str, "7")) {
        return EQUIP_MOBILE;
    }
    return EQUIP_OTHER;
}

// Safe bounded string copy (always NUL-terminates)
void safe_strcpy(char *dest, const char *src, int dest_size) {
    if (!dest || dest_size <= 0) return;
    dest[0] = '\0';
    if (!src) return;
    snprintf(dest, (size_t)dest_size, "%s", src);
}
