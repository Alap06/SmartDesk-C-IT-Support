#ifndef TECHNICIANS_H
#define TECHNICIANS_H

#include "utils.h"

// Create new technician
Technician *technician_create(int id, const char *name, const char *specialization,
                               int available, int tickets_resolved, double total_resolution_time);

// Get technician by ID
Technician *technician_get_by_id(Technician *techs, int count, int id);

// Update technician availability
int technician_update_availability(Technician *techs, int count, int tech_id, int available);

// Update technician stats (resolved ticket)
void technician_update_stats(Technician *techs, int count, int tech_id, double resolution_time);

// Search technicians by specialization (case-insensitive)
int technician_search_by_spec(Technician *techs, int count, const char *spec, Technician **result);

// Display technician info
void technician_print(const Technician *t);

// Display all technicians
void technician_print_all(Technician *techs, int count);

#endif // TECHNICIANS_H