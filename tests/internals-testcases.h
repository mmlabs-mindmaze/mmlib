/*
   @mindmaze_header@
*/
#ifndef INTERNALS_TESTCASES_H
#define INTERNALS_TESTCASES_H

#include <check.h>

TCase* create_case_log_internals(void);
TCase* create_case_random_internals(void);
TCase* create_case_speck_internals(void);
TCase* create_case_startup_win32_internals(void);
TCase* create_case_threadlocal_win32_internals(void);

#endif

