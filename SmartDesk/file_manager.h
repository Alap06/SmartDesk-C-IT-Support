#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "utils.h"

// File paths (profile-aware)
#define DEFAULT_USERS_FILE "users.dat"
#define DEFAULT_TICKETS_FILE "tickets.dat"
#define DEFAULT_TECHNICIANS_FILE "technicians.dat"
#define DEFAULT_EQUIPMENT_FILE "equipment.dat"
#define DEFAULT_ACTIVITY_LOG "activity_logs.dat"
#define DEFAULT_NOTIFICATIONS_FILE "notifications.dat"

// User file operations
int file_manager_save_users(const char *filename, User *users, int count);
int file_manager_load_users(const char *filename, User **users);
int file_manager_save_tickets(const char *filename, Ticket *tickets, int count);
int file_manager_load_tickets(const char *filename, Ticket **tickets);
int file_manager_save_technicians(const char *filename, Technician *techs, int count);
int file_manager_load_technicians(const char *filename, Technician **techs);
int file_manager_save_equipment(const char *filename, Equipment *equip, int count);
int file_manager_load_equipment(const char *filename, Equipment **equip);
int file_manager_save_activity_log(const char *filename, ActivityLog *logs, int count);
int file_manager_load_activity_log(const char *filename, ActivityLog **logs);
int file_manager_save_notifications(const char *filename, Notification *notifs, int count);
int file_manager_load_notifications(const char *filename, Notification **notifs);

// Backup operations
int file_manager_create_backup(const char *source_dir, const char *backup_dir);
int file_manager_restore_from_backup(const char *backup_dir);

// Save individual records
int file_manager_save_user(const char *filename, User *user);
int file_manager_save_ticket(const char *filename, Ticket *ticket, int append);
int file_manager_save_technician(const char *filename, Technician *tech, int append);
int file_manager_save_equipment_record(const char *filename, Equipment *eq, int append);
int file_manager_save_activity_record(const char *filename, ActivityLog *log, int append);
int file_manager_save_notification_record(const char *filename, Notification *notif, int append);

// Load individual records
int file_manager_load_user(const char *filename, User *user);
int file_manager_load_ticket(const char *filename, Ticket *ticket);
int file_manager_load_technician(const char *filename, Technician *tech);
int file_manager_load_equipment_record(const char *filename, Equipment *eq);
int file_manager_load_activity_record(const char *filename, ActivityLog *log);
int file_manager_load_notification_record(const char *filename, Notification *notif);

// Display file stats
void file_manager_display_stats(const char *data_dir);

#endif // FILE_MANAGER_H