//	fn_0042d5ff_owner.h: the object at 0x008f5340.
// Evidence:  0x0042d5ff calls tCRC32::CalcFileCRC on this.

#ifndef fn_0042d5ff_owner_h
#define fn_0042d5ff_owner_h 1

#include "Common/Crypto/CRC32.h"

// HYPOTHESIS: the class of the object at 0x008f5340 is not known. It derives from tCRC32 or has
// one first; it keeps a file's checksum at +0x424, 0xdeadbeef until computed.
class fn_0042d5ff_owner : public tCRC32
{
public:
	int fn_0042d5ff();

	char field_0x404[0x20];
	int field_0x424;
};

#endif	// fn_0042d5ff_owner_h
