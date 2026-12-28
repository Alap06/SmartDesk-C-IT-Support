#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Maximum lengths
#define MAX_USERNAME 50
#define MAX_PASSWORD 50
#define MAX_TITLE 100
#define MAX_DESC 500
#define MAX_CATEGORY 30
#define MAX_PRIORITY 20
#define MAX_EQUIP_NAME 80
#define MAX_EQUIP_TYPE 50
#define PATH_MAX 260

// Role enumeration
typedef enum {
    ROLE_EMPLOYEE = 1,
    ROLE_TECHNICIAN,
    ROLE_ADMINISTRATOR
} UserRole;

// Status enumeration
typedef enum {
    STATUS_OPEN = 1,
    STATUS_PENDING,
    STATUS_ASSIGNED,
    STATUS_IN_PROGRESS,
    STATUS_RESOLVED,
    STATUS_CLOSED
} TicketStatus;

// Priority enumeration
typedef enum {
    PRIORITY_LOW = 1,
    PRIORITY_MEDIUM,
    PRIORITY_HIGH,
    PRIORITY_CRITICAL
} TicketPriority;

// Category enumeration
typedef enum {
    CATEGORY_HARDWARE = 1,
    CATEGORY_SOFTWARE,
    CATEGORY_NETWORK,
    CATEGORY_SECURITY,
    CATEGORY_OTHER
} TicketCategory;

// Equipment type enumeration
typedef enum {
    EQUIP_LAPTOP = 1,
    EQUIP_DESKTOP,
    EQUIP_MONITOR,
    EQUIP_PRINTER,
    EQUIP_SERVER,
    EQUIP_NETWORK_DEVICE,
    EQUIP_MOBILE,
    EQUIP_OTHER
} EquipmentType;

// User structure
typedef struct {
    int id;
    char username[MAX_USERNAME];
    char password[50]; // Hashed in production; for academic: documented plaintext limitation
    UserRole role;
    int active;
} User;

// Employee structure
typedef struct {
    int id;
    char name[MAX_USERNAME];
    char department[MAX_USERNAME];
    User user; // Linked authentication
} Employee;

// Technician structure
typedef struct {
    int id;
    char name[MAX_USERNAME];
    char specialization[MAX_USERNAME];
    int available; // 1 = available, 0 = busy
    int tickets_resolved;
    double total_resolution_time;
} Technician;

// Ticket structure
typedef struct {
    int id;
    int employee_id;
    int technician_id; // 0 if unassigned
    char title[MAX_TITLE];
    char description[MAX_DESC];
    TicketCategory category;
    TicketPriority priority;
    TicketStatus status;
    time_t creation_date;
    time_t last_modified;
    char resolution_description[MAX_DESC];
    int reopen_count;
} Ticket;

// Comment structure (for ticket comments)
typedef struct Comment {
    int id;
    int ticket_id;
    int user_id;
    char text[MAX_DESC];
    time_t date;
    struct Comment *next;
} Comment;

// Activity Log structure
typedef struct ActivityLog {
    int id;
    int ticket_id;
    int user_id;
    char action[MAX_DESC];
    char details[MAX_DESC];
    time_t timestamp;
    struct ActivityLog *next;
} ActivityLog;

// Equipment structure
typedef struct {
    int id;
    char name[MAX_EQUIP_NAME];
    EquipmentType type;
    char brand[MAX_EQUIP_NAME];
    char serial_number[MAX_EQUIP_NAME];
    int assigned_employee_id;
    time_t acquisition_date;
    int status; // 1=active, 0=maintenance, -1=retired
    int incidents; // Incident counter
    char maintenance_history[MAX_DESC];
} Equipment;

// Notification structure
typedef struct Notification {
    int id;
    int ticket_id;
    int user_id;
    char message[MAX_DESC];
    time_t timestamp;
    int read; // 0 = unread, 1 = read
    struct Notification *next;
} Notification;

// Priority queue node
typedef struct PQNode {
    int ticket_id;
    int priority; // 1=Low, 2=Medium, 3=High, 4=Critical
    struct PQNode *next;
} PQNode;

// Stack node for undo operations
typedef struct StackNode {
    int operation_type; // 1=create, 2=modify, 3=assign, 4=status, 5=delete
    int ticket_id;
    char old_value[MAX_DESC];
    char new_value[MAX_DESC];
    struct StackNode *next;
} StackNode;

// Priority queue container
struct PriorityQueue {
    PQNode *head;
    int count;
};

// Stack container
struct Stack {
    StackNode *top;
    int size;
};

// Global constants
#define UPDATED_AT_FORMAT "%Y-%m-%d %H:%M:%S"

// Function declarations
int ensure_dir(const char *path);
void get_data_dir(char *buf, int buf_size);
void pause_screen(void);
int get_integer_input(void);
void clear_input_buffer(void);
void print_header(const char *title);
void print_section(const char *title);
time_t get_current_time(void);
void format_time(time_t t, char *buf, int buf_size);
UserRole string_to_role(const char *role_str);
const char *role_to_string(UserRole role);
TicketPriority string_to_priority(const char *priority_str);
const char *priority_to_string(TicketPriority priority);
TicketCategory string_to_category(const char *category_str);
const char *category_to_string(TicketCategory category);
EquipmentType string_to_equipment_type(const char *type_str);
const char *equipment_type_to_string(EquipmentType type);

// Safe string copy
void safe_strcpy(char *dest, const char *src, int dest_size);

// Memory check macro
#define SAFE_MALLOC(ptr, type, count) do { \
    ptr = calloc(count, sizeof(type)); \
    if (!ptr) { \
        fprintf(stderr, "Memory allocation failed at %s:%d\n", __FILE__, __LINE__); \
        exit(EXIT_FAILURE); \
    } \
} while(0)

#endif // UTILS_H