#ifndef STATISTICS_H
#define STATISTICS_H

#include "utils.h"

// Statistics data structure
typedef struct {
    int total_tickets;
    int open_tickets;
    int resolved_tickets;
    int critical_tickets;
    int tickets_by_category[5]; // Index: 0=Hardware, 1=Software, 2=Network, 3=Security, 4=Other
    int tickets_by_priority[4]; // Index: 0=Low, 1=Medium, 2=High, 3=Critical
    int technician_resolved[100]; // technician_id -> tickets resolved
    double technician_total_time[100]; // technician_id -> total resolution time
    int equipment_incidents[100]; // equipment_id -> incident count
    int total_employees;
    int total_technicians;
} SystemStatistics;

// Initialize statistics to zero
void statistics_init(SystemStatistics *stats);

// Update statistics from a ticket
void statistics_ticket_created(SystemStatistics *stats, Ticket *tickets, int num_tickets, 
                               Employee *employees, int num_employees, 
                               Technician *technicians, int num_technicians,
                               Equipment *equipment, int num_equipment);

void statistics_ticket_updated(SystemStatistics *stats, Ticket *tickets, int num_tickets,
                               int ticket_id, int old_status, int new_status);

void statistics_ticket_resolved(SystemStatistics *stats, Ticket *tickets, int num_tickets,
                                int ticket_id, double resolution_time);

void statistics_technician_assigned(SystemStatistics *stats, int tech_id);

void statistics_equipment_incident(SystemStatistics *stats, int eq_id);

// Generate reports
void statistics_generate_summary(SystemStatistics *stats, char *buf, int buf_size);
void statistics_generate_by_priority(SystemStatistics *stats, char *buf, int buf_size);
void statistics_generate_by_category(SystemStatistics *stats, char *buf, int buf_size);
void statistics_generate_technician_performance(SystemStatistics *stats, Ticket *tickets, int num_tickets,
                                              Technician *technicians, int num_tech, char *buf, int buf_size);
void statistics_generate_equipment_report(SystemStatistics *stats, Equipment *equipment, int num_eq, char *buf, int buf_size);

// Print statistics functions
void print_statistics_summary(SystemStatistics *stats);
void print_statistics_by_priority(SystemStatistics *stats);
void print_statistics_by_category(SystemStatistics *stats);
void print_technician_performance(SystemStatistics *stats, Technician *technicians, int num_tech);
void print_equipment_report(SystemStatistics *stats, Equipment *equipment, int num_eq);

#endif // STATISTICS_H