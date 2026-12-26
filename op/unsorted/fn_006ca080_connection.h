// The connection record shared by unsorted/fn_006CA000.cpp and unsorted/fn_006CB000.cpp.
#ifndef FN_006CA080_CONNECTION_H
#define FN_006CA080_CONNECTION_H

#include <winsock.h>
#include <stdio.h>

// HYPOTHESIS: a 0x20-byte buffer of a connection; fn_006ca420 releases it, fn_006ca590 resets it.
struct fn_006ca420_buffer
{
	int field_00;
	char *field_04;				// the bytes
	int field_08;				// size of the block
	int field_0c;
	int field_10;
	int field_14;
	int field_18;
	int field_1c;				// set when the block is not this buffer's to delete
};

// HYPOTHESIS: one entry of the connection table, laid out as the functions of both units use it.
struct fn_006ca080_connection
{
	int field_00;				// in use
	int field_04;				// index in the table
	int field_08;
	int field_0c;
	char *field_10;
	char *field_14;
	int field_18;
	unsigned short field_1c;
	char *field_20;
	char *field_24;
	FILE *field_28;
	int field_2c;
	int field_30;
	void (*field_34)(int, int, int, int, int, int, void *);	// progress report
	int (*field_38)(int, int, char *, int, void *);	// called with the result
	void *field_3c;				// passed back to field_38
	SOCKET field_40;
	int field_44;
	fn_006ca420_buffer field_48;
	fn_006ca420_buffer field_68;
	fn_006ca420_buffer field_88;
	fn_006ca420_buffer field_a8;
	unsigned char pad_c8[0x04];
	int field_cc;
	int field_d0;
	int field_d4;
	char *field_d8;
	int field_dc;
	int field_e0;
	int field_e4;
	char *field_e8;
	int field_ec;
	int field_f0;				// set when the reply comes in chunks
	char field_f4[0x0c];		// text of a chunk's size
	int field_100;				// length of that text
	int field_104;				// bytes left in the chunk
	int field_108;				// 0: size line, 1: bytes, 2: line end, 3: last chunk
	int field_10c;
	int field_110;				// set when the socket is closed or has failed
};

#endif
