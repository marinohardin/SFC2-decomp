#include "Switch/AsyncProcedure.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

// Name from the exe's RTTI (.?AVtInitialize@nAsyncClientPlayerListProcedures@@).
namespace nAsyncClientPlayerListProcedures { class tInitialize : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tInitialize();
		// The parameter name is from the validate( relay ) text; its type is not known.
		tInitialize( void* relay );
		// HYPOTHESIS: the callbacks for the two messages the constructor registers, 0 and 1.
		void fn_00601fec( const nDataStore::tBuffer* buffer );
		void fn_006020f9( const nDataStore::tBuffer* buffer );

	protected:
		void* fRelay;
	};
}

using namespace nAsyncClientPlayerListProcedures;

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validate on the original's line, 39.



// FUNCTION: STARFLEETOP 0x00601f08
nAsyncClientPlayerListProcedures::tInitialize::tInitialize( void* relay ) :
	fRelay( relay )
{

	validate( relay );
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_00601fec ) );
	fn_00718f10( 1, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_006020f9 ) );
	fn_00719050();
}

// FUNCTION: STARFLEETOP 0x00601fc5
// FUNCTION: STARFLEETOP 0x00601fe1
tInitialize::~tInitialize()
{
}
