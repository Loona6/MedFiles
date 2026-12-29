/* Ambulance services, stored in ambulance_services.csv. */
#ifndef AMBULANCE_H
#define AMBULANCE_H

void ambulance_add(void);
void ambulance_delete(void);
void ambulance_list(void);

/* Asks whether to book or unbook, then does it. */
void ambulance_booking_menu(void);

#endif
