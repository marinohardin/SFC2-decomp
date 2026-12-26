//	unsorted/fn_006ccb20_record.h: the record 0x006ccb20 fills.
// Evidence:  calls (original name and file unknown)
// The including file includes winsock.h or winsock2.h first.

#if !defined( fn_006ccb20_record_h )
#define fn_006ccb20_record_h

// HYPOTHESIS: a reporting record of 0xf0 bytes: the socket twice, two names, four values
// passed in, state words, the bound port and a flag.
struct fn_006ccb20_record
{
	SOCKET field_00;
	SOCKET field_04;
	char field_08[0x40];
	char field_48[0x80];
	unsigned long field_c8;
	unsigned long field_cc;
	unsigned long field_d0;
	unsigned long field_d4;
	unsigned long field_d8;
	int field_dc;
	int field_e0;
	int field_e4;
	char field_e8;
	unsigned long field_ec;
};

#endif
