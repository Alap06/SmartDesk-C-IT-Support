#include "notifications.h"

// Create empty notification center
NotificationCenter *notification_center_create(void) {
    NotificationCenter *nc = (NotificationCenter *)malloc(sizeof(NotificationCenter));
    if (!nc) {
        fprintf(stderr, "Memory allocation failed for notification center\n");
        exit(EXIT_FAILURE);
    }
    nc->head = NULL;
    nc->count = 0;
    return nc;
}

// Add a new notification
void notification_center_add(NotificationCenter *nc, int ticket_id, int user_id, const char *message) {
    Notification *new_notif = (Notification *)malloc(sizeof(Notification));
    if (!new_notif) {
        fprintf(stderr, "Memory allocation failed for notification\n");
        exit(EXIT_FAILURE);
    }
    new_notif->id = nc->count + 1;
    new_notif->ticket_id = ticket_id;
    new_notif->user_id = user_id;
    safe_strcpy(new_notif->message, message, MAX_DESC);
    new_notif->timestamp = time(NULL);
    new_notif->read = 0;
    new_notif->next = NULL;
    
    if (nc->head == NULL) {
        nc->head = new_notif;
    } else {
        Notification *current = nc->head;
        while (current->next) {
            current = current->next;
        }
        current->next = new_notif;
    }
    nc->count++;
}

// Get all unread notifications
Notification *notification_center_get_unread(NotificationCenter *nc, int *count) {
    Notification *result = NULL;
    Notification *tail = NULL;
    *count = 0;
    
    Notification *current = nc->head;
    while (current) {
        if (current->read == 0) {
            Notification *new_node = (Notification *)malloc(sizeof(Notification));
            if (!new_node) {
                fprintf(stderr, "Memory allocation failed\n");
                exit(EXIT_FAILURE);
            }
            new_node->id = current->id;
            new_node->ticket_id = current->ticket_id;
            new_node->user_id = current->user_id;
            safe_strcpy(new_node->message, current->message, MAX_DESC);
            new_node->timestamp = current->timestamp;
            new_node->read = 0; // Keep unread
            new_node->next = NULL;
            
            if (result == NULL) {
                result = new_node;
                tail = new_node;
            } else {
                tail->next = new_node;
                tail = new_node;
            }
            (*count)++;
        }
        current = current->next;
    }
    return result;
}

// Mark notification as read
void notification_center_mark_read(NotificationCenter *nc, int notification_id) {
    Notification *current = nc->head;
    while (current) {
        if (current->id == notification_id) {
            current->read = 1;
            return;
        }
        current = current->next;
    }
}

// Mark all notifications as read
void notification_center_mark_all_read(NotificationCenter *nc) {
    Notification *current = nc->head;
    while (current) {
        current->read = 1;
        current = current->next;
    }
}

// Get notification by ID
Notification *notification_center_get_by_id(NotificationCenter *nc, int id) {
    Notification *current = nc->head;
    while (current) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Get count of unread notifications
int notification_center_unread_count(NotificationCenter *nc) {
    int count = 0;
    Notification *current = nc->head;
    while (current) {
        if (current->read == 0) {
            count++;
        }
        current = current->next;
    }
    return count;
}

// Display all notifications
void notification_center_display(NotificationCenter *nc) {
    int count;
    Notification *unread = notification_center_get_unread(nc, &count);
    
    if (nc->count == 0) {
        printf("No notifications.\n");
        return;
    }
    
    printf("=== Notifications (%d total, %d unread) ===\n", nc->count, count);
    Notification *current = nc->head;
    while (current) {
        char time_buf[64];
        format_time(current->timestamp, time_buf, sizeof(time_buf));
        printf("  [%s] %s\n", time_buf, current->message);
        if (current->read == 0) {
            printf("      * UNREAD *\n");
        }
        current = current->next;
    }
    
    // Free the temporary unread list
    current = unread;
    while (current) {
        Notification *temp = current;
        current = current->next;
        free(temp);
    }
}

// Count notifications by type (based on ticket association)
int notification_center_count_by_type(NotificationCenter *nc, int ticket_id) {
    int count = 0;
    Notification *current = nc->head;
    while (current) {
        if (current->ticket_id == ticket_id) {
            count++;
        }
        current = current->next;
    }
    return count;
}

// Destroy notification center and free memory
void notification_center_destroy(NotificationCenter *nc) {
    Notification *current = nc->head;
    while (current) {
        Notification *temp = current;
        current = current->next;
        free(temp);
    }
    free(nc);
}