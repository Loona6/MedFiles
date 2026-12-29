/* Each doctor's patient list, stored in <username>_patient.csv. */
#ifndef PATIENTS_H
#define PATIENTS_H

typedef enum { SORT_BY_NAME = 1, SORT_BY_DATE = 2 } PatientSort;

void patients_add(const char *doctor);
void patients_list(const char *doctor, PatientSort order);
void patients_search(const char *doctor);

#endif
