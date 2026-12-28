#include "statistics.h"
#include <stdio.h>
#include <string.h>

void statistics_init(SystemStatistics *stats) {
    memset(stats, 0, sizeof(SystemStatistics));
}

void statistics_ticket_created(SystemStatistics *stats, Ticket *tickets, int num_tickets, 
                               Employee *employees, int num_employees, 
                               Technician *technicians, int num_technicians,
                               Equipment *equipment, int num_equipment) {
    if (num_tickets <= 0) return;
    
    Ticket *t = &tickets[num_tickets - 1];
    stats->total_tickets++;
    
    // Count by status
    if (t->status == STATUS_OPEN) {
        stats->open_tickets++;
    }
    if (t->status == STATUS_RESOLVED || t->status == STATUS_CLOSED) {
        stats->resolved_tickets++;
    }
    
    // Count by priority
    int p_idx = 0;
    if (t->priority == PRIORITY_CRITICAL) p_idx = 3;
    else if (t->priority == PRIORITY_HIGH) p_idx = 2;
    else if (t->priority == PRIORITY_MEDIUM) p_idx = 1;
    else if (t->priority == PRIORITY_LOW) p_idx = 0;
    if (p_idx >= 0 && p_idx < 4) {
        stats->tickets_by_priority[p_idx]++;
    }
    
    // Count by category
    int c_idx = 0;
    if (t->category == CATEGORY_SOFTWARE) c_idx = 1;
    else if (t->category == CATEGORY_NETWORK) c_idx = 2;
    else if (t->category == CATEGORY_SECURITY) c_idx = 3;
    else if (t->category == CATEGORY_OTHER) c_idx = 4;
    if (c_idx >= 0 && c_idx < 5) {
        stats->tickets_by_category[c_idx]++;
    }
    
    // Count critical
    if (t->priority == PRIORITY_CRITICAL) {
        stats->critical_tickets++;
    }
    
    // Employee/technician counts
    stats->total_employees = num_employees;
    stats->total_technicians = num_technicians;
}

void statistics_ticket_updated(SystemStatistics *stats, Ticket *tickets, int num_tickets,
                               int ticket_id, int old_status, int new_status) {
    // Find the ticket
    int i;
    for (i = 0; i < num_tickets; i++) {
        if (tickets[i].id == ticket_id) break;
    }
    if (i >= num_tickets) return;
    
    Ticket *t = &tickets[i];
    
    // Adjust status counts
    if (old_status == STATUS_OPEN) stats->open_tickets--;
    if (old_status == STATUS_RESOLVED || old_status == STATUS_CLOSED) stats->resolved_tickets--;
    
    if (new_status == STATUS_OPEN) stats->open_tickets++;
    if (new_status == STATUS_RESOLVED || new_status == STATUS_CLOSED) stats->resolved_tickets++;
}

void statistics_ticket_resolved(SystemStatistics *stats, Ticket *tickets, int num_tickets,
                                int ticket_id, double resolution_time) {
    int i;
    for (i = 0; i < num_tickets; i++) {
        if (tickets[i].id == ticket_id) break;
    }
    if (i >= num_tickets) return;
    
    Ticket *t = &tickets[i];
    
    // Mark as resolved if not already
    if (t->status != STATUS_RESOLVED && t->status != STATUS_CLOSED) {
        stats->resolved_tickets++;
        stats->open_tickets--;
        
        // Count by priority
        int p_idx = 0;
        if (t->priority == PRIORITY_CRITICAL) p_idx = 3;
        else if (t->priority == PRIORITY_HIGH) p_idx = 2;
        else if (t->priority == PRIORITY_MEDIUM) p_idx = 1;
        else if (t->priority == PRIORITY_LOW) p_idx = 0;
        if (p_idx >= 0 && p_idx < 4) {
            // Decrement the "open" count for this priority, increment resolved
            // We'll just track critical separately
        }
        
        // Update technician stats
        if (t->technician_id > 0 && t->technician_id <= 100) {
            stats->technician_resolved[t->technician_id - 1]++;
            stats->technician_total_time[t->technician_id - 1] += resolution_time;
        }
        
        // Update critical count
        if (t->priority == PRIORITY_CRITICAL) {
            // Already counted, just decrement if needed
        }
    }
}

void statistics_technician_assigned(SystemStatistics *stats, int tech_id) {
    if (tech_id > 0 && tech_id <= 100) {
        // Just increment assignment count - we'll track this differently
    }
}

void statistics_equipment_incident(SystemStatistics *stats, int eq_id) {
    if (eq_id > 0 && eq_id <= 100) {
        stats->equipment_incidents[eq_id - 1]++;
    }
}

void statistics_generate_summary(SystemStatistics *stats, char *buf, int buf_size) {
    snprintf(buf, buf_size,
        "=== SMARTDESK STATISTICS SUMMARY ===\n"
        "Total Tickets: %d\n"
        "Open Tickets: %d\n"
        "Resolved Tickets: %d\n"
        "Critical Incidents: %d\n"
        "Total Employees: %d\n"
        "Total Technicians: %d\n"
        "---------------------------\n"
        "Tickets by Priority:\n"
        "  Low: %d\n"
        "  Medium: %d\n"
        "  High: %d\n"
        "  Critical: %d\n"
        "---------------------------\n"
        "Tickets by Category:\n"
        "  Hardware: %d\n"
        "  Software: %d\n"
        "  Network: %d\n"
        "  Security: %d\n"
        "  Other: %d\n",
        stats->total_tickets, stats->open_tickets, stats->resolved_tickets,
        stats->critical_tickets, stats->total_employees, stats->total_technicians,
        stats->tickets_by_priority[0], stats->tickets_by_priority[1],
        stats->tickets_by_priority[2], stats->tickets_by_priority[3],
        stats->tickets_by_category[0], stats->tickets_by_category[1],
        stats->tickets_by_category[2], stats->tickets_by_category[3],
        stats->tickets_by_category[4]);
}

void statistics_generate_by_priority(SystemStatistics *stats, char *buf, int buf_size) {
    snprintf(buf, buf_size,
        "=== TICKETS BY PRIORITY ===\n"
        "Low Priority: %d tickets\n"
        "Medium Priority: %d tickets\n"
        "High Priority: %d tickets\n"
        "Critical Priority: %d tickets\n"
        "---------------------------\n"
        "Percentage distribution:\n"
        "  Low: %.1f%%\n"
        "  Medium: %.1f%%\n"
        "  High: %.1f%%\n"
        "  Critical: %.1f%%\n",
        stats->tickets_by_priority[0], stats->tickets_by_priority[1],
        stats->tickets_by_priority[2], stats->tickets_by_priority[3],
        stats->total_tickets > 0 ? (stats->tickets_by_priority[0] * 100.0 / stats->total_tickets) : 0,
        stats->total_tickets > 0 ? (stats->tickets_by_priority[1] * 100.0 / stats->total_tickets) : 0,
        stats->total_tickets > 0 ? (stats->tickets_by_priority[2] * 100.0 / stats->total_tickets) : 0,
        stats->total_tickets > 0 ? (stats->tickets_by_priority[3] * 100.0 / stats->total_tickets) : 0);
}

void statistics_generate_by_category(SystemStatistics *stats, char *buf, int buf_size) {
    snprintf(buf, buf_size,
        "=== TICKETS BY CATEGORY ===\n"
        "Hardware: %d tickets\n"
        "Software: %d tickets\n"
        "Network: %d tickets\n"
        "Security: %d tickets\n"
        "Other: %d tickets\n"
        "---------------------------\n"
        "Percentage distribution:\n"
        "  Hardware: %.1f%%\n"
        "  Software: %.1f%%\n"
        "  Network: %.1f%%\n"
        "  Security: %.1f%%\n"
        "  Other: %.1f%%\n",
        stats->tickets_by_category[0], stats->tickets_by_category[1],
        stats->tickets_by_category[2], stats->tickets_by_category[3],
        stats->tickets_by_category[4],
        stats->total_tickets > 0 ? (stats->tickets_by_category[0] * 100.0 / stats->total_tickets) : 0,
        stats->total_tickets > 0 ? (stats->tickets_by_category[1] * 100.0 / stats->total_tickets) : 0,
        stats->total_tickets > 0 ? (stats->tickets_by_category[2] * 100.0 / stats->total_tickets) : 0,
        stats->total_tickets > 0 ? (stats->tickets_by_category[3] * 100.0 / stats->total_tickets) : 0,
        stats->total_tickets > 0 ? (stats->tickets_by_category[4] * 100.0 / stats->total_tickets) : 0);
}

void statistics_generate_technician_performance(SystemStatistics *stats, Ticket *tickets, int num_tickets,
                                                Technician *technicians, int num_tech, char *buf, int buf_size) {
    char temp[2048];
    int i;
    temp[0] = '\0';
    
    snprintf(temp + strlen(temp), sizeof(temp) - strlen(temp),
        "=== TECHNICIAN PERFORMANCE ===\n");
    
    for (i = 0; i < num_tech; i++) {
        snprintf(temp + strlen(temp), sizeof(temp) - strlen(temp),
            "Technician %d: %s\n"
            "  Tickets resolved: %d\n"
            "  Average resolution time: %.1f hours\n"
            "  Availability: %s\n\n",
            technicians[i].id, technicians[i].name,
            technicians[i].tickets_resolved,
            technicians[i].total_resolution_time / (technicians[i].tickets_resolved + 1),
            technicians[i].available ? "Available" : "Busy");
    }
    
    snprintf(buf, buf_size, "%s", temp);
}

void statistics_generate_equipment_report(SystemStatistics *stats, Equipment *equipment, int num_eq, char *buf, int buf_size) {
    char temp[2048];
    int i;
    temp[0] = '\0';
    
    snprintf(temp + strlen(temp), sizeof(temp) - strlen(temp),
        "=== EQUIPMENT INCIDENT REPORT ===\n");
    
    for (i = 0; i < num_eq; i++) {
        if (equipment[i].incidents > 0 || equipment[i].status != -1) { // only show active equipment with incidents
            snprintf(temp + strlen(temp), sizeof(temp) - strlen(temp),
                "Equipment %d: %s (%s)\n"
                "  Incidents: %d\n"
                "  Status: %s\n\n",
                equipment[i].id, equipment[i].name, 
                equipment_type_to_string(equipment[i].type),
                equipment[i].incidents,
                equipment[i].status == 1 ? "Active" : (equipment[i].status == 0 ? "Maintenance" : "Retired"));
        }
    }
    
    snprintf(buf, buf_size, "%s", temp);
}

void print_statistics_summary(SystemStatistics *stats) {
    printf("=== SMARTDESK STATISTICS SUMMARY ===\n"
           "Total Tickets: %d\n"
           "Open Tickets: %d\n"
           "Resolved Tickets: %d\n"
           "Critical Incidents: %d\n"
           "Total Employees: %d\n"
           "Total Technicians: %d\n"
           "---------------------------\n"
           "Tickets by Priority:\n"
           "  Low: %d\n"
           "  Medium: %d\n"
           "  High: %d\n"
           "  Critical: %d\n"
           "---------------------------\n"
           "Tickets by Category:\n"
           "  Hardware: %d\n"
           "  Software: %d\n"
           "  Network: %d\n"
           "  Security: %d\n"
           "  Other: %d\n",
           stats->total_tickets, stats->open_tickets, stats->resolved_tickets,
           stats->critical_tickets, stats->total_employees, stats->total_technicians,
           stats->tickets_by_priority[0], stats->tickets_by_priority[1],
           stats->tickets_by_priority[2], stats->tickets_by_priority[3],
           stats->tickets_by_category[0], stats->tickets_by_category[1],
           stats->tickets_by_category[2], stats->tickets_by_category[3],
           stats->tickets_by_category[4]);
}

void print_statistics_by_priority(SystemStatistics *stats) {
    printf("=== TICKETS BY PRIORITY ===\n"
           "Low Priority: %d tickets (%.1f%%)\n"
           "Medium Priority: %d tickets (%.1f%%)\n"
           "High Priority: %d tickets (%.1f%%)\n"
           "Critical Priority: %d tickets (%.1f%%)\n",
           stats->tickets_by_priority[0], stats->total_tickets > 0 ? stats->tickets_by_priority[0] * 100.0 / stats->total_tickets : 0,
           stats->tickets_by_priority[1], stats->total_tickets > 0 ? stats->tickets_by_priority[1] * 100.0 / stats->total_tickets : 0,
           stats->tickets_by_priority[2], stats->total_tickets > 0 ? stats->tickets_by_priority[2] * 100.0 / stats->total_tickets : 0,
           stats->tickets_by_priority[3], stats->total_tickets > 0 ? stats->tickets_by_priority[3] * 100.0 / stats->total_tickets : 0);
}

void print_statistics_by_category(SystemStatistics *stats) {
    printf("=== TICKETS BY CATEGORY ===\n"
           "Hardware: %d tickets (%.1f%%)\n"
           "Software: %d tickets (%.1f%%)\n"
           "Network: %d tickets (%.1f%%)\n"
           "Security: %d tickets (%.1f%%)\n"
           "Other: %d tickets (%.1f%%)\n",
           stats->tickets_by_category[0], stats->total_tickets > 0 ? stats->tickets_by_category[0] * 100.0 / stats->total_tickets : 0,
           stats->tickets_by_category[1], stats->total_tickets > 0 ? stats->tickets_by_category[1] * 100.0 / stats->total_tickets : 0,
           stats->tickets_by_category[2], stats->total_tickets > 0 ? stats->tickets_by_category[2] * 100.0 / stats->total_tickets : 0,
           stats->tickets_by_category[3], stats->total_tickets > 0 ? stats->tickets_by_category[3] * 100.0 / stats->total_tickets : 0,
           stats->tickets_by_category[4], stats->total_tickets > 0 ? stats->tickets_by_category[4] * 100.0 / stats->total_tickets : 0);
}

void print_technician_performance(SystemStatistics *stats, Technician *technicians, int num_tech) {
    printf("=== TECHNICIAN PERFORMANCE ===\n");
    int i;
    for (i = 0; i < num_tech; i++) {
        double avg_time = technicians[i].tickets_resolved > 0 ?
            technicians[i].total_resolution_time / technicians[i].tickets_resolved : 0;
        printf("Technician %d: %s\n"
               "  Tickets resolved: %d\n"
               "  Average resolution time: %.1f hours\n"
               "  Availability: %s\n\n",
               technicians[i].id, technicians[i].name,
               technicians[i].tickets_resolved, avg_time,
               technicians[i].available ? "Available" : "Busy");
    }
}

void print_equipment_report(SystemStatistics *stats, Equipment *equipment, int num_eq) {
    printf("=== EQUIPMENT INCIDENT REPORT ===\n");
    int i;
    for (i = 0; i < num_eq; i++) {
        if (equipment[i].incidents > 0 || equipment[i].status != -1) {
            printf("Equipment %d: %s (%s)\n"
                   "  Incidents: %d\n"
                   "  Status: %s\n\n",
                   equipment[i].id, equipment[i].name, 
                   equipment_type_to_string(equipment[i].type),
                   equipment[i].incidents,
                   equipment[i].status == 1 ? "Active" : (equipment[i].status == 0 ? "Maintenance" : "Retired"));
        }
    }
}