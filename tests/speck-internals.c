/*
   @mindmaze_header@
*/
#if HAVE_CONFIG_H
# include <config.h>
#endif

#include <check.h>
#include <string.h>

#include "speck.h"
#include "internals-testcases.h"

static const char refkey[16] = {
	0x00, 0x01, 0x02, 0x03, 0x08, 0x09, 0x0a, 0x0b,
	0x10, 0x11, 0x12, 0x13, 0x18, 0x19, 0x1a, 0x1b,
};

static const uint32_t ref_rk[SPECK64_128_NROUND] = {
	[0] = 0x03020100,
	[1] = 0x131d0309,
	[2] = 0xbbd80d53,
	[3] = 0x0d334df3,
	[4] = 0x7fa43565,
	[5] = 0x67e6ce55,
	[6] = 0xe98cb3d2,
	[7] = 0xaac76cbd,
	[8] = 0x7f5951c8,
	[9] = 0x03fa82c2 ,
	[10] = 0x313533ad,
	[11] = 0xdff70882,
	[12] = 0x9e487c93,
	[13] = 0xa934b928,
	[14] = 0xdd2edef5,
	[15] = 0x8be6388d,
	[16] = 0x1f706b89,
	[17] = 0x2b87aaf8,
	[18] = 0x12d76c17,
	[19] = 0x6eaccd6c,
	[20] = 0x6a1ab912,
	[21] = 0x10bc6bca,
	[22] = 0x6057dd32,
	[23] = 0xd3c9b381,
	[24] = 0xb347813d,
	[25] = 0x8c113c35,
	[26] = 0xfe6b523a,
};


START_TEST(key_schedule)
{
	int i;
	struct speck64_128_key key;
	struct speck64_128_ctx ctx;

	memcpy(&key, refkey, sizeof(key));

	speck64_128_key_schedule(&ctx, &key);
	ck_assert_mem_eq(ref_rk, ctx.round_keys, sizeof(ctx.round_keys));
}
END_TEST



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

	tcase_add_test(tc, key_schedule);
	tcase_add_test(tc, encrypt_decrypt);

	return tc;
}
