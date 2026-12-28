#ifndef TICKETS_H
#define TICKETS_H

#include "utils.h"

// Create new ticket
Ticket *ticket_create(int id, int employee_id, int technician_id,
                      const char *title, const char *description,
                      TicketCategory category, TicketPriority priority,
                      TicketStatus status, time_t creation_date,
                      time_t last_modified, const char *resolution_description);

// Get ticket by ID from array
Ticket *ticket_get_by_id(Ticket *tickets, int count, int id);

// Update ticket information
int ticket_update_info(Ticket *tickets, int count, int ticket_id,
                      const char *title, const char *description,
                      TicketCategory category, TicketPriority priority,
                      TicketStatus status, const char *resolution_description);

// Delete/archive ticket (mark as closed)
int ticket_archive(Ticket *tickets, int count, int ticket_id);

// Search tickets by various criteria
int ticket_search_by_employee(Ticket *tickets, int count, int employee_id, Ticket **result);
int ticket_search_by_category(Ticket *tickets, int count, TicketCategory category, Ticket **result);
int ticket_search_by_status(Ticket *tickets, int count, TicketStatus status, Ticket **result);
int ticket_search_by_priority(Ticket *tickets, int count, TicketPriority priority, Ticket **result);

// Sort tickets by priority (bubble sort - educational)
// Higher priority number = higher priority (Critical=4, Low=1)
// Within same priority: older first (earlier creation date = higher priority)
void ticket_sort_by_priority(Ticket *tickets, int count);

// Sort tickets by creation date (insertion sort)
void ticket_sort_by_date(Ticket *tickets, int count);

// Print a single ticket
void ticket_print(const Ticket *t);

// Print tickets in table format
void ticket_print_table(Ticket *tickets, int count);

#endif // TICKETS_H