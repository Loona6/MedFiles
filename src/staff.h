/* Doctor and support staff records. */
#ifndef STAFF_H
#define STAFF_H

#include "auth.h"

/* role is ROLE_MEDICAL for doctors or ROLE_SUPPORT for support staff. */
void staff_add(Role role);
void staff_list(Role role);

#endif
