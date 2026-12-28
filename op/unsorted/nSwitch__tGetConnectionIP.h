//	nSwitch__tGetConnectionIP.h: the request and its response; names from the RTTI.

#ifndef nSwitch__tGetConnectionIP_h
#define nSwitch__tGetConnectionIP_h 1

#include <string>
#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tAddress.h"

// Name from the exe's RTTI (.?AVtGetConnectionIP@nSwitch@@). Both constructors call
// tStreamable's directly and build an address at +0xc.
namespace nSwitch { class tGetConnectionIP : public nDataStore::tStreamable
	{
	public:
		class tResponse;

		tGetConnectionIP();	// 0x007267f0
		// HYPOTHESIS: the types of the last two arguments and of the members that keep them.
		tGetConnectionIP( const tAddress& address, int32 param_2, int32 param_3 );	// 0x00726760
#ifdef GET_CONNECTION_IP_DESTRUCTOR	// MATCH-ONLY: the compiler's own (0x00714750), declared for the unit that calls it
		virtual ~tGetConnectionIP();
#endif

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		tAddress field_0c;
		int32 field_54;
		int32 field_58;
	};
}

// Name from the exe's RTTI. Not derived from nSwitch::tResponse: the constructor calls
// tStreamable's directly.
namespace nSwitch { class tGetConnectionIP::tResponse : public nDataStore::tStreamable
	{
	public:
		tResponse();
		// HYPOTHESIS: 0x007261c0; the request's handler (0x00714570) passes the request's last
		// member and the text of a connection.
		tResponse( int32 param_1, const std::string& param_2 );
		// The destructor is the compiler's own (0x007147a0, in another unit); the original's
		// deleting destructor is written out in unsorted/nSwitch__tGetConnectionIP__tResponse.cpp.
		tResponse* scalar_deleting_destructor( unsigned char flags );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// Read by StreamIn (0x00726570) before the string at 0x10. HYPOTHESIS: signed; StreamOut
		// (0x00726330) is not rebuilt yet.
		int32 m_0c;
		std::string m_10;
	};
}

#endif	// nSwitch__tGetConnectionIP_h
