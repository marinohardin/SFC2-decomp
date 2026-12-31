//	WONAPI__GetMOTDOp.h: WONAPI::GetMOTDOp, shared by WonLogon.cpp and fn_006E5000.cpp.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__GetMOTDOp_h
#define WONAPI__GetMOTDOp_h 1

#include "unsorted/WONAPI__AsyncOpWithTracker.h"

class fn_006e5350_object;

// Names from the exe's RTTI, which derives this class from AsyncOpWithTracker; 0x005d5b53 allocates
// 0xc4 bytes.
// HYPOTHESIS: the constructor's parameter; only that it is the address of an object is known.
namespace WONAPI { class GetMOTDOp : public WONAPI::AsyncOpWithTracker
	{
	public:
		GetMOTDOp( const void* param_1 );	// 0x006e4ff0
		bool fn_006e5410( fn_006e5350_object* download, int index );

	private:
		char field_80[ 0xc4 - 0x80 ];
	};
}

#endif	// WONAPI__GetMOTDOp_h
