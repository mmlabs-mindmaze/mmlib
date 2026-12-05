/*
 * @mindmaze_header@
 */
#if HAVE_CONFIG_H
# include <config.h>
#endif

#include "localsid-win32.h"

#include <windows.h>


/**
 * local_sid_get_everyone() - Initialize sid with EVERYONE sid
 * @sid:	pointer to local_sid
 *
 * Returns: 0 in case of success, -1 otherwise.
 */
LOCAL_SYMBOL
int local_sid_get_everyone(union local_sid* sid)
{
	BOOL res;
	DWORD len = sizeof(*sid);

	res = CreateWellKnownSid(WinWorldSid, NULL, sid, &len);

	return res == TRUE ? 0 : -1;
}
