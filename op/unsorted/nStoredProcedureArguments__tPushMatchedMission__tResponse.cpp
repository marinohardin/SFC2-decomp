#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tAddressMgr.h"

// MATCH-ONLY: the original's smart pointer default constructors are inline (SmartPtr.h only
// declares them).
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() :
	fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

namespace nStoredProcedureArguments
{

	// Name from the exe's RTTI (.?AVtPushMatchedMission@nStoredProcedureArguments@@).
	class tPushMatchedMission : public nSwitch::tRequestWithResponse
	{
	public:
		// Name from the exe's RTTI. Not derived from nSwitch::tResponse: the constructor calls
		// tStreamable's directly.
		class tResponse : public nDataStore::tStreamable
		{
		public:
			tResponse();
			// The destructor is the compiler's own; the original's deleting destructor is
			// written out below.
			tResponse* scalar_deleting_destructor( unsigned char flags );

			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

			bool m_0c;
			tSmartPtr<tObject_005d3679> m_10;
			int32 m_14;
			nDatabase::tID m_18;
		};
	};

// FUNCTION: STARFLEETOP 0x00551189
tPushMatchedMission::tResponse::tResponse() :
	tStreamable( 0 )
{
}

// FUNCTION: STARFLEETOP 0x005511ca
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member; tResponse declares no destructor, so the compiler's own
// (0x005511e6, which has no source line either) is called, then the object is deleted when
// bit 0 of the flag is set.
tPushMatchedMission::tResponse* tPushMatchedMission::tResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tResponse::~tResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

};
