/*
 * @mindmaze_header@
 */
#ifndef SPECK_H
#define SPECK_H

#include <stdint.h>


#define SPECK64_128_NROUND      27



struct speck64_128_ctx {
	uint32_t round_keys[SPECK64_128_NROUND];
};

struct speck64_128_key {
	uint32_t data[4];
};

void speck64_128_key_schedule(struct speck64_128_ctx* ctx,
                              const struct speck64_128_key* key);
uint64_t speck64_128_encrypt(const struct speck64_128_ctx* ctx, uint64_t in);
uint64_t speck64_128_decrypt(const struct speck64_128_ctx* ctx, uint64_t in);


#endif /* SPECK_H */
