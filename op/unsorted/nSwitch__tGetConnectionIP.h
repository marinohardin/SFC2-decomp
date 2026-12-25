//	nSwitch__tGetConnectionIP.h: the request and its response; names from the RTTI.

#ifndef nSwitch__tGetConnectionIP_h
#define nSwitch__tGetConnectionIP_h 1

#include <string>
#include "unsorted/nSwitch__tRequestWithResponse.h"

// Name from the exe's RTTI (.?AVtGetConnectionIP@nSwitch@@).
namespace nSwitch { class tGetConnectionIP : public tRequestWithResponse
	{
	public:
		class tResponse;
	};
}

// Name from the exe's RTTI. Not derived from nSwitch::tResponse: the constructor calls
// tStreamable's directly.
namespace nSwitch { class tGetConnectionIP::tResponse : public nDataStore::tStreamable
	{
	public:
		tResponse();
		// The destructor is the compiler's own (0x007147a0, in another unit); the original's
		// deleting destructor is written out in unsorted/nSwitch__tGetConnectionIP__tResponse.cpp.
		tResponse* scalar_deleting_destructor( unsigned char flags );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: written and read by the two virtuals (0x00726330, 0x00726570) with the
		// string at 0x10; neither is rebuilt yet.
		int32 m_0c;
		std::string m_10;
	};
}

#endif	// nSwitch__tGetConnectionIP_h
