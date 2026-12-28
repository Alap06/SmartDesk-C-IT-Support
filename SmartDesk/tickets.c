#include "tickets.h"
#include "validation.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

// Create new ticket
Ticket *ticket_create(int id, int employee_id, int technician_id,
                      const char *title, const char *description,
                      TicketCategory category, TicketPriority priority,
                      TicketStatus status, time_t creation_date,
                      time_t last_modified, const char *resolution_description) {
    Ticket *t = (Ticket *)malloc(sizeof(Ticket));
    if (!t) {
        fprintf(stderr, "Memory allocation failed for ticket\n");
        exit(EXIT_FAILURE);
    }
    t->id = id;
    t->employee_id = employee_id;
    t->technician_id = technician_id;
    safe_strcpy(t->title, title, MAX_TITLE);
    safe_strcpy(t->description, description, MAX_DESC);
    t->category = category;
    t->priority = priority;
    t->status = status;
    t->creation_date = creation_date;
    t->last_modified = last_modified;
    safe_strcpy(t->resolution_description, resolution_description ? resolution_description : "", MAX_DESC);
    t->reopen_count = 0;
    return t;
}

// Get ticket by ID from array
Ticket *ticket_get_by_id(Ticket *tickets, int count, int id) {
    int i;
    for (i = 0; i < count; i++) {
        if (tickets[i].id == id) {
            return &tickets[i];
        }
    }
    return NULL;
}

// Update ticket information
int ticket_update_info(Ticket *tickets, int count, int ticket_id,
                      const char *title, const char *description,
                      TicketCategory category, TicketPriority priority,
                      TicketStatus status, const char *resolution_description) {
    Ticket *t = ticket_get_by_id(tickets, count, ticket_id);
    if (!t) return 0;
    
    if (title && strlen(title) > 0) {
        safe_strcpy(t->title, title, MAX_TITLE);
    }
    if (description && strlen(description) > 0) {
        safe_strcpy(t->description, description, MAX_DESC);
    }
    t->category = category;
    t->priority = priority;
    t->status = status;
    if (resolution_description && strlen(resolution_description) > 0) {
        safe_strcpy(t->resolution_description, resolution_description, MAX_DESC);
    }
    
    t->last_modified = time(NULL);
    return 1;
}

// Delete/archive ticket (mark as closed)
int ticket_archive(Ticket *tickets, int count, int ticket_id) {
    Ticket *t = ticket_get_by_id(tickets, count, ticket_id);
    if (!t) return 0;
    
    t->status = STATUS_CLOSED;
    t->last_modified = time(NULL);
    return 1;
}

// Search tickets by various criteria
int ticket_search_by_employee(Ticket *tickets, int count, int employee_id, Ticket **result) {
    int i, j = 0;
    *result = (Ticket *)malloc(count * sizeof(Ticket));
    if (!*result) return 0;
    
    for (i = 0; i < count; i++) {
        if (tickets[i].employee_id == employee_id) {
            (*result)[j++] = tickets[i];
        }
    }
    
    return j; // Number found
}

int ticket_search_by_category(Ticket *tickets, int count, TicketCategory category, Ticket **result) {
    int i, j = 0;
    *result = (Ticket *)malloc(count * sizeof(Ticket));
    if (!*result) return 0;
    
    for (i = 0; i < count; i++) {
        if (tickets[i].category == category) {
            (*result)[j++] = tickets[i];
        }
    }
    
    return j;
}

int ticket_search_by_status(Ticket *tickets, int count, TicketStatus status, Ticket **result) {
    int i, j = 0;
    *result = (Ticket *)malloc(count * sizeof(Ticket));
    if (!*result) return 0;
    
    for (i = 0; i < count; i++) {
        if (tickets[i].status == status) {
            (*result)[j++] = tickets[i];
        }
    }
    
    return j;
}

int ticket_search_by_priority(Ticket *tickets, int count, TicketPriority priority, Ticket **result) {
    int i, j = 0;
    *result = (Ticket *)malloc(count * sizeof(Ticket));
    if (!*result) return 0;
    
    for (i = 0; i < count; i++) {
        if (tickets[i].priority == priority) {
            (*result)[j++] = tickets[i];
        }
    }
    
    return j;
}

// Sort tickets by priority (bubble sort - educational)
// Higher priority number = higher priority (Critical=4, Low=1)
// Within same priority: older first (earlier creation date)
void ticket_sort_by_priority(Ticket *tickets, int count) {
    int i, j;
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            int swap = 0;
            
            // Higher priority number = higher priority (Critical=4, Low=1)
            if (tickets[j].priority < tickets[j + 1].priority) {
                swap = 1;
            } else if (tickets[j].priority == tickets[j + 1].priority) {
                // Same priority: older first (earlier creation date = higher priority)
                if (tickets[j].creation_date > tickets[j + 1].creation_date) {
                    swap = 1;
                }
            }
            
            if (swap) {
                Ticket temp = tickets[j];
                tickets[j] = tickets[j + 1];
                tickets[j + 1] = temp;
            }
        }
    }
}

// Sort tickets by creation date (insertion sort)
void ticket_sort_by_date(Ticket *tickets, int count) {
    int i, j;
    Ticket key;
    for (i = 1; i < count; i++) {
        key = tickets[i];
        j = i - 1;
        
        while (j >= 0 && tickets[j].creation_date > key.creation_date) {
            tickets[j + 1] = tickets[j];
            j = j - 1;
        }
        tickets[j + 1] = key;
    }
}

// Print a single ticket
void ticket_print(const Ticket *t) {
    printf("Ticket %d:\n"
           "  Title: %s\n"
           "  Employee ID: %d\n"
           "  Technician ID: %d\n"
           "  Category: %s\n"
           "  Priority: %s\n"
           "  Status: %s\n"
           "  Creation date: %s"
           "  Last modified: %s\n"
           "  Description: %s\n"
           "  Resolution: %s\n",
           t->id, t->title, t->employee_id, t->technician_id,
           category_to_string(t->category), priority_to_string(t->priority),
           status_to_string(t->status),
           ctime(&t->creation_date),
           ctime(&t->last_modified),
           t->description, t->resolution_description);
}

// Print tickets in table format
void ticket_print_table(Ticket *tickets, int count) {
    if (count == 0) {
        printf("No tickets to display.\n");
        return;
    }
    
    printf("\n%-6s%-30s%-15s%-12s%-10s%-15s\n",
           "ID", "Title", "Priority", "Status", "Category", "Created");
    printf("--------------------------------------------------------------------------------------------\n");
    
    int i;
    for (i = 0; i < count; i++) {
        printf("%-6d%-30s%-15s%-12s%-10s%-15d%-20s\n",
               tickets[i].id,
               tickets[i].title,
               priority_to_string(tickets[i].priority),
               status_to_string(tickets[i].status),
               category_to_string(tickets[i].category),
               tickets[i].technician_id,
               ctime(&tickets[i].creation_date));
    }
    printf("\n");
}