/*
 * @mindmaze_header@
 */
#if HAVE_CONFIG_H
# include <config.h>
#endif

#include "localsid-win32.h"

#include <windows.h>


/**
 * local_sid_get_everyone() - Initialize SID with EVERYONE SID
 * @sid:	pointer to local_sid to get everyone SID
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


/**
 * local_sid_get_current_user() - Initialize SID with current user
 * @sid:	pointer to local_sid to get current user SID
 *
 * Returns: 0 in case of success, -1 otherwise.
 */
LOCAL_SYMBOL
int local_sid_get_current_user(union local_sid* sid)
{
	HANDLE htoken = INVALID_HANDLE_VALUE;
	int rv = -1;

	// Open access token of the caller
	if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &htoken))
		return -1;

	rv = local_sid_get_token_owner(sid, htoken);
	
	CloseHandle(htoken);
	return rv;
}


/**
 * local_sid_get_token_owner() - Initialize SID with owner of process token
 * @sid:	pointer to local_sid to get own SID
 * @htoken:     token to process
 *
 * Returns: 0 in case of success, -1 otherwise.
 */
LOCAL_SYMBOL
int local_sid_get_token_owner(union local_sid* sid, HANDLE htoken)
{
	char tmp[128];
	TOKEN_OWNER* owner_info = (TOKEN_OWNER*)tmp;
	DWORD len = sizeof(tmp);

	if (!GetTokenInformation(htoken, TokenOwner, owner_info, len, &len))
		return -1;

	CopySid(SECURITY_MAX_SID_SIZE, sid, owner_info->Owner);
	return 0;
}


/**
 * local_sid_get_token_group() - Initialize SID with group of process token
 * @sid:	pointer to local_sid to get group SID
 * @htoken:     token to process
 *
 * Returns: 0 in case of success, -1 otherwise.
 */
LOCAL_SYMBOL
int local_sid_get_token_group(union local_sid* sid, HANDLE htoken)
{
	char tmp[128];
	TOKEN_PRIMARY_GROUP* group_info = (TOKEN_PRIMARY_GROUP*)tmp;
	DWORD len = sizeof(tmp);

	if (!GetTokenInformation(htoken, TokenPrimaryGroup,
	                         group_info, len, &len))
		return -1;

	CopySid(SECURITY_MAX_SID_SIZE, sid, group_info->PrimaryGroup);
	return 0;
}
