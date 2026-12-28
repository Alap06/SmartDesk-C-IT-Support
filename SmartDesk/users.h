#ifndef USERS_H
#define USERS_H

#include "utils.h"

// Create new user
User *user_create(int id, const char *username, const char *password, UserRole role);

// Get user by ID
User *user_get_by_id(User *users, int count, int id);

// Get user by username
User *user_get_by_username(User *users, int count, const char *username);

// Update user status/role
int user_update(User *users, int count, int id, UserRole new_role, int active);

// Delete user from array (shifts remaining)
// Returns new count
int user_delete(User *users, int *count, int id);

// Search users by role
int user_search_by_role(User *users, int count, UserRole role, User **result);

// Get active user count
int user_get_active_count(User *users, int count);

// Display all users
void user_display_all(User *users, int count);

#endif // USERS_H