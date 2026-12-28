#include "technicians.h"
#include "utils.h"
#include "file_manager.h"
#include "validation.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Create new technician
Technician *technician_create(int id, const char *name, const char *specialization,
                               int available, int tickets_resolved, double total_resolution_time) {
    Technician *tech = (Technician *)malloc(sizeof(Technician));
    if (!tech) {
        fprintf(stderr, "Memory allocation failed for technician\n");
        exit(EXIT_FAILURE);
    }
    tech->id = id;
    safe_strcpy(tech->name, name, MAX_USERNAME);
    safe_strcpy(tech->specialization, specialization, MAX_USERNAME);
    tech->available = available;
    tech->tickets_resolved = tickets_resolved;
    tech->total_resolution_time = total_resolution_time;
    return tech;
}

// Get technician by ID
Technician *technician_get_by_id(Technician *techs, int count, int id) {
    int i;
    for (i = 0; i < count; i++) {
        if (techs[i].id == id) {
            return &techs[i];
        }
    }
    return NULL;
}

// Update technician availability
int technician_update_availability(Technician *techs, int count, int tech_id, int available) {
    Technician *t = technician_get_by_id(techs, count, tech_id);
    if (!t) return 0;
    
    t->available = available;
    return 1;
}

// Update technician stats (resolved ticket)
void technician_update_stats(Technician *techs, int count, int tech_id, double resolution_time) {
    Technician *t = technician_get_by_id(techs, count, tech_id);
    if (!t) return;
    
    t->tickets_resolved++;
    t->total_resolution_time += resolution_time;
    
    // Update availability based on workload
    // Mark as busy if they have high ticket count
    t->available = (t->tickets_resolved < 10); // Simple threshold
}

// Search technicians by specialization (case-insensitive)
int technician_search_by_spec(Technician *techs, int count, const char *spec, Technician **result) {
    int i, j = 0;
    *result = (Technician *)malloc(count * sizeof(Technician));
    if (!*result) return 0;
    
    for (i = 0; i < count; i++) {
        // Case-insensitive comparison
        if (strcasecmp(techs[i].specialization, spec) == 0 ||
            strcmp(techs[i].specialization, "All") == 0) {
            (*result)[j++] = techs[i];
        }
    }
    
    return j; // Number found
}

// Display technician info
void technician_print(const Technician *t) {
    printf("  Technician %d: %s\n"
           "    Specialization: %s\n"
           "    Available: %s\n"
           "    Tickets resolved: %d\n"
           "    Total resolution time: %.1f hours\n",
           t->id, t->name, t->specialization,
           t->available ? "Yes" : "No",
           t->tickets_resolved, t->total_resolution_time);
}

// Display all technicians
void technician_print_all(Technician *techs, int count) {
    int i;
    printf("\n--- Technicians (%d total) ---\n", count);
    for (i = 0; i < count; i++) {
        technician_print(&techs[i]);
    }
}