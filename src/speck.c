/*
 * @mindmaze_header@
 */
#if HAVE_CONFIG_H
# include <config.h>
#endif

#include "speck.h"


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

#define NROUND	27


LOCAL_SYMBOL
void speck64_128_key_schedule(uint32_t K[], uint32_t rk[])
{
	uint32_t i,D=K[3],C=K[2],B=K[1],A=K[0];

	for(i=0;i<27;) {
		rk[i]=A; ER32(B,A,i++);
		rk[i]=A; ER32(C,A,i++);
		rk[i]=A; ER32(D,A,i++);
	}
}


LOCAL_SYMBOL
void speck64_128_encrypt(uint32_t Pt[],uint32_t Ct[],uint32_t rk[])
{
	int i;

	Ct[0]=Pt[0];
	Ct[1]=Pt[1];

	for(i = 0 ; i < NROUND; i++)
		ER32(Ct[1], Ct[0], rk[i]);
}


LOCAL_SYMBOL
void speck64_128_decrypt(uint32_t Pt[],uint32_t Ct[],uint32_t rk[])
{
	int i;

	Pt[0]=Ct[0];
	Pt[1]=Ct[1];
	
	for( i = NROUND-1; i >= 0; i--)
		DR32(Pt[1],Pt[0],rk[i--]);
}
