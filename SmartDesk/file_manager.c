#include "file_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <direct.h>

// Ensure directory exists
int ensure_dir(const char *path) {
    struct stat st;
    if (stat(path, &st) != 0) {
        // Directory doesn't exist, try to create it
        if (_mkdir(path) != 0) {
            return -1; // Failed to create directory
        }
    }
    return 0;
}

// Save users to file
int file_manager_save_users(const char *filename, User *users, int count) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Cannot open file for writing: %s\n", filename);
        return -1;
    }
    
    // Write count first
    fwrite(&count, sizeof(int), 1, f);
    
    // Write each user
    int i;
    for (i = 0; i < count; i++) {
        fwrite(&users[i], sizeof(User), 1, f);
    }
    
    fclose(f);
    return count;
}

// Load users from file
int file_manager_load_users(const char *filename, User **users) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        // File doesn't exist - return empty
        *users = NULL;
        return 0;
    }
    
    int count;
    fread(&count, sizeof(int), 1, f);
    
    *users = (User *)malloc(count * sizeof(User));
    if (!*users) {
        fclose(f);
        return -1;
    }
    
    int i;
    for (i = 0; i < count; i++) {
        fread(&(*users)[i], sizeof(User), 1, f);
    }
    
    fclose(f);
    return count;
}

// Save tickets to file
int file_manager_save_tickets(const char *filename, Ticket *tickets, int count) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Cannot open file for writing: %s\n", filename);
        return -1;
    }
    
    fwrite(&count, sizeof(int), 1, f);
    
    int i;
    for (i = 0; i < count; i++) {
        fwrite(&tickets[i], sizeof(Ticket), 1, f);
    }
    
    fclose(f);
    return count;
}

// Load tickets from file
int file_manager_load_tickets(const char *filename, Ticket **tickets) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        *tickets = NULL;
        return 0;
    }
    
    int count;
    fread(&count, sizeof(int), 1, f);
    
    *tickets = (Ticket *)malloc(count * sizeof(Ticket));
    if (!*tickets) {
        fclose(f);
        return -1;
    }
    
    int i;
    for (i = 0; i < count; i++) {
        fread(&(*tickets)[i], sizeof(Ticket), 1, f);
    }
    
    fclose(f);
    return count;
}

// Save technicians to file
int file_manager_save_technicians(const char *filename, Technician *techs, int count) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Cannot open file for writing: %s\n", filename);
        return -1;
    }
    
    fwrite(&count, sizeof(int), 1, f);
    
    int i;
    for (i = 0; i < count; i++) {
        fwrite(&techs[i], sizeof(Technician), 1, f);
    }
    
    fclose(f);
    return count;
}

// Load technicians from file
int file_manager_load_technicians(const char *filename, Technician **techs) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        *techs = NULL;
        return 0;
    }
    
    int count;
    fread(&count, sizeof(int), 1, f);
    
    *techs = (Technician *)malloc(count * sizeof(Technician));
    if (!*techs) {
        fclose(f);
        return -1;
    }
    
    int i;
    for (i = 0; i < count; i++) {
        fread(&(*techs)[i], sizeof(Technician), 1, f);
    }
    
    fclose(f);
    return count;
}

// Save equipment to file
int file_manager_save_equipment(const char *filename, Equipment *equip, int count) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Cannot open file for writing: %s\n", filename);
        return -1;
    }
    
    fwrite(&count, sizeof(int), 1, f);
    
    int i;
    for (i = 0; i < count; i++) {
        fwrite(&equip[i], sizeof(Equipment), 1, f);
    }
    
    fclose(f);
    return count;
}

// Load equipment from file
int file_manager_load_equipment(const char *filename, Equipment **equip) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        *equip = NULL;
        return 0;
    }
    
    int count;
    fread(&count, sizeof(int), 1, f);
    
    *equip = (Equipment *)malloc(count * sizeof(Equipment));
    if (!*equip) {
        fclose(f);
        return -1;
    }
    
    int i;
    for (i = 0; i < count; i++) {
        fread(&(*equip)[i], sizeof(Equipment), 1, f);
    }
    
    fclose(f);
    return count;
}

// Save activity log to file
int file_manager_save_activity_log(const char *filename, ActivityLog *logs, int count) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Cannot open file for writing: %s\n", filename);
        return -1;
    }
    
    fwrite(&count, sizeof(int), 1, f);
    
    int i;
    for (i = 0; i < count; i++) {
        fwrite(&logs[i], sizeof(ActivityLog), 1, f);
    }
    
    fclose(f);
    return count;
}

// Load activity log from file
int file_manager_load_activity_log(const char *filename, ActivityLog **logs) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        *logs = NULL;
        return 0;
    }
    
    int count;
    fread(&count, sizeof(int), 1, f);
    
    *logs = (ActivityLog *)malloc(count * sizeof(ActivityLog));
    if (!*logs) {
        fclose(f);
        return -1;
    }
    
    int i;
    for (i = 0; i < count; i++) {
        fread(&(*logs)[i], sizeof(ActivityLog), 1, f);
    }
    
    fclose(f);
    return count;
}

// Save notifications to file
int file_manager_save_notifications(const char *filename, Notification *notifs, int count) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Cannot open file for writing: %s\n", filename);
        return -1;
    }
    
    fwrite(&count, sizeof(int), 1, f);
    
    int i;
    for (i = 0; i < count; i++) {
        fwrite(&notifs[i], sizeof(Notification), 1, f);
    }
    
    fclose(f);
    return count;
}

// Load notifications from file
int file_manager_load_notifications(const char *filename, Notification **notifs) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        *notifs = NULL;
        return 0;
    }
    
    int count;
    fread(&count, sizeof(int), 1, f);
    
    *notifs = (Notification *)malloc(count * sizeof(Notification));
    if (!*notifs) {
        fclose(f);
        return -1;
    }
    
    int i;
    for (i = 0; i < count; i++) {
        fread(&(*notifs)[i], sizeof(Notification), 1, f);
    }
    
    fclose(f);
    return count;
}

// Create backup of data files
int file_manager_create_backup(const char *source_dir, const char *backup_dir) {
    // Ensure backup directory exists
    if (ensure_dir(backup_dir) != 0) {
        fprintf(stderr, "Cannot create backup directory: %s\n", backup_dir);
        return -1;
    }
    
    // Files to backup
    const char *files[] = {
        "users.dat",
        "tickets.dat",
        "technicians.dat",
        "equipment.dat",
        "activity_logs.dat",
        "notifications.dat"
    };
    
    int i;
    for (i = 0; i < 6; i++) {
        char source_path[512];
        char backup_path[512];
        
        snprintf(source_path, sizeof(source_path), "%s/%s", source_dir, files[i]);
        snprintf(backup_path, sizeof(backup_path), "%s/%s", backup_dir, files[i]);
        
        FILE *src = fopen(source_path, "rb");
        if (!src) {
            continue; // File doesn't exist, skip
        }
        
        FILE *dst = fopen(backup_path, "wb");
        if (!dst) {
            fclose(src);
            continue;
        }
        
        // Copy file content
        char buffer[4096];
        size_t bytes;
        while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0) {
            fwrite(buffer, 1, bytes, dst);
        }
        
        fclose(src);
        fclose(dst);
    }
    
    return 0;
}

// Restore from backup
int file_manager_restore_from_backup(const char *backup_dir) {
    // Files to restore
    const char *files[] = {
        "users.dat",
        "tickets.dat",
        "technicians.dat",
        "equipment.dat",
        "activity_logs.dat",
        "notifications.dat"
    };
    
    int i;
    for (i = 0; i < 6; i++) {
        char backup_path[512];
        char dest_path[512];
        
        snprintf(backup_path, sizeof(backup_path), "%s/%s", backup_dir, files[i]);
        snprintf(dest_path, sizeof(dest_path), "%s/%s", ".", files[i]);
        
        // Check if backup exists
        FILE *bk = fopen(backup_path, "rb");
        if (!bk) {
            continue; // No backup, skip
        }
        fclose(bk);
        
        // Copy backup to destination
        FILE *src = fopen(backup_path, "rb");
        FILE *dst = fopen(dest_path, "wb");
        
        if (!src || !dst) {
            if (src) fclose(src);
            if (dst) fclose(dst);
            continue;
        }
        
        char buffer[4096];
        size_t bytes;
        while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0) {
            fwrite(buffer, 1, bytes, dst);
        }
        
        fclose(src);
        fclose(dst);
    }
    
    return 0;
}

// Save individual user record
int file_manager_save_user(const char *filename, User *user) {
    FILE *f = fopen(filename, "ab");
    if (!f) return -1;
    fwrite(user, sizeof(User), 1, f);
    fclose(f);
    return 0;
}

// Save individual ticket record (append)
int file_manager_save_ticket(const char *filename, Ticket *ticket, int append) {
    FILE *f = fopen(filename, append ? "ab" : "wb");
    if (!f) return -1;
    fwrite(ticket, sizeof(Ticket), 1, f);
    fclose(f);
    return 0;
}

// Save individual technician record (append)
int file_manager_save_technician(const char *filename, Technician *tech, int append) {
    FILE *f = fopen(filename, append ? "ab" : "wb");
    if (!f) return -1;
    fwrite(tech, sizeof(Technician), 1, f);
    fclose(f);
    return 0;
}

// Save individual equipment record (append)
int file_manager_save_equipment_record(const char *filename, Equipment *eq, int append) {
    FILE *f = fopen(filename, append ? "ab" : "wb");
    if (!f) return -1;
    fwrite(eq, sizeof(Equipment), 1, f);
    fclose(f);
    return 0;
}

// Save individual activity record (append)
int file_manager_save_activity_record(const char *filename, ActivityLog *log, int append) {
    FILE *f = fopen(filename, append ? "ab" : "wb");
    if (!f) return -1;
    fwrite(log, sizeof(ActivityLog), 1, f);
    fclose(f);
    return 0;
}

// Save individual notification record (append)
int file_manager_save_notification_record(const char *filename, Notification *notif, int append) {
    FILE *f = fopen(filename, append ? "ab" : "wb");
    if (!f) return -1;
    fwrite(notif, sizeof(Notification), 1, f);
    fclose(f);
    return 0;
}

// Load individual user record by index
int file_manager_load_user(const char *filename, User *user) {
    FILE *f = fopen(filename, "rb");
    if (!f) return -1;
    if (fread(user, sizeof(User), 1, f) != 1) {
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

// Load individual ticket record by index
int file_manager_load_ticket(const char *filename, Ticket *ticket) {
    FILE *f = fopen(filename, "rb");
    if (!f) return -1;
    if (fread(ticket, sizeof(Ticket), 1, f) != 1) {
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

// Load individual technician record by index
int file_manager_load_technician(const char *filename, Technician *tech) {
    FILE *f = fopen(filename, "rb");
    if (!f) return -1;
    if (fread(tech, sizeof(Technician), 1, f) != 1) {
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

// Load individual equipment record by index
int file_manager_load_equipment_record(const char *filename, Equipment *eq) {
    FILE *f = fopen(filename, "rb");
    if (!f) return -1;
    if (fread(eq, sizeof(Equipment), 1, f) != 1) {
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

// Load individual activity record by index
int file_manager_load_activity_record(const char *filename, ActivityLog *log) {
    FILE *f = fopen(filename, "rb");
    if (!f) return -1;
    if (fread(log, sizeof(ActivityLog), 1, f) != 1) {
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

// Load individual notification record by index
int file_manager_load_notification_record(const char *filename, Notification *notif) {
    FILE *f = fopen(filename, "rb");
    if (!f) return -1;
    if (fread(notif, sizeof(Notification), 1, f) != 1) {
        fclose(f);
        return -1;
    }
    fclose(f);
    return 0;
}

// Display file stats
void file_manager_display_stats(const char *data_dir) {
    printf("=== File Storage Status ===\n");
    
    const char *files[] = {
        "users.dat",
        "tickets.dat",
        "technicians.dat",
        "equipment.dat",
        "activity_logs.dat",
        "notifications.dat"
    };
    
    int i;
    for (i = 0; i < 6; i++) {
        char path[512];
        snprintf(path, sizeof(path), "%s/%s", data_dir, files[i]);
        
        FILE *f = fopen(path, "rb");
        if (f) {
            fseek(f, 0, SEEK_END);
            long size = ftell(f);
            fclose(f);
            printf("  %s: %ld bytes\n", files[i], size);
        } else {
            printf("  %s: not found\n", files[i]);
        }
    }
}