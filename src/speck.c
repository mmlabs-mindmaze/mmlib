/*
 * @mindmaze_header@
 */
#if HAVE_CONFIG_H
# include <config.h>
#endif

#include "speck.h"
#include <stdint.h>


/**
 * DOC: SPECK 64/128
 *
 * Speck is part of a family of lightweight block ciphers publicly released by
 * the National Security Agency (NSA) in June 2013. The agency anticipated some
 * agencies in the US federal government would need a cipher that would operate
 * well on a diverse collection of Internet of Things devices while maintaining
 * an acceptable level of security.
 *
 * Speck supports a variety of block and key sizes. A block is always two
 * words, but the words may be 16, 24, 32, 48 or 64 bits in size. The
 * corresponding key is 2, 3 or 4 words. The round function consists of two
 * rotations, adding the right word to the left word, xoring the key into the
 * left word, then xoring the left word into the right word. The number of
 * rounds depends on the parameters selected.
 *
 * For Speck 64/128, the block size is 64 bits long, the key 128 bits and the
 * number of rounds is 27.
 *
 * References:
 *  - https://nsacyber.github.io/simon-speck/implementations/ImplementationGuide1.1.pdf
 *  - Wikipedia contributors. (2026, November 27). Speck (cipher). In
 *    Wikipedia, The Free Encyclopedia. Retrieved 20:17, December 9, 2026, from
 *    https://en.wikipedia.org/w/index.php?title=Speck_(cipher)&oldid=1388249550
 */

#define ROR32(x, r) (((x) >> (r)) | ((x) << (32 - (r))))
#define ROL32(x, r) (((x) << (r)) | ((x) >> (32 - (r))))


static
void speck64_round(uint32_t *x, uint32_t *y, uint32_t k)
{
	*x = ROR32(*x, 8);
	*x += *y;
	*x ^= k;
	*y = ROL32(*y, 3);
	*y ^= *x;
}


static
void speck64_inv_round(uint32_t *x, uint32_t *y, uint32_t k)
{
	*y ^= *x;
	*y = ROR32(*y, 3);
	*x ^= k;
	*x -= *y;
	*x = ROL32(*x, 8);
}


LOCAL_SYMBOL
void speck64_128_key_schedule(struct speck64_128_ctx* ctx,
                              const struct speck64_128_key* key)
{
	int i;
	uint32_t D = key->data[3];
	uint32_t C = key->data[2];
	uint32_t B = key->data[1];
	uint32_t A = key->data[0];

	for (i = 0; i < SPECK64_128_NROUND;) {
		ctx->round_keys[i] = A;
		speck64_round(&B, &A, i++);
		ctx->round_keys[i] = A;
		speck64_round(&C, &A, i++);
		ctx->round_keys[i] = A;
		speck64_round(&D, &A, i++);
	}
}


LOCAL_SYMBOL
uint64_t speck64_128_encrypt(const struct speck64_128_ctx* ctx, uint64_t in)
{
	int i;
	uint32_t ct0 = in & 0xFFFFFFFF;
	uint32_t ct1 = in >> 32;

	for(i = 0 ; i < SPECK64_128_NROUND; i++)
		speck64_round(&ct1, &ct0, ctx->round_keys[i]);

	return ((uint64_t)ct1 << 32) | ct0;
}


LOCAL_SYMBOL
uint64_t speck64_128_decrypt(const struct speck64_128_ctx* ctx, uint64_t in)
{
	int i;
	uint32_t ct0 = in & 0xFFFFFFFF;
	uint32_t ct1 = in >> 32;

	for(i = SPECK64_128_NROUND - 1; i >= 0; i--)
		speck64_inv_round(&ct1, &ct0, ctx->round_keys[i]);

	return ((uint64_t)ct1 << 32) | ct0;
}
