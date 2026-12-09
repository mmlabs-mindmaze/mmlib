/*
   @mindmaze_header@
*/
#if HAVE_CONFIG_H
# include <config.h>
#endif

#include <check.h>

#include "speck.h"
#include "internals-testcases.h"


START_TEST(encrypt_decrypt)
{
	struct speck64_128_key key = {{0x12456, 0x023456, 0x9835, 0xfd}};
	struct speck64_128_ctx ctx;

	uint64_t data_in = 0x79825454544;
	uint64_t crypted, decrypted;

	speck64_128_key_schedule(&ctx, &key);
	crypted = speck64_128_encrypt(data_in, &ctx);
	ck_assert_int_ne(crypted, 0);
	decrypted = speck64_128_decrypt(crypted, &ctx); 

	ck_assert_int_eq(data_in, decrypted);
}
END_TEST


LOCAL_SYMBOL
TCase* create_case_speck_internals(void)
{
	TCase *tc = tcase_create("speck-internals");

	tcase_add_test(tc, encrypt_decrypt);

	return tc;
}
