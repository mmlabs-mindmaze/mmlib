/*
 * @mindmaze_header@
 */
#ifndef LOCALSID_WIN32_H
#define LOCALSID_WIN32_H

#include <windows.h>

/**
 * union local_sid - type to preallocate buffer for SID on stack
 * @sid:         SID structure (not complete to hold a SID)
 * @buffer:      buffer large enough to hold any SID
 */
union local_sid {
	SID sid;
	char buffer[SECURITY_MAX_SID_SIZE];
};

int local_sid_get_everyone(union local_sid* sid);
int local_sid_get_current_user(union local_sid* sid);
int local_sid_get_token_owner(union local_sid* sid, HANDLE htoken);
int local_sid_get_token_group(union local_sid* sid, HANDLE htoken);

#endif /* LOCALSID_WIN32_H */
