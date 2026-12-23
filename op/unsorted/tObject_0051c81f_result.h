//	tObject_0051c81f_result.h: the 16 bytes 0x0051c81f returns by value.
// Evidence:  0x0051f602 and 0x0051c2a0 (original name and file unknown)

#ifndef tObject_0051c81f_result_h
#define tObject_0051c81f_result_h 1

// HYPOTHESIS: the 16 bytes 0x0051c81f returns by value (it copies four dwords from a local
// through its hidden result pointer and returns with ret 0x14); 0x0051f602 reads only the first,
// as a target ID. 0x0051c2a0 reads the second as a team, passes the third to the command it
// builds and tests the fourth as a byte.
struct tObject_0051c81f_result
{
	int field_0x0;                          // +0x0
	int field_0x4;                          // +0x4
	int field_0x8;                          // +0x8
	bool field_0xc;                         // +0xc
};

#endif	// tObject_0051c81f_result_h
