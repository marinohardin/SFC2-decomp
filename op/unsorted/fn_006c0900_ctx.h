#ifndef UNSORTED_FN_006C0900_CTX_H
#define UNSORTED_FN_006C0900_CTX_H

// HYPOTHESIS: an 88-byte digest context (four state words, a two-word bit count and a
// 64-byte block buffer), as its users (0x006c0900, 0x006c09e0) show.
struct fn_006c0900_ctx
{
	unsigned long state[4];
	unsigned long count[2];
	unsigned char buffer[64];
};

#endif
