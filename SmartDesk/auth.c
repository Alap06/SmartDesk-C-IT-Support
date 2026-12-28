#include "auth.h"
#include "file_manager.h"
#include "validation.h"
#include <stdio.h>
#include <string.h>

// Global user array (loaded from file)
static User *g_stored_users = NULL;
static int g_stored_count = 0;

// Authenticate user by username/password
// Returns 1 if successful, 0 if failed
int authenticate_user(const char *username, const char *password) {
    if (!username || !password) return 0;
    
    // Validate inputs
    if (!validate_username(username)) {
        fprintf(stderr, "Invalid username format.\n");
        return 0;
    }
    if (!validate_password(password)) {
        fprintf(stderr, "Invalid password format (need 3-30 chars with letter and number).\n");
        return 0;
    }
    
    // Load users if not already loaded
    if (g_stored_users == NULL) {
        char hermes_home[512];
#ifdef _WIN32
        snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", 
            getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
#else
        snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
#endif
        char data_dir[512];
        snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
        ensure_dir(data_dir);
        
        char path[512];
        snprintf(path, sizeof(path), "%s/%s", data_dir, "users.dat");
        
        g_stored_count = file_manager_load_users(path, &g_stored_users);
    }
    
    // Search for user
    int i;
    for (i = 0; i < g_stored_count; i++) {
        if (strcmp(g_stored_users[i].username, username) == 0) {
            // Check password
            // In this academic implementation, we compare plaintext
            // In production, use bcrypt or similar
            if (strcmp(g_stored_users[i].password, password) == 0) {
                return 1; // Authentication successful
            } else {
                return 0; // Wrong password
            }
        }
    }
    
    return 0; // User not found
}

// Initialize authentication system
// Returns 1 if init successful
int auth_init(void) {
    // Load users on startup
    if (g_stored_users == NULL) {
        char hermes_home[512];
#ifdef _WIN32
        snprintf(hermes_home, sizeof(hermes_home), "%s\\hermes", 
            getenv("LOCALAPPDATA") ? getenv("LOCALAPPDATA") : "C:\\Users\\Mr Ala\\AppData\\Local");
#else
        snprintf(hermes_home, sizeof(hermes_home), "%s/.hermes", getenv("HOME") ? getenv("HOME") : ".");
#endif
        char data_dir[512];
        snprintf(data_dir, sizeof(data_dir), "%s/data", hermes_home);
        ensure_dir(data_dir);
        
        char path[512];
        snprintf(path, sizeof(path), "%s/%s", data_dir, "users.dat");
        
        g_stored_count = file_manager_load_users(path, &g_stored_users);
    }
    return 1;
}

// Cleanup authentication
void auth_cleanup(void) {
    if (g_stored_users) {
        free(g_stored_users);
        g_stored_users = NULL;
    }
    g_stored_count = 0;
}