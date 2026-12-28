#ifndef NOTIFICATIONS_H
#define NOTIFICATIONS_H

#include "utils.h"

// Notification structure
//
// Notification center
typedef struct NotificationCenter {
    Notification *head;
    int count;
} NotificationCenter;

// Create empty notification center
NotificationCenter *notification_center_create(void);

// Add a new notification
void notification_center_add(NotificationCenter *nc, int ticket_id, int user_id, const char *message);

// Get all unread notifications
Notification *notification_center_get_unread(NotificationCenter *nc, int *count);

// Mark notification as read
void notification_center_mark_read(NotificationCenter *nc, int notification_id);

// Mark all notifications as read
void notification_center_mark_all_read(NotificationCenter *nc);

// Get notification by ID
Notification *notification_center_get_by_id(NotificationCenter *nc, int id);

// Get count of unread notifications
int notification_center_unread_count(NotificationCenter *nc);

// Display all notifications
void notification_center_display(NotificationCenter *nc);

// Count notifications by type
int notification_center_count_by_type(NotificationCenter *nc, int ticket_id);

// Destroy notification center and free memory
void notification_center_destroy(NotificationCenter *nc);

#endif // NOTIFICATIONS_H