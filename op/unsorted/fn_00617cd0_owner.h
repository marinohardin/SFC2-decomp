//	fn_00617cd0_owner.h: the session record 0x00617bc0 reads and 0x00617cd0 fills, and their class.

#ifndef fn_00617cd0_owner_h
#define fn_00617cd0_owner_h

#include <windows.h>

class tNetSessionBase;

// HYPOTHESIS: the owner is not known. 0x00617cd0 fills four longs of its first argument's
// record (+0x40 to +0x4c) from a byte buffer through 0x00617d50, which does not use this.
// Its size and the fields 0x00617bc0 reads fit DirectPlay's DPSESSIONDESC2.
struct fn_00617cd0_Record
{
	long f0;
	unsigned long f4;	// HYPOTHESIS: the session's flags
	GUID f8;	// HYPOTHESIS: the session's id
	GUID f18;
	unsigned long f28;	// HYPOTHESIS: the most players
	unsigned long f2c;	// HYPOTHESIS: the current players
	const char* f30;	// HYPOTHESIS: the session's name
	const char* f34;
	long f38;
	long f3c;
	long f40;
	long f44;
	long f48;
	long f4c;
};

// HYPOTHESIS: 0x00617bc0 does not use this either; it is taken to be a member because it sits beside
// the two that are.
class fn_00617cd0_owner
{
public:

	void fn_00617bc0( const fn_00617cd0_Record* pRecord, tNetSessionBase** ppObject );
	long fn_00617cd0( fn_00617cd0_Record* pRecord, const char* pData, int size );
	void fn_00617d50( long* pValue, int* pLeft, const void* pData );
};

#endif // fn_00617cd0_owner_h
