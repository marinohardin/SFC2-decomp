#include <string>
#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nSwitch
{

	// Name from the exe's RTTI (.?AVtGetConnectionIP@nSwitch@@).
	class tGetConnectionIP : public tRequestWithResponse
	{
	public:
		// Name from the exe's RTTI. Not derived from nSwitch::tResponse: the constructor calls
		// tStreamable's directly.
		class tResponse : public nDataStore::tStreamable
		{
		public:
			tResponse();
			// The destructor is the compiler's own (0x007147a0, in another unit); the original's
			// deleting destructor is written out below.
			tResponse* scalar_deleting_destructor( unsigned char flags );

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			// HYPOTHESIS: written and read by the two virtuals (0x00726330, 0x00726570) with the
			// string at 0x10; neither is rebuilt yet.
			int32 m_0c;
			std::string m_10;
		};
	};

// FUNCTION: STARFLEETOP 0x00726160
tGetConnectionIP::tResponse::tResponse() :
	tStreamable( 0 )
{
}

// FUNCTION: STARFLEETOP 0x007261a0
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member; tResponse declares no destructor, so the compiler's own
// (0x007147a0, which has no source line either) is called, then the object is deleted when
// bit 0 of the flag is set.
tGetConnectionIP::tResponse* tGetConnectionIP::tResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tResponse::~tResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};
