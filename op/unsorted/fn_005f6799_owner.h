//	fn_005f6799_owner.h: the class 0x005f6799 is called on.

#ifndef fn_005f6799_owner_h
#define fn_005f6799_owner_h 1

#include <vector>

#include "Common/BaseTypes.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/SingleAccessWrapper.h"

// HYPOTHESIS: the relay the procedure was built with; its class is not identified.
class fn_005f6799_owner
{
public:
	void fn_005f6799();

	// HYPOTHESIS: the offsets 0x005f6799 reads; they are tMetaClientSupplyDockPanel's. The wrappers'
	// element is the one the folded Lock (0x0042c709) is claimed with, not the original's.
	int8u	field_00[0xb8];
	tOptex	field_b8;
	int8u	field_cc[0x150 - 0xcc];
	tSingleAccessWrapper< std::vector< int > >	field_150;
	int8u	field_168[0x16c - 0x168];
	tSingleAccessWrapper< std::vector< int > >	field_16c;
	tSingleAccessWrapper< std::vector< int > >	field_184;
	tSingleAccessWrapper< std::vector< int > >	field_19c;
	tSingleAccessWrapper< std::vector< int > >	field_1b4;
};

#endif	// fn_005f6799_owner_h
