#define DATASTORE_OUT_OF_LINE_WRITE	// MATCH-ONLY: the original calls the out-of-line operator<<( const std::string& ) (0x0042a116)
#define DATASTORE_OUT_OF_LINE_READ_STRING	// MATCH-ONLY: the original calls the out-of-line operator>>( std::string& ) (0x0042a397)
#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: the original calls the out-of-line copy of tInput::Get (0x0042a309)
#include <string>
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tMissionCompleteResults.h"

// Name from the exe's RTTI (.?AVtReadyToPlayRequest@nStoredProcedureArguments@@). The namespace
// opens on the line of the class so that the manifest qualifies it: another unit declares a
// tReadyToPlayRequest of its own outside the namespace.
namespace nStoredProcedureArguments { class tReadyToPlayRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tResponse;
	};

	// Name from the exe's RTTI. Not derived from nSwitch::tResponse: the constructor calls
	// tStreamable's directly. Defined outside tReadyToPlayRequest so that the manifest reads the
	// qualified name.
	class tReadyToPlayRequest::tResponse : public nDataStore::tStreamable
	{
	public:
		tResponse();
		// The destructor is the compiler's own; the original's deleting destructor is written
		// out below.
		tResponse* scalar_deleting_destructor( unsigned char flags );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: a member of tResponse, from the offsets it reads; no symbol names it.
		void fn_00551605();

		nDatabase::tID m_0c;
		std::string m_1c;
		bool m_2c;
		tMissionCompleteResults m_30;
	};

// FUNCTION: STARFLEETOP 0x0055141f
nStoredProcedureArguments::tReadyToPlayRequest::tResponse::tResponse() :
	tStreamable( 0 )
{
}

// FUNCTION: STARFLEETOP 0x00551478
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member; tResponse declares no destructor, so the compiler's own
// (0x00551494, which has no source line either) is called, then the object is deleted when
// bit 0 of the flag is set.
nStoredProcedureArguments::tReadyToPlayRequest::tResponse* nStoredProcedureArguments::tReadyToPlayRequest::tResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tResponse::~tResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x00551605
void nStoredProcedureArguments::tReadyToPlayRequest::tResponse::fn_00551605()
{
	if( !m_2c )
	{
		std::vector< tObject_0053d20b >::iterator it = m_30.m_20.begin();
		while( it != m_30.m_20.end() )
		{
			// HYPOTHESIS: the element holds a tID at 0x10 (fPad_04[3]); the shared header does
			// not declare it yet.
			if( *reinterpret_cast< const nDatabase::tID* >( &it->fPad_04[3] ) != m_0c )
				it = m_30.m_20.erase( it );
			else
				++it;
		}
	}
}

// FUNCTION: STARFLEETOP 0x00551641
void nStoredProcedureArguments::tReadyToPlayRequest::tResponse::StreamOut( nDataStore::tOutput& output ) const
{
	output << m_0c << m_1c << m_2c << m_30;
}

// FUNCTION: STARFLEETOP 0x0055168a
void nStoredProcedureArguments::tReadyToPlayRequest::tResponse::StreamIn( nDataStore::tInput& input )
{
	input >> m_0c >> m_1c >> m_2c >> m_30;
}

};
