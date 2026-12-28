#include "users.h"
#include <stdio.h>
#include <string.h>

User *user_create(int id, const char *username, const char *password, UserRole role) {
    User *u = (User *)malloc(sizeof(User));
    if (!u) {
        fprintf(stderr, "Memory allocation failed for user\n");
        exit(EXIT_FAILURE);
    }
    u->id = id;
    safe_strcpy(u->username, username, MAX_USERNAME);
    safe_strcpy(u->password, password, 50);
    u->role = role;
    u->active = 1;
    return u;
}

User *user_get_by_id(User *users, int count, int id) {
    int i;
    for (i = 0; i < count; i++) {
        if (users[i].id == id) {
            return &users[i];
        }
    }
    return NULL;
}

User *user_get_by_username(User *users, int count, const char *username) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return &users[i];
        }
    }
    return NULL;
}

int user_update(User *users, int count, int id, UserRole new_role, int active) {
    User *u = user_get_by_id(users, count, id);
    if (!u) return 0;
    
    u->role = new_role;
    u->active = active;
    return 1;
}

int user_delete(User *users, int *count, int id) {
    int idx = -1;
    int i;
    for (i = 0; i < *count; i++) {
        if (users[i].id == id) {
            idx = i;
            break;
        }
    }
    
    if (idx == -1) return 0; // Not found
    
    // Shift remaining users down
    for (i = idx; i < *count - 1; i++) {
        users[i] = users[i + 1];
    }
    
    (*count)--;
    users = (User *)realloc(users, (*count) * sizeof(User));
    
    // Renumber remaining IDs
    for (i = 0; i < *count; i++) {
        users[i].id = i + 1;
    }
    
    return 1;
}

int user_search_by_role(User *users, int count, UserRole role, User **result) {
    int i, j = 0;
    *result = (User *)malloc(count * sizeof(User));
    if (!*result) return 0;
    
    for (i = 0; i < count; i++) {
        if (users[i].role == role) {
            (*result)[j++] = users[i];
        }
    }
    
    return j; // Number found
}

int user_get_active_count(User *users, int count) {
    int i, c = 0;
    for (i = 0; i < count; i++) {
        if (users[i].active) c++;
    }
    return c;
}

void user_display_all(User *users, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("  %d. %s (%s) - %s\n", 
               users[i].id, users[i].username, 
               role_to_string(users[i].role),
               users[i].active ? "Active" : "Inactive");
    }
}