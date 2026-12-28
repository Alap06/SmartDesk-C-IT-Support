#ifndef AUTH_H
#define AUTH_H

#include "utils.h"

// Authenticate user by username/password
// Returns 1 if successful, 0 if failed
int authenticate_user(const char *username, const char *password);

// Initialize authentication system (load users if needed)
// Returns 1 if init successful
int auth_init(void);

// Cleanup authentication
void auth_cleanup(void);

#endif // AUTH_H