/* Each doctor's appointments, stored in <username>_appointments.csv. */
#ifndef APPOINTMENTS_H
#define APPOINTMENTS_H

void appointments_add(const char *doctor);
void appointments_list(const char *doctor);

/* Removes the appointments dated today. */
void appointments_clear_today(const char *doctor);

#endif
