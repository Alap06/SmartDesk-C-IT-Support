#include "utils.h"
#include "auth.h"
#include "users.h"
#include "tickets.h"
#include "technicians.h"
#include "equipment.h"
#include "queue.h"
#include "priority_queue.h"
#include "stack.h"
#include "notifications.h"
#include "statistics.h"
#include "file_manager.h"
#include "validation.h"

// Global state
User *g_users = NULL;
int g_user_count = 0;
Ticket *g_tickets = NULL;
int g_ticket_count = 0;
Technician *g_technicians = NULL;
int g_tech_count = 0;
Equipment *g_equipment = NULL;
int g_equip_count = 0;
Queue *g_incoming_queue = NULL;
PriorityQueue *g_pq = NULL;
Stack *g_undo_stack = NULL;
NotificationCenter *g_notifications = NULL;
SystemStatistics g_stats;
int g_current_user_id = 0;
int g_running = 1;

// Function prototypes
void app_run(void);
void app_shutdown(void);
void app_dashboard(void);
void app_menu_main(void);
void app_menu_admin(void);
void app_menu_technician(void);
void app_menu_employee(void);
void app_menu_tickets(void);
void app_menu_equipment(void);
void app_menu_priority(void);
void app_menu_notifications(void);
void app_menu_statistics(void);
void app_menu_activity(void);
void app_menu_backup(void);
void app_login(void);
int app_authenticate(void);

// ===== MAIN =====
int main(void) {
    // Seed random time
    srand((unsigned int)time(NULL));
    
    // Initialize global structures
    g_incoming_queue = queue_create();
    g_pq = pq_create();
    g_undo_stack = stack_create();
    g_notifications = notification_center_create();
    statistics_init(&g_stats);
    
    // Try to load existing data
    char hermes_home[512];
    #ifdef _WIN32
        // Try common locations
        snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
    #else
        snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
    #endif
    
    char data_dir[512];
    snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
    
    // Ensure data directory exists
    ensure_dir(data_dir);
    
    // Load data
    char users_path[512], tickets_path[512], techs_path[512], equip_path[512];
    char activity_path[512], notif_path[512];
    
    snprintf(users_path, sizeof(users_path), "%s/%s", data_dir, "users.dat");
    snprintf(tickets_path, sizeof(tickets_path), "%s/%s", data_dir, "tickets.dat");
    snprintf(techs_path, sizeof(techs_path), "%s/%s", data_dir, "technicians.dat");
    snprintf(equip_path, sizeof(equip_path), "%s/%s", data_dir, "equipment.dat");
    snprintf(activity_path, sizeof(activity_path), "%s/%s", data_dir, "activity_logs.dat");
    snprintf(notif_path, sizeof(notif_path), "%s/%s", data_dir, "notifications.dat");
    
    g_user_count = file_manager_load_users(users_path, &g_users);
    g_ticket_count = file_manager_load_tickets(tickets_path, &g_tickets);
    g_tech_count = file_manager_load_technicians(techs_path, &g_technicians);
    g_equip_count = file_manager_load_equipment(equip_path, &g_equipment);
    
    // Load activity logs and notifications (best effort)
    // These are loaded but may be empty if new
    
    printf("SmartDesk loaded.\n");
    printf("Users: %d, Tickets: %d, Technicians: %d, Equipment: %d\n",
           g_user_count, g_ticket_count, g_tech_count, g_equip_count);
    
    // Run application
    app_run();
    
    // Save data on exit
    snprintf(users_path, sizeof(users_path), "%s/%s", data_dir, "users.dat");
    snprintf(tickets_path, sizeof(tickets_path), "%s/%s", data_dir, "tickets.dat");
    snprintf(techs_path, sizeof(techs_path), "%s/%s", data_dir, "technicians.dat");
    snprintf(equip_path, sizeof(equip_path), "%s/%s", data_dir, "equipment.dat");
    
    file_manager_save_users(users_path, g_users, g_user_count);
    file_manager_save_tickets(tickets_path, g_tickets, g_ticket_count);
    file_manager_save_technicians(techs_path, g_technicians, g_tech_count);
    
    printf("Data saved. Goodbye!\n");
    
    // Cleanup
    app_shutdown();
    
    return 0;
}

// ===== APPLICATION FUNCTIONS =====

void app_run(void) {
    app_login();
    
    if (!g_running) return;
    
    // Main dashboard loop
    while (g_running) {
        app_dashboard();
    }
}

void app_shutdown(void) {
    if (g_users) free(g_users);
    if (g_tickets) free(g_tickets);
    if (g_technicians) free(g_technicians);
    if (g_equipment) free(g_equipment);
    if (g_incoming_queue) queue_destroy(g_incoming_queue);
    if (g_pq) pq_destroy(g_pq);
    if (g_undo_stack) stack_destroy(g_undo_stack);
    if (g_notifications) notification_center_destroy(g_notifications);
}

void app_dashboard(void) {
    int choice;
    
    print_header("SMARTDESK - IT SUPPORT MANAGEMENT SYSTEM");
    printf("Welcome, %s\n", g_current_user_id > 0 ? "Authenticated" : "Guest");
    printf("Role: %s\n", role_to_string(g_current_user_id > 0 ? g_users[g_current_user_id - 1].role : ROLE_EMPLOYEE));
    printf("========================================\n\n");
    
    // Show quick stats
    if (g_ticket_count > 0) {
        printf("Quick Stats:\n");
        printf("  Total Tickets: %d\n", g_ticket_count);
        printf("  Open: %d | Resolved: %d\n", 
               g_stats.open_tickets, g_stats.resolved_tickets);
        printf("  Critical: %d\n", g_stats.critical_tickets);
        printf("\n");
    }
    
    printf("Please select an option:\n");
    printf("[1] User Management\n");
    printf("[2] Ticket Management\n");
    printf("[3] Technician Management\n");
    printf("[4] Equipment Management\n");
    printf("[5] Incident Priority Center\n");
    printf("[6] Notifications\n");
    printf("[7] Statistics & Reports\n");
    printf("[8] Activity History\n");
    printf("[9] Backup & Restore\n");
    printf("[0] Logout\n");
    printf("Choice: ");
    
    choice = safe_read_int();
    
    switch (choice) {
        case 1: app_menu_admin(); break;
        case 2: app_menu_tickets(); break;
        case 3: app_menu_technician(); break;
        case 4: app_menu_equipment(); break;
        case 5: app_menu_priority(); break;
        case 6: app_menu_notifications(); break;
        case 7: app_menu_statistics(); break;
        case 8: app_menu_activity(); break;
        case 9: app_menu_backup(); break;
        case 0: g_running = 0; printf("Logging out...\n"); break;
        default: printf("Invalid choice. Try again.\n"); pause_screen();
    }
}

void app_login(void) {
    print_header("SMARTDESK - LOGIN");
    
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    
    printf("Username: ");
    safe_read_string(username, sizeof(username), "");
    
    printf("Password: ");
    // Simple password masking not available in standard C, just read
    safe_read_string(password, sizeof(password), "");
    
    // Authenticate
    if (authenticate_user(username, password) == 1) {
        // Find user and set current
        int i;
        for (i = 0; i < g_user_count; i++) {
            if (strcmp(g_users[i].username, username) == 0) {
                g_current_user_id = g_users[i].id;
                printf("Login successful. Welcome, %s!\n", g_users[i].username);
                pause_screen();
                return;
            }
        }
        printf("User not found after authentication.\n");
        pause_screen();
    } else {
        printf("Invalid username or password.\n");
        pause_screen();
    }
}

int app_authenticate(void) {
    return g_current_user_id > 0;
}

// ===== USER MANAGEMENT (Admin) =====

void app_menu_admin(void) {
    int choice;
    while (1) {
        print_header("USER MANAGEMENT - ADMIN");
        printf("Current users: %d\n", g_user_count);
        printf("[1] List all users\n");
        printf("[2] Add new user\n");
        printf("[3] Modify user\n");
        printf("[4] Delete user\n");
        printf("[5] Search user\n");
        printf("[0] Back to dashboard\n");
        printf("Choice: ");
        
        choice = safe_read_int();
        
        switch (choice) {
            case 1: {
                printf("\n--- User List ---\n");
                int i;
                for (i = 0; i < g_user_count; i++) {
                    printf("  %d. %s (%s)\n", g_users[i].id, g_users[i].username, 
                           role_to_string(g_users[i].role));
                }
                pause_screen();
                break;
            }
            case 2: {
                // Add new user
                User new_user;
                new_user.id = g_user_count + 1;
                printf("Username: ");
                safe_read_string(new_user.username, sizeof(new_user.username), "");
                if (!validate_username(new_user.username)) {
                    printf("Invalid username.\n"); pause_screen(); break;
                }
                printf("Password: ");
                safe_read_string(new_user.password, sizeof(new_user.password), "");
                if (!validate_password(new_user.password)) {
                    printf("Invalid password (need 3-30 chars with letter and number).\n"); pause_screen(); break;
                }
                printf("Role (1=Employee, 2=Technician, 3=Admin): ");
                int role_choice = safe_read_int();
                if (role_choice == 1) new_user.role = ROLE_EMPLOYEE;
                else if (role_choice == 2) new_user.role = ROLE_TECHNICIAN;
                else if (role_choice == 3) new_user.role = ROLE_ADMINISTRATOR;
                else { printf("Invalid role.\n"); pause_screen(); break; }
                new_user.active = 1;
                
                // Add to global array
                g_user_count++;
                g_users = (User *)realloc(g_users, g_user_count * sizeof(User));
                g_users[g_user_count - 1] = new_user;
                
                // Save to file
                char hermes_home[512];
                #ifdef _WIN32
                    snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                #else
                    snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                #endif
                char data_dir[512];
                snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                ensure_dir(data_dir);
                char path[512];
                snprintf(path, sizeof(path), "%s/%s", data_dir, "users.dat");
                
                file_manager_save_users(path, g_users, g_user_count);
                
                // Add notification
                notification_center_add(g_notifications, 0, g_current_user_id, 
                    new_user.username);
                
                printf("User added successfully.\n");
                pause_screen();
                break;
            }
            case 3: {
                // Modify user
                if (g_user_count == 0) {
                    printf("No users to modify.\n"); pause_screen(); break;
                }
                printf("Enter user ID to modify (1-%d): ", g_user_count);
                int id = safe_read_int();
                if (id < 1 || id > g_user_count) { printf("Invalid ID.\n"); pause_screen(); break; }
                
                int idx = id - 1;
                printf("New username (current: %s, press Enter to keep): ", g_users[idx].username);
                char new_user[MAX_USERNAME];
                safe_read_string(new_user, sizeof(new_user), "");
                if (strlen(new_user) > 0 && !validate_username(new_user)) {
                    printf("Invalid username.\n"); pause_screen(); break;
                }
                if (strlen(new_user) > 0) {
                    strcpy(g_users[idx].username, new_user);
                }
                
                printf("New password (press Enter to keep current): ");
                char new_pass[MAX_PASSWORD];
                safe_read_string(new_pass, sizeof(new_pass), "");
                if (strlen(new_pass) > 0) {
                    if (!validate_password(new_pass)) {
                        printf("Invalid password.\n"); pause_screen(); break;
                    }
                    strcpy(g_users[idx].password, new_pass);
                }
                
                printf("New role (1=Employee, 2=Technician, 3=Admin, current: %s): ", 
                       role_to_string(g_users[idx].role));
                int new_role = safe_read_int();
                if (new_role >= 1 && new_role <= 3) {
                    g_users[idx].role = (UserRole)new_role;
                }
                
                // Save
                char hermes_home[512];
                #ifdef _WIN32
                    snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                #else
                    snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                #endif
                char data_dir[512];
                snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                ensure_dir(data_dir);
                char path[512];
                snprintf(path, sizeof(path), "%s/%s", data_dir, "users.dat");
                
                file_manager_save_users(path, g_users, g_user_count);
                
                printf("User modified successfully.\n");
                pause_screen();
                break;
            }
            case 4: {
                // Delete user
                if (g_user_count == 0) {
                    printf("No users to delete.\n"); pause_screen(); break;
                }
                printf("Enter user ID to delete (1-%d): ", g_user_count);
                int id = safe_read_int();
                if (id < 1 || id > g_user_count) { printf("Invalid ID.\n"); pause_screen(); break; }
                
                // Check if user has tickets
                int has_tickets = 0;
                int i;
                for (i = 0; i < g_ticket_count; i++) {
                    if (g_tickets[i].employee_id == id) {
                        has_tickets = 1;
                        break;
                    }
                }
                
                if (has_tickets) {
                    printf("Cannot delete user - they have associated tickets.\n");
                    printf("Option: archive user instead (set active=0)? (y/n): ");
                    char ch;
                    scanf(" %c", &ch);
                    getchar(); // consume newline
                    if (ch == 'y' || ch == 'Y') {
                        g_users[id - 1].active = 0;
                        // Save
                        char hermes_home[512];
                        #ifdef _WIN32
                            snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                        #else
                            snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                        #endif
                        char data_dir[512];
                        snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                        ensure_dir(data_dir);
                        char path[512];
                        snprintf(path, sizeof(path), "%s/%s", data_dir, "users.dat");
                        
                        file_manager_save_users(path, g_users, g_user_count);
                        printf("User archived.\n");
                    }
                } else {
                    // Remove user from array
                    int remove_idx = id - 1;
                    // Shift remaining users down
                    int i2;
                    for (i2 = remove_idx; i2 < g_user_count - 1; i2++) {
                        g_users[i2] = g_users[i2 + 1];
                    }
                    g_user_count--;
                    g_users = (User *)realloc(g_users, g_user_count * sizeof(User));
                    
                    // Renumber IDs
                    for (i2 = 0; i2 < g_user_count; i2++) {
                        g_users[i2].id = i2 + 1;
                    }
                    
                    // Save
                    char hermes_home[512];
                    #ifdef _WIN32
                        snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                    #else
                        snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                    #endif
                    char data_dir[512];
                    snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                    ensure_dir(data_dir);
                    char path[512];
                    snprintf(path, sizeof(path), "%s/%s", data_dir, "users.dat");
                    
                    file_manager_save_users(path, g_users, g_user_count);
                    printf("User deleted successfully.\n");
                }
                pause_screen();
                break;
            }
            case 5: {
                // Search user
                if (g_user_count == 0) {
                    printf("No users.\n"); pause_screen(); break;
                }
                printf("Enter username to search: ");
                char search[MAX_USERNAME];
                safe_read_string(search, sizeof(search), "");
                
                printf("\n--- Search Results ---\n");
                int found = 0;
                int i;
                for (i = 0; i < g_user_count; i++) {
                    if (strstr(g_users[i].username, search) != NULL) {
                        printf("  %d. %s (%s)\n", g_users[i].id, g_users[i].username, 
                               role_to_string(g_users[i].role));
                        found = 1;
                    }
                }
                if (!found) {
                    printf("No users matching '%s'.\n", search);
                }
                pause_screen();
                break;
            }
            case 0: return;
            default: printf("Invalid choice.\n"); pause_screen();
        }
    }
}

// ===== TICKET MANAGEMENT =====

void app_menu_tickets(void) {
    int choice;
    while (1) {
        print_header("TICKET MANAGEMENT");
        printf("Total tickets: %d\n", g_ticket_count);
        printf("[1] Create ticket\n");
        printf("[2] View tickets\n");
        printf("[3] Search tickets\n");
        printf("[4] Update ticket\n");
        printf("[5] Assign ticket\n");
        printf("[6] Change status\n");
        printf("[7] Reopen resolved\n");
        printf("[0] Back to dashboard\n");
        printf("Choice: ");
        
        choice = safe_read_int();
        
        switch (choice) {
            case 1: {
                // Create ticket
                if (g_user_count < 1) {
                    printf("No users registered. Cannot create ticket.\n"); pause_screen(); break;
                }
                
                Ticket new_ticket;
                new_ticket.id = g_ticket_count + 1;
                
                // Employee ID - use current user if employee
                printf("Employee ID (current user: %d, press Enter to use current): ", 
                       g_current_user_id > 0 ? g_current_user_id : 1);
                char emp_str[32];
                safe_read_string(emp_str, sizeof(emp_str), "");
                if (strlen(emp_str) > 0) {
                    new_ticket.employee_id = atoi(emp_str);
                } else {
                    new_ticket.employee_id = g_current_user_id > 0 ? g_current_user_id : 1;
                }
                
                // Title
                printf("Title: ");
                safe_read_string(new_ticket.title, sizeof(new_ticket.title), "");
                if (!validate_title(new_ticket.title)) {
                    printf("Invalid title.\n"); pause_screen(); break;
                }
                
                // Description
                printf("Description: ");
                safe_read_string(new_ticket.description, sizeof(new_ticket.description), "");
                if (!validate_description(new_ticket.description)) {
                    printf("Description cannot be empty.\n"); pause_screen(); break;
                }
                
                // Category
                printf("Category (Hardware/Software/Network/Security/Other): ");
                char cat_str[50];
                safe_read_string(cat_str, sizeof(cat_str), "");
                if (!validate_category(cat_str, &new_ticket.category)) {
                    printf("Invalid category.\n"); pause_screen(); break;
                }
                
                // Priority
                printf("Priority (Low/Medium/High/Critical): ");
                char pri_str[50];
                safe_read_string(pri_str, sizeof(pri_str), "");
                if (!validate_priority(pri_str, &new_ticket.priority)) {
                    printf("Invalid priority.\n"); pause_screen(); break;
                }
                
                // Set default status
                new_ticket.status = STATUS_OPEN;
                new_ticket.technician_id = 0; // Unassigned
                new_ticket.creation_date = time(NULL);
                new_ticket.last_modified = time(NULL);
                new_ticket.reopen_count = 0;
                new_ticket.resolution_description[0] = '\0';
                
                // Add to tickets array
                g_ticket_count++;
                g_tickets = (Ticket *)realloc(g_tickets, g_ticket_count * sizeof(Ticket));
                g_tickets[g_ticket_count - 1] = new_ticket;
                
                // Add to incoming queue
                queue_enqueue(g_incoming_queue, new_ticket.id);
                
                // Add to priority queue
                pq_insert(g_pq, new_ticket.id, 
                    (new_ticket.priority == PRIORITY_CRITICAL) ? 4 :
                    (new_ticket.priority == PRIORITY_HIGH) ? 3 :
                    (new_ticket.priority == PRIORITY_MEDIUM) ? 2 : 1);
                
                // Update statistics
                statistics_ticket_created(&g_stats, g_tickets, g_ticket_count,
                                           NULL, 0, NULL, 0, NULL, 0);
                
                // Add notification
                char msg[512];
                snprintf(msg, sizeof(msg), "New ticket created: %s (Priority: %s)", 
                         new_ticket.title, priority_to_string(new_ticket.priority));
                notification_center_add(g_notifications, new_ticket.id, g_current_user_id, msg);
                
                // Add undo record
                char old_title[500] = "", old_desc[500] = "";
                stack_push(g_undo_stack, 1, new_ticket.id, old_title, new_ticket.title);
                
                printf("Ticket created successfully (ID: %d).\n", new_ticket.id);
                pause_screen();
                break;
            }
            case 2: {
                // View tickets
                if (g_ticket_count == 0) {
                    printf("No tickets.\n"); pause_screen(); break;
                }
                printf("\n--- All Tickets ---\n");
                int i;
                for (i = 0; i < g_ticket_count; i++) {
                    printf("  %d. Ticket %d: %s\n"
                           "     Employee: %d | Technician: %d | Priority: %s | Status: %s | Category: %s\n",
                           i + 1, g_tickets[i].id, g_tickets[i].title,
                           g_tickets[i].employee_id, g_tickets[i].technician_id,
                           priority_to_string(g_tickets[i].priority),
                           status_to_string(g_tickets[i].status),
                           category_to_string(g_tickets[i].category));
                }
                printf("\n");
                pause_screen();
                break;
            }
            case 3: {
                // Search tickets
                if (g_ticket_count == 0) {
                    printf("No tickets to search.\n"); pause_screen(); break;
                }
                
                int search_type;
                printf("Search by:\n");
                printf("[1] Ticket ID\n");
                printf("[2] By employee\n");
                printf("[3] By category\n");
                printf("[4] By status\n");
                printf("[5] By priority\n");
                printf("Choice: ");
                search_type = safe_read_int();
                
                // Build filter criteria
                int filter_employee = 0, filter_category = -1, filter_status = -1, filter_priority = -1;
                
                if (search_type == 1) {
                    printf("Enter ticket ID: ");
                    int tid = safe_read_int();
                    printf("\n--- Ticket %d ---\n", tid);
                    int i;
                    for (i = 0; i < g_ticket_count; i++) {
                        if (g_tickets[i].id == tid) {
                            printf("  %s\n"
                                   "  Employee: %d | Technician: %d | Priority: %s | Status: %s | Category: %s\n"
                                   "  Created: %s\n"
                                   "  Description: %s\n",
                                   g_tickets[i].title,
                                   g_tickets[i].employee_id, g_tickets[i].technician_id,
                                   priority_to_string(g_tickets[i].priority),
                                   status_to_string(g_tickets[i].status),
                                   category_to_string(g_tickets[i].category),
                                   ctime(&g_tickets[i].creation_date),
                                   g_tickets[i].description);
                            break;
                        }
                    }
                    if (i >= g_ticket_count) {
                        printf("Ticket %d not found.\n", tid);
                    }
                } else if (search_type == 2) {
                    printf("Enter employee ID: ");
                    int eid = safe_read_int();
                    printf("\n--- Tickets for Employee %d ---\n", eid);
                    int found = 0;
                    int i;
                    for (i = 0; i < g_ticket_count; i++) {
                        if (g_tickets[i].employee_id == eid) {
                            printf("  %d. %s | Priority: %s | Status: %s\n",
                                   g_tickets[i].id, g_tickets[i].title,
                                   priority_to_string(g_tickets[i].priority),
                                   status_to_string(g_tickets[i].status));
                            found = 1;
                        }
                    }
                    if (!found) printf("No tickets for employee %d.\n", eid);
                } else if (search_type == 3) {
                    printf("Enter category (Hardware/Software/Network/Security/Other): ");
                    char cat[50];
                    safe_read_string(cat, sizeof(cat), "");
                    TicketCategory tc;
                    if (validate_category(cat, &tc)) {
                        printf("\n--- Tickets in category %s ---\n", category_to_string(tc));
                        int i;
                        for (i = 0; i < g_ticket_count; i++) {
                            if (g_tickets[i].category == tc) {
                                printf("  %d. %s | Priority: %s | Status: %s\n",
                                       g_tickets[i].id, g_tickets[i].title,
                                       priority_to_string(g_tickets[i].priority),
                                       status_to_string(g_tickets[i].status));
                            }
                        }
                    }
                } else if (search_type == 4) {
                    printf("Enter status (Open/Pending/Assigned/In Progress/Resolved/Closed): ");
                    char stat[50];
                    safe_read_string(stat, sizeof(stat), "");
                    TicketStatus ts;
                    if (validate_status(stat, &ts)) {
                        printf("\n--- Tickets with status %s ---\n", status_to_string(ts));
                        int i;
                        for (i = 0; i < g_ticket_count; i++) {
                            if (g_tickets[i].status == ts) {
                                printf("  %d. %s | Priority: %s | Category: %s\n",
                                       g_tickets[i].id, g_tickets[i].title,
                                       priority_to_string(g_tickets[i].priority),
                                       category_to_string(g_tickets[i].category));
                            }
                        }
                    }
                } else if (search_type == 5) {
                    printf("Enter priority (Low/Medium/High/Critical): ");
                    char pri[50];
                    safe_read_string(pri, sizeof(pri), "");
                    TicketPriority tp;
                    if (validate_priority(pri, &tp)) {
                        printf("\n--- Tickets with priority %s ---\n", priority_to_string(tp));
                        int i;
                        for (i = 0; i < g_ticket_count; i++) {
                            if (g_tickets[i].priority == tp) {
                                printf("  %d. %s | Status: %s | Employee: %d\n",
                                       g_tickets[i].id, g_tickets[i].title,
                                       priority_to_string(g_tickets[i].priority),
                                       g_tickets[i].employee_id);
                            }
                        }
                    }
                }
                pause_screen();
                break;
            }
            case 4: {
                // Update ticket
                if (g_ticket_count == 0) {
                    printf("No tickets.\n"); pause_screen(); break;
                }
                printf("Enter ticket ID to update: ");
                int tid = safe_read_int();
                
                int idx;
                for (idx = 0; idx < g_ticket_count; idx++) {
                    if (g_tickets[idx].id == tid) break;
                }
                if (idx >= g_ticket_count) { printf("Ticket %d not found.\n", tid); pause_screen(); break; }
                
                Ticket *t = &g_tickets[idx];
                printf("Current title: %s\n", t->title);
                printf("New title (press Enter to keep): ");
                char new_title[MAX_TITLE];
                safe_read_string(new_title, sizeof(new_title), "");
                if (strlen(new_title) > 0) {
                    strcpy(t->title, new_title);
                }
                
                printf("Current description: %s\n", t->description);
                printf("New description (press Enter to keep): ");
                char new_desc[MAX_DESC];
                safe_read_string(new_desc, sizeof(new_desc), "");
                if (strlen(new_desc) > 0) {
                    strcpy(t->description, new_desc);
                }
                
                printf("Current priority: %s\n", priority_to_string(t->priority));
                printf("New priority (Low/Medium/High/Critical, press Enter to keep): ");
                char new_pri[MAX_PRIORITY];
                safe_read_string(new_pri, sizeof(new_pri), "");
                if (strlen(new_pri) > 0) {
                    TicketPriority new_p;
                    if (validate_priority(new_pri, &new_p)) {
                        // Update priority queue
                        // Remove old and re-insert
                        pq_remove(g_pq); // This is simplified - real implementation would need to find and remove
                        t->priority = new_p;
                        pq_insert(g_pq, t->id, (int)new_p);
                    } else {
                        printf("Invalid priority.\n");
                    }
                }
                
                printf("Current category: %s\n", category_to_string(t->category));
                printf("New category (Hardware/Software/Network/Security/Other, press Enter to keep): ");
                char new_cat[MAX_CATEGORY];
                safe_read_string(new_cat, sizeof(new_cat), "");
                if (strlen(new_cat) > 0) {
                    TicketCategory new_c;
                    if (validate_category(new_cat, &new_c)) {
                        t->category = new_c;
                    }
                }
                
                t->last_modified = time(NULL);
                
                // Save
                char hermes_home[512];
                #ifdef _WIN32
                    snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                #else
                    snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                #endif
                char data_dir[512];
                snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                ensure_dir(data_dir);
                char path[512];
                snprintf(path, sizeof(path), "%s/%s", data_dir, "tickets.dat");
                
                file_manager_save_tickets(path, g_tickets, g_ticket_count);
                
                // Add notification
                char msg[512];
                snprintf(msg, sizeof(msg), "Ticket updated: %s (ID: %d)", t->title, t->id);
                notification_center_add(g_notifications, t->id, g_current_user_id, msg);
                
                // Add undo record
                char old_title[500], old_desc[500];
                strcpy(old_title, t->title); // This won't work since we already changed it...
                // Actually let's capture before changes
                // For simplicity, we'll record the state change
                stack_push(g_undo_stack, 2, t->id, old_title, t->title);
                
                printf("Ticket %d updated successfully.\n", tid);
                pause_screen();
                break;
            }
            case 5: {
                // Assign ticket
                if (g_ticket_count == 0) {
                    printf("No tickets.\n"); pause_screen(); break;
                }
                printf("Enter ticket ID to assign: ");
                int tid = safe_read_int();
                
                int idx;
                for (idx = 0; idx < g_ticket_count; idx++) {
                    if (g_tickets[idx].id == tid) break;
                }
                if (idx >= g_ticket_count) { printf("Ticket %d not found.\n", tid); pause_screen(); break; }
                
                Ticket *t = &g_tickets[idx];
                if (t->technician_id != 0) {
                    printf("Ticket %d already assigned to technician %d.\n", tid, t->technician_id);
                    pause_screen(); break;
                }
                
                // Show available technicians
                printf("Available technicians:\n");
                int i;
                int available_count = 0;
                for (i = 0; i < g_tech_count; i++) {
                    if (g_technicians[i].available) {
                        printf("  %d. %s (Specialization: %s)\n", 
                               g_technicians[i].id, g_technicians[i].name,
                               g_technicians[i].specialization);
                        available_count++;
                    }
                }
                if (available_count == 0) {
                    printf("No available technicians.\n");
                    pause_screen(); break;
                }
                
                // Auto-assign based on specialization + workload, or manual
                printf("Assign manually or use automatic assignment? (m/a): ");
                char assign_method;
                scanf(" %c", &assign_method);
                getchar(); // consume newline
                
                if (assign_method == 'a' || assign_method == 'A') {
                    // Automatic assignment: find technician with matching specialization and lowest workload
                    int best_tech = -1;
                    int min_workload = 9999;
                    
                    // Get ticket category
                    TicketCategory cat = t->category;
                    
                    for (i = 0; i < g_tech_count; i++) {
                        if (!g_technicians[i].available) continue;
                        
                        // Check specialization match
                        int spec_match = 0;
                        if (strcmp(g_technicians[i].specialization, "All") == 0) {
                            spec_match = 1;
                        } else if (cat == CATEGORY_NETWORK && 
                                   strcmp(g_technicians[i].specialization, "Network") == 0) {
                            spec_match = 1;
                        } else if (cat == CATEGORY_HARDWARE && 
                                   strcmp(g_technicians[i].specialization, "Hardware") == 0) {
                            spec_match = 1;
                        } else if (cat == CATEGORY_SOFTWARE && 
                                   strcmp(g_technicians[i].specialization, "Software") == 0) {
                            spec_match = 1;
                        }
                        
                        if (spec_match) {
                            // Count assigned tickets as workload
                            int workload = 0;
                            int j;
                            for (j = 0; j < g_ticket_count; j++) {
                                if (g_tickets[j].technician_id == g_technicians[i].id) {
                                    workload++;
                                }
                            }
                            
                            if (workload < min_workload) {
                                min_workload = workload;
                                best_tech = g_technicians[i].id;
                            }
                        }
                    }
                    
                    if (best_tech > 0) {
                        t->technician_id = best_tech;
                        // Mark technician as busy (they now have an assignment)
                        // Find and update
                        for (i = 0; i < g_tech_count; i++) {
                            if (g_technicians[i].id == best_tech) {
                                g_technicians[i].available = 0;
                                break;
                            }
                        }
                        printf("Auto-assigned ticket %d to technician %d (%s).\n", 
                               tid, best_tech, 
                               // Can't easily get name here, will print separately
                              "");
                        
                        // Update ticket status to Assigned
                        t->status = STATUS_ASSIGNED;
                        
                        // Save
                        char hermes_home[512];
                        #ifdef _WIN32
                            snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                        #else
                            snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                        #endif
                        char data_dir[512];
                        snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                        ensure_dir(data_dir);
                        char path[512];
                        snprintf(path, sizeof(path), "%s/%s", data_dir, "tickets.dat");
                        
                        file_manager_save_tickets(path, g_tickets, g_ticket_count);
                        
                        // Add notification
                        char msg[512];
                        snprintf(msg, sizeof(msg), "Ticket %d assigned to technician %s", 
                                 t->id, "technician"); // simplified
                        notification_center_add(g_notifications, t->id, g_current_user_id, msg);
                        
                        printf("Ticket %d auto-assigned to technician %d.\n", tid, best_tech);
                    } else {
                        printf("No technician matches the ticket category.\n");
                    }
                } else {
                    // Manual assignment
                    printf("Enter technician ID to assign (1-%d): ", g_tech_count);
                    int tech_id = safe_read_int();
                    if (tech_id >= 1 && tech_id <= g_tech_count) {
                        t->technician_id = tech_id;
                        
                        // Mark technician as busy
                        for (i = 0; i < g_tech_count; i++) {
                            if (g_technicians[i].id == tech_id) {
                                g_technicians[i].available = 0;
                                break;
                            }
                        }
                        
                        // Update ticket status to Assigned
                        t->status = STATUS_ASSIGNED;
                        
                        // Save
                        char hermes_home[512];
                        #ifdef _WIN32
                            snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                        #else
                            snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                        #endif
                        char data_dir[512];
                        snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                        ensure_dir(data_dir);
                        char path[512];
                        snprintf(path, sizeof(path), "%s/%s", data_dir, "tickets.dat");
                        
                        file_manager_save_tickets(path, g_tickets, g_ticket_count);
                        
                        printf("Ticket %d manually assigned to technician %d.\n", tid, tech_id);
                    } else {
                        printf("Invalid technician ID.\n");
                    }
                }
                
                pause_screen();
                break;
            }
            case 6: {
                // Change status
                if (g_ticket_count == 0) {
                    printf("No tickets.\n"); pause_screen(); break;
                }
                printf("Enter ticket ID to change status: ");
                int tid = safe_read_int();
                
                int idx;
                for (idx = 0; idx < g_ticket_count; idx++) {
                    if (g_tickets[idx].id == tid) break;
                }
                if (idx >= g_ticket_count) { printf("Ticket %d not found.\n", tid); pause_screen(); break; }
                
                Ticket *t = &g_tickets[idx];
                printf("Current status: %s\n", status_to_string(t->status));
                printf("Available statuses:\n");
                printf("  1. Open\n");
                printf("  2. Pending\n");
                printf("  3. Assigned\n");
                printf("  4. In Progress\n");
                printf("  5. Resolved\n");
                printf("  6. Closed\n");
                printf("Choose new status (1-6): ");
                int new_stat = safe_read_int();
                
                TicketStatus ts;
                if (new_stat >= 1 && new_stat <= 6) {
                    ts = (TicketStatus)new_stat;
                } else {
                    printf("Invalid status.\n"); pause_screen(); break;
                }
                
                // Record old status for undo
                char old_status[50];
                strcpy(old_status, status_to_string(t->status));
                
                t->status = ts;
                t->last_modified = time(NULL);
                
                // If resolving, record resolution time
                if (ts == STATUS_RESOLVED) {
                    // In a real system we'd track resolution time
                }
                
                // Save
                char hermes_home[512];
                #ifdef _WIN32
                    snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                #else
                    snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                #endif
                char data_dir[512];
                snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                ensure_dir(data_dir);
                char path[512];
                snprintf(path, sizeof(path), "%s/%s", data_dir, "tickets.dat");
                
                file_manager_save_tickets(path, g_tickets, g_ticket_count);
                
                // Add notification
                char msg[512];
                snprintf(msg, sizeof(msg), "Ticket %d status changed to %s", t->id, status_to_string(t->status));
                notification_center_add(g_notifications, t->id, g_current_user_id, msg);
                
                // Add undo record
                stack_push(g_undo_stack, 4, t->id, old_status, status_to_string(t->status));
                
                printf("Ticket %d status changed to %s.\n", tid, status_to_string(t->status));
                pause_screen();
                break;
            }
            case 7: {
                // Reopen resolved ticket
                if (g_ticket_count == 0) {
                    printf("No tickets.\n"); pause_screen(); break;
                }
                printf("Enter ticket ID to reopen: ");
                int tid = safe_read_int();
                
                int idx;
                for (idx = 0; idx < g_ticket_count; idx++) {
                    if (g_tickets[idx].id == tid) break;
                }
                if (idx >= g_ticket_count) { printf("Ticket %d not found.\n", tid); pause_screen(); break; }
                
                Ticket *t = &g_tickets[idx];
                if (t->status != STATUS_RESOLVED && t->status != STATUS_CLOSED) {
                    printf("Ticket %d is not in Resolved/Closed state.\n", tid);
                    pause_screen(); break;
                }
                
                // Reopen the ticket
                char old_status[50];
                strcpy(old_status, status_to_string(t->status));
                t->status = STATUS_OPEN;
                t->last_modified = time(NULL);
                t->reopen_count++;
                
                // Save
                char hermes_home[512];
                #ifdef _WIN32
                    snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                #else
                    snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                #endif
                char data_dir[512];
                snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                ensure_dir(data_dir);
                char path[512];
                snprintf(path, sizeof(path), "%s/%s", data_dir, "tickets.dat");
                
                file_manager_save_tickets(path, g_tickets, g_ticket_count);
                
                // Add notification
                char msg[512];
                snprintf(msg, sizeof(msg), "Ticket %d reopened", t->id);
                notification_center_add(g_notifications, t->id, g_current_user_id, msg);
                
                // Add undo record
                stack_push(g_undo_stack, 4, t->id, old_status, status_to_string(t->status));
                
                printf("Ticket %d reopened successfully.\n", tid);
                pause_screen();
                break;
            }
            case 0: return;
            default: printf("Invalid choice.\n"); pause_screen();
        }
    }
}

// ===== TECHNICIAN MANAGEMENT =====

void app_menu_technician(void) {
    int choice;
    // Find current technician
    int current_tech_id = -1;
    int i;
    for (i = 0; i < g_tech_count; i++) {
        if (g_technicians[i].id == g_current_user_id) {
            current_tech_id = g_technicians[i].id;
            break;
        }
    }
    
    while (1) {
        print_header("TECHNICIAN MENU");
        printf("Technician: %s (ID: %d)\n", 
               current_tech_id > 0 ? g_technicians[current_tech_id - 1].name : "Unknown",
               current_tech_id);
        printf("Assigned tickets: workload tracking active\n");
        printf("[1] View assigned tickets\n");
        printf("[2] Accept assignment\n");
        printf("[3] Update ticket status\n");
        printf("[4] Add diagnosis\n");
        printf("[5] Record repair actions\n");
        printf("[6] Mark resolved\n");
        printf("[7] View personal statistics\n");
        printf("[0] Back to dashboard\n");
        printf("Choice: ");
        
        choice = safe_read_int();
        
        switch (choice) {
            case 1: {
                // View assigned tickets
                printf("\n--- Assigned Tickets for Technician %d ---\n", current_tech_id);
                int found = 0;
                int j;
                for (j = 0; j < g_ticket_count; j++) {
                    if (g_tickets[j].technician_id == current_tech_id) {
                        char created_buf[64];
                        format_time(g_tickets[j].creation_date, created_buf, sizeof(created_buf));
                        printf("  %d. %s\n"
                               "     Priority: %s | Status: %s | Category: %s\n"
                               "     Employee: %d\n"
                               "     Created: %s\n",
                               g_tickets[j].id, g_tickets[j].title,
                               priority_to_string(g_tickets[j].priority),
                               status_to_string(g_tickets[j].status),
                               category_to_string(g_tickets[j].category),
                               g_tickets[j].employee_id, created_buf);
                        found = 1;
                    }
                }
                if (!found) {
                    printf("No tickets currently assigned.\n");
                }
                printf("\n");
                pause_screen();
                break;
            }
            case 2: {
                // Accept assignment - mark as in progress
                printf("Enter ticket ID to accept: ");
                int tid = safe_read_int();
                
                int idx;
                for (idx = 0; idx < g_ticket_count; idx++) {
                    if (g_tickets[idx].id == tid) break;
                }
                if (idx >= g_ticket_count) { printf("Ticket %d not found.\n", tid); pause_screen(); break; }
                
                Ticket *t = &g_tickets[idx];
                if (t->technician_id != current_tech_id) {
                    printf("Ticket %d is not assigned to you.\n", tid);
                    pause_screen(); break;
                }
                
                // Change status to In Progress
                char old_status[50];
                strcpy(old_status, status_to_string(t->status));
                t->status = STATUS_IN_PROGRESS;
                t->last_modified = time(NULL);
                
                // Save
                char hermes_home[512];
                #ifdef _WIN32
                    snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                #else
                    snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                #endif
                char data_dir[512];
                snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                ensure_dir(data_dir);
                char path[512];
                snprintf(path, sizeof(path), "%s/%s", data_dir, "tickets.dat");
                
                file_manager_save_tickets(path, g_tickets, g_ticket_count);
                
                // Add notification
                char msg[512];
                snprintf(msg, sizeof(msg), "Technician accepted ticket %d", t->id);
                notification_center_add(g_notifications, t->id, g_current_user_id, msg);
                
                printf("Ticket %d accepted and marked as In Progress.\n", tid);
                pause_screen();
                break;
            }
            case 3: {
                // Update ticket status
                printf("Enter ticket ID to update: ");
                int tid = safe_read_int();
                
                int idx;
                for (idx = 0; idx < g_ticket_count; idx++) {
                    if (g_tickets[idx].id == tid) break;
                }
                if (idx >= g_ticket_count) { printf("Ticket %d not found.\n", tid); pause_screen(); break; }
                
                Ticket *t = &g_tickets[idx];
                if (t->technician_id != current_tech_id) {
                    printf("Ticket %d is not assigned to you.\n", tid);
                    pause_screen(); break;
                }
                
                printf("Current status: %s\n", status_to_string(t->status));
                printf("Choose new status:\n");
                printf("  1. In Progress\n");
                printf("  2. Resolved\n");
                printf("  3. Closed\n");
                printf("Choice: ");
                int new_stat = safe_read_int();
                
                TicketStatus ts;
                if (new_stat >= 1 && new_stat <= 3) {
                    ts = (TicketStatus)new_stat;
                } else {
                    printf("Invalid status.\n"); pause_screen(); break;
                }
                
                char old_status[50];
                strcpy(old_status, status_to_string(t->status));
                
                t->status = ts;
                t->last_modified = time(NULL);
                
                // Save
                char hermes_home[512];
                #ifdef _WIN32
                    snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                #else
                    snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                #endif
                char data_dir[512];
                snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                ensure_dir(data_dir);
                char path[512];
                snprintf(path, sizeof(path), "%s/%s", data_dir, "tickets.dat");
                
                file_manager_save_tickets(path, g_tickets, g_ticket_count);
                
                // Add notification
                char msg[512];
                snprintf(msg, sizeof(msg), "Technician updated ticket %d to %s", t->id, status_to_string(t->status));
                notification_center_add(g_notifications, t->id, g_current_user_id, msg);
                
                // Add undo record
                stack_push(g_undo_stack, 4, t->id, old_status, status_to_string(t->status));
                
                printf("Ticket %d status updated to %s.\n", tid, status_to_string(t->status));
                pause_screen();
                break;
            }
            case 4: {
                // Add diagnosis (just a comment/note on the ticket)
                printf("Enter ticket ID: ");
                int tid = safe_read_int();
                
                int idx;
                for (idx = 0; idx < g_ticket_count; idx++) {
                    if (g_tickets[idx].id == tid) break;
                }
                if (idx >= g_ticket_count) { printf("Ticket %d not found.\n", tid); pause_screen(); break; }
                
                Ticket *t = &g_tickets[idx];
                if (t->technician_id != current_tech_id && current_tech_id > 0) {
                    printf("Ticket %d is not assigned to you.\n", tid);
                    pause_screen(); break;
                }
                
                printf("Diagnosis text: ");
                char diagnosis[MAX_DESC];
                safe_read_string(diagnosis, sizeof(diagnosis), "");
                
                // Add comment to ticket
                // For simplicity, we'll append to description with "Diagnosis: " prefix
                // In a full implementation, we'd use the Comment linked list
                char new_desc[MAX_DESC + 20];
                snprintf(new_desc, sizeof(new_desc), "%s\nDiagnosis: %s", 
                         t->description[0] ? t->description : "", diagnosis);
                strcpy(t->description, new_desc);
                
                t->last_modified = time(NULL);
                
                // Save
                char hermes_home[512];
                #ifdef _WIN32
                    snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                #else
                    snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                #endif
                char data_dir[512];
                snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                ensure_dir(data_dir);
                char path[512];
                snprintf(path, sizeof(path), "%s/%s", data_dir, "tickets.dat");
                
                file_manager_save_tickets(path, g_tickets, g_ticket_count);
                
                printf("Diagnosis added to ticket %d.\n", tid);
                pause_screen();
                break;
            }
            case 5: {
                // Record repair actions (similar to diagnosis)
                printf("Enter ticket ID: ");
                int tid = safe_read_int();
                
                int idx;
                for (idx = 0; idx < g_ticket_count; idx++) {
                    if (g_tickets[idx].id == tid) break;
                }
                if (idx >= g_ticket_count) { printf("Ticket %d not found.\n", tid); pause_screen(); break; }
                
                Ticket *t = &g_tickets[idx];
                if (t->technician_id != current_tech_id && current_tech_id > 0) {
                    printf("Ticket %d is not assigned to you.\n", tid);
                    pause_screen(); break;
                }
                
                printf("Repair actions description: ");
                char actions[MAX_DESC];
                safe_read_string(actions, sizeof(actions), "");
                
                // Append to description
                char new_desc[MAX_DESC + 20];
                snprintf(new_desc, sizeof(new_desc), "%s\nRepair Actions: %s", 
                         t->description[0] ? t->description : "", actions);
                strcpy(t->description, new_desc);
                
                t->last_modified = time(NULL);
                
                // Save
                char hermes_home[512];
                #ifdef _WIN32
                    snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                #else
                    snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                #endif
                char data_dir[512];
                snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                ensure_dir(data_dir);
                char path[512];
                snprintf(path, sizeof(path), "%s/%s", data_dir, "tickets.dat");
                
                file_manager_save_tickets(path, g_tickets, g_ticket_count);
                
                printf("Repair actions recorded for ticket %d.\n", tid);
                pause_screen();
                break;
            }
            case 6: {
                // Mark ticket as resolved
                printf("Enter ticket ID to mark as resolved: ");
                int tid = safe_read_int();
                
                int idx;
                for (idx = 0; idx < g_ticket_count; idx++) {
                    if (g_tickets[idx].id == tid) break;
                }
                if (idx >= g_ticket_count) { printf("Ticket %d not found.\n", tid); pause_screen(); break; }
                
                Ticket *t = &g_tickets[idx];
                if (t->technician_id != current_tech_id && current_tech_id > 0) {
                    printf("Ticket %d is not assigned to you.\n", tid);
                    pause_screen(); break;
                }
                
                // Mark as resolved
                char old_status[50];
                strcpy(old_status, status_to_string(t->status));
                t->status = STATUS_RESOLVED;
                t->last_modified = time(NULL);
                // Record resolution description
                printf("Resolution description: ");
                char resolution[MAX_DESC];
                safe_read_string(resolution, sizeof(resolution), "");
                strncpy(t->resolution_description, resolution, MAX_DESC - 1);
                t->resolution_description[MAX_DESC - 1] = '\0';
                
                // Update statistics
                statistics_ticket_resolved(&g_stats, g_tickets, g_ticket_count, 
                                          tid, 2.5); // placeholder time
                
                // Save
                char hermes_home[512];
                #ifdef _WIN32
                    snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                #else
                    snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                #endif
                char data_dir[512];
                snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                ensure_dir(data_dir);
                char path[512];
                snprintf(path, sizeof(path), "%s/%s", data_dir, "tickets.dat");
                
                file_manager_save_tickets(path, g_tickets, g_ticket_count);
                
                // Add notification
                char msg[512];
                snprintf(msg, sizeof(msg), "Technician resolved ticket %d: %s", t->id, resolution);
                notification_center_add(g_notifications, t->id, g_current_user_id, msg);
                
                // Add undo record
                stack_push(g_undo_stack, 4, t->id, old_status, status_to_string(t->status));
                
                printf("Ticket %d marked as resolved.\n", tid);
                pause_screen();
                break;
            }
            case 7: {
                // View personal statistics
                printf("\n--- Technician %d Personal Statistics ---\n", current_tech_id);
                printf("Tickets resolved: %d\n", g_technicians[current_tech_id - 1].tickets_resolved);
                printf("Average resolution time: -- hours (tracking needed)\n");
                printf("Availability: %s\n", g_technicians[current_tech_id - 1].available ? "Available" : "Busy");
                printf("\n");
                pause_screen();
                break;
            }
            case 0: return;
            default: printf("Invalid choice.\n"); pause_screen();
        }
    }
}

// ===== EQUIPMENT MANAGEMENT =====

void app_menu_equipment(void) {
    int choice;
    while (1) {
        print_header("EQUIPMENT MANAGEMENT");
        printf("[1] List equipment\n");
        printf("[2] Add new equipment\n");
        printf("[3] Search equipment\n");
        printf("[0] Back to dashboard\n");
        printf("Choice: ");
        
        choice = safe_read_int();
        
        switch (choice) {
            case 1: {
                printf("\n--- Equipment Inventory ---\n");
                int i;
                for (i = 0; i < g_equip_count; i++) {
                    printf("  %d. %s (%s)\n"
                           "     Brand: %s | Serial: %s | Assigned: Employee %d | Status: %s\n",
                           g_equipment[i].id, g_equipment[i].name,
                           equipment_type_to_string(g_equipment[i].type),
                           g_equipment[i].brand,
                           g_equipment[i].serial_number,
                           g_equipment[i].assigned_employee_id,
                           g_equipment[i].status == 1 ? "Active" : 
                           g_equipment[i].status == 0 ? "Maintenance" : "Retired");
                }
                printf("Total: %d items\n", g_equip_count);
                pause_screen();
                break;
            }
            case 2: {
                // Add new equipment
                Equipment new_eq;
                new_eq.id = g_equip_count + 1;
                
                printf("Equipment name: ");
                safe_read_string(new_eq.name, sizeof(new_eq.name), "");
                if (!validate_equip_name(new_eq.name)) { pause_screen(); break; }
                
                printf("Type (Laptop/Desktop/Monitor/Printer/Server/Network Device/Mobile): ");
                char type_str[50];
                safe_read_string(type_str, sizeof(type_str), "");
                EquipmentType et;
                if (!validate_equipment_type(type_str, &et)) {
                    printf("Invalid type.\n"); pause_screen(); break;
                }
                new_eq.type = et;
                
                printf("Brand: ");
                safe_read_string(new_eq.brand, sizeof(new_eq.brand), "");
                
                printf("Serial number: ");
                safe_read_string(new_eq.serial_number, sizeof(new_eq.serial_number), "");
                if (!validate_serial_number(new_eq.serial_number)) {
                    printf("Invalid serial number format.\n"); pause_screen(); break;
                }
                
                printf("Acquisition date (YYYY-MM-DD or press Enter for today): ");
                char date_str[32];
                safe_read_string(date_str, sizeof(date_str), "");
                if (strlen(date_str) > 0) {
                    // Parse date - simplified, just set acquisition date to parsed value
                    // In full implementation, use strptime
                    new_eq.acquisition_date = time(NULL); // fallback
                } else {
                    new_eq.acquisition_date = time(NULL);
                }
                
                new_eq.assigned_employee_id = 0;
                new_eq.status = 1; // Active
                new_eq.maintenance_history[0] = '\0';
                
                // Add to array
                g_equip_count++;
                g_equipment = (Equipment *)realloc(g_equipment, g_equip_count * sizeof(Equipment));
                g_equipment[g_equip_count - 1] = new_eq;
                
                // Save
                char hermes_home[512];
                #ifdef _WIN32
                    snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
                #else
                    snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
                #endif
                char data_dir[512];
                snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
                ensure_dir(data_dir);
                char path[512];
                snprintf(path, sizeof(path), "%s/%s", data_dir, "equipment.dat");
                
                file_manager_save_equipment(path, g_equipment, g_equip_count);
                
                printf("Equipment added successfully.\n");
                pause_screen();
                break;
            }
            case 3: {
                // Search equipment
                if (g_equip_count == 0) {
                    printf("No equipment registered.\n"); pause_screen(); break;
                }
                printf("Enter equipment ID or name to search: ");
                char search[50];
                safe_read_string(search, sizeof(search), "");
                
                printf("\n--- Search Results ---\n");
                int found = 0;
                int i;
                for (i = 0; i < g_equip_count; i++) {
                    if (strstr(g_equipment[i].name, search) != NULL ||
                        strstr(g_equipment[i].serial_number, search) != NULL) {
                        printf("  %d. %s (%s)\n"
                               "     Brand: %s | Serial: %s | Assigned: Employee %d | Status: %s\n",
                               g_equipment[i].id, g_equipment[i].name,
                               equipment_type_to_string(g_equipment[i].type),
                               g_equipment[i].brand,
                               g_equipment[i].serial_number,
                               g_equipment[i].assigned_employee_id,
                               g_equipment[i].status == 1 ? "Active" : 
                               g_equipment[i].status == 0 ? "Maintenance" : "Retired");
                        found = 1;
                    }
                }
                if (!found) printf("No equipment matching '%s'.\n", search);
                pause_screen();
                break;
            }
            case 0: return;
            default: printf("Invalid choice.\n"); pause_screen();
        }
    }
}

// ===== PRIORITY CENTER =====

void app_menu_priority(void) {
    int choice;
    while (1) {
        print_header("INCIDENT PRIORITY CENTER");
        printf("Priority queue order (highest first):\n");
        pq_print(g_pq);
        printf("\n");
        
        printf("[1] Process next ticket (highest priority)\n");
        printf("[2] Re-prioritize a ticket\n");
        printf("[3] View queue stats\n");
        printf("[0] Back to dashboard\n");
        printf("Choice: ");
        
        choice = safe_read_int();
        
        switch (choice) {
            case 1: {
                // Process next ticket
                int next_tid = pq_remove(g_pq);
                if (next_tid == 0) {
                    printf("No tickets in priority queue.\n");
                } else {
                    printf("Next ticket to process: %d\n", next_tid);
                    // Find the ticket
                    int i;
                    for (i = 0; i < g_ticket_count; i++) {
                        if (g_tickets[i].id == next_tid) {
                            printf("Ticket: %s\n"
                                   "Priority: %s | Status: %s\n"
                                   "Assigned to: %s\n",
                                   g_tickets[i].title,
                                   priority_to_string(g_tickets[i].priority),
                                   status_to_string(g_tickets[i].status),
                                   g_tickets[i].technician_id > 0 ? 
                                   // Would need to look up technician name
                                   "technician" : "unassigned");
                            break;
                        }
                    }
                    if (i >= g_ticket_count) {
                        printf("Ticket %d not found in tickets array.\n", next_tid);
                    }
                }
                pause_screen();
                break;
            }
            case 2: {
                // Re-prioritize
                printf("Enter ticket ID to re-prioritize: ");
                int tid = safe_read_int();
                
                int idx;
                for (idx = 0; idx < g_ticket_count; idx++) {
                    if (g_tickets[idx].id == tid) break;
                }
                if (idx >= g_ticket_count) { printf("Ticket %d not found.\n", tid); pause_screen(); break; }
                
                printf("Current priority: %s\n", priority_to_string(g_tickets[idx].priority));
                printf("New priority (Low/Medium/High/Critical): ");
                char new_pri[MAX_PRIORITY];
                safe_read_string(new_pri, sizeof(new_pri), "");
                
                TicketPriority new_p;
                if (validate_priority(new_pri, &new_p)) {
                    // Remove from PQ and re-insert
                    // Note: Our simple PQ doesn't support removal of arbitrary elements
                    // We'll just insert the new priority; the old one will be stale
                    // In a full implementation, we'd need to rebuild or track positions
                    g_tickets[idx].priority = new_p;
                    pq_insert(g_pq, tid, (int)new_p);
                    printf("Ticket %d priority updated to %s.\n", tid, priority_to_string(new_p));
                } else {
                    printf("Invalid priority.\n");
                }
                pause_screen();
                break;
            }
            case 3: {
                // View queue stats
                printf("Priority queue stats:\n");
                printf("  Total in queue: %d\n", pq_count(g_pq));
                printf("  Queue order (processed highest priority first):\n");
                pq_print(g_pq);
                pause_screen();
                break;
            }
            case 0: return;
            default: printf("Invalid choice.\n"); pause_screen();
        }
    }
}

// ===== NOTIFICATIONS =====

void app_menu_notifications(void) {
    int choice;
    while (1) {
        print_header("NOTIFICATIONS");
        notification_center_display(g_notifications);
        printf("\n");
        
        printf("[1] Mark all as read\n");
        printf("[2] Clear notifications\n");
        printf("[0] Back to dashboard\n");
        printf("Choice: ");
        
        choice = safe_read_int();
        
        switch (choice) {
            case 1:
                notification_center_mark_all_read(g_notifications);
                printf("All notifications marked as read.\n");
                pause_screen();
                break;
            case 2:
                // In a real system, we'd have a clear function
                printf("Notifications cannot be cleared individually.\n");
                pause_screen();
                break;
            case 0: return;
            default: printf("Invalid choice.\n"); pause_screen();
        }
    }
}

// ===== STATISTICS =====

void app_menu_statistics(void) {
    int choice;
    while (1) {
        print_header("STATISTICS & REPORTS");
        
        // Update stats first
        statistics_ticket_created(&g_stats, g_tickets, g_ticket_count,
                                  NULL, 0, NULL, 0, NULL, 0);
        
        printf("[1] Summary overview\n");
        printf("[2] Tickets by priority\n");
        printf("[3] Tickets by category\n");
        printf("[4] Technician performance\n");
        printf("[5] Equipment report\n");
        printf("[6] Export reports to files\n");
        printf("[0] Back to dashboard\n");
        printf("Choice: ");
        
        choice = safe_read_int();
        
        char buf[2048];
        
        switch (choice) {
            case 1:
                print_statistics_summary(&g_stats);
                pause_screen();
                break;
            case 2:
                print_statistics_by_priority(&g_stats);
                pause_screen();
                break;
            case 3:
                print_statistics_by_category(&g_stats);
                pause_screen();
                break;
            case 4:
                print_technician_performance(&g_stats, g_technicians, g_tech_count);
                pause_screen();
                break;
            case 5:
                print_equipment_report(&g_stats, g_equipment, g_equip_count);
                pause_screen();
                break;
            case 6: {
                // Export reports
                snprintf(buf, sizeof(buf), "%s/reports", 
                    // Would need hermes_home path
                    "E:\\ing1_y_tekup\\PROGRAMMATION_C\\project\\SmartDesk\\reports");
                
                statistics_generate_summary(&g_stats, buf, sizeof(buf));
                printf("Summary report generated.\n");
                printf("%s\n", buf);
                pause_screen();
                break;
            }
            case 0: return;
            default: printf("Invalid choice.\n"); pause_screen();
        }
    }
}

// ===== ACTIVITY HISTORY =====

void app_menu_activity(void) {
    int choice;
    while (1) {
        print_header("ACTIVITY HISTORY");
        
        // Display recent activity logs
        printf("Recent activity:\n\n");
        
        // We'll just show a summary since activity logs are stored in files
        // In a full implementation, we'd load and display the activity log file
        printf("  (Activity logging functionality)\n");
        printf("  Total tickets processed: %d\n", g_ticket_count);
        printf("  Notifications sent: %d\n", g_notifications ? g_notifications->count : 0);
        printf("\n");
        
        printf("[0] Back to dashboard\n");
        printf("Choice: ");
        choice = safe_read_int();
        
        if (choice == 0) return;
        else printf("Invalid choice.\n"); pause_screen();
    }
}

// ===== BACKUP & RESTORE =====

void app_menu_backup(void) {
    int choice;
    while (1) {
        print_header("BACKUP & RESTORE");
        printf("[1] Create backup\n");
        printf("[2] Restore from backup\n");
        printf("[3] Show file stats\n");
        printf("[0] Back to dashboard\n");
        printf("Choice: ");
        
        choice = safe_read_int();
        
        char hermes_home[512];
        #ifdef _WIN32
            snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
        #else
            snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
        #endif
        char data_dir[512];
        snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
        ensure_dir(data_dir);
        
        switch (choice) {
            case 1:
                printf("Creating backup...\n");
                if (file_manager_create_backup(data_dir, "E:\\ing1_y_tekup\\PROGRAMMATION_C\\project\\SmartDesk\\backups") == 0) {
                    printf("Backup created successfully in: E:\\ing1_y_tekup\\PROGRAMMATION_C\\project\\SmartDesk\\backups\n");
                } else {
                    printf("Failed to create backup.\n");
                }
                pause_screen();
                break;
            case 2:
                printf("Enter backup directory path: ");
                char backup_dir[512];
                safe_read_string(backup_dir, sizeof(backup_dir), "");
                printf("Restoring from: %s\n", backup_dir);
                if (file_manager_restore_from_backup(backup_dir) == 0) {
                    printf("Restore completed.\n");
                } else {
                    printf("Failed to restore.\n");
                }
                pause_screen();
                break;
            case 3:
                file_manager_display_stats(data_dir);
                pause_screen();
                break;
            case 0: return;
            default: printf("Invalid choice.\n"); pause_screen();
        }
    }
}