//	fn_0042d5ff_owner.h: the object at 0x008f5340.
// Evidence:  0x0042d5ff calls tCRC32::CalcFileCRC on this.

#ifndef fn_0042d5ff_owner_h
#define fn_0042d5ff_owner_h 1

#include <map>
#include <string>

#include "Common/Crypto/CRC32.h"

// HYPOTHESIS: the class of the object at 0x008f5340 is not known. It derives from tCRC32 or has
// one first; it keeps a file's checksum at +0x424, 0xdeadbeef until computed.
class fn_0042d5ff_owner : public tCRC32
{
public:
	int fn_0042d5ff();
	bool fn_0042d67b();
	// HYPOTHESIS: the size of the model with the file name, from assets/models/model.siz.
	float fn_0042d6ec( std::string name );

	char field_0x404[0xc];
	std::map< std::string, float > field_0x410;
	int field_0x424;
};

#endif	// fn_0042d5ff_owner_h
