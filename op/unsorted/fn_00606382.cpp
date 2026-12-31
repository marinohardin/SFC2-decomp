#include <string>
#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x00606355
void fn_00606355()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x00c3a3a8; its name is not known.
// FUNCTION: STARFLEETOP 0x00606366
tMatrix g_00c3a3a8;

// HYPOTHESIS: a global std::string at 0x00c3a398; its name is not known.
// FUNCTION: STARFLEETOP 0x006063c1
// FUNCTION: STARFLEETOP 0x006063b5
// FUNCTION: STARFLEETOP 0x00606382
std::string g_00c3a398 = "StarfleetCommand2";

// HYPOTHESIS: a stand-in; the guarded destructor shows a static member, of a class not known.
class g_00c3a388_Owner
{
public:
	static std::string g_00c3a388;
};

#include "unsorted/g_00c3a370_Owner.h"

// HYPOTHESIS: a static std::string member at 0x00c3a388; its class and name are not known.
// FUNCTION: STARFLEETOP 0x00606417
// FUNCTION: STARFLEETOP 0x0060640b
// FUNCTION: STARFLEETOP 0x006063d8
std::string g_00c3a388_Owner::g_00c3a388 = "8014-c119-a892-74d2";
// HYPOTHESIS: a static std::string member at 0x00c3a370; its class and name are not known.
// FUNCTION: STARFLEETOP 0x0060647d
// FUNCTION: STARFLEETOP 0x00606471
// FUNCTION: STARFLEETOP 0x0060643e
std::string g_00c3a370_Owner::g_00c3a370 = "BogusInABigWay1234567890";

#include "unsorted/nAsyncClientSecurityProcedures__tInitialize.h"
#include "Common/MemberCallback.h"

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// FUNCTION: STARFLEETOP 0x0060649a
nAsyncClientSecurityProcedures::tInitialize::tInitialize( void* relay )
	: field_44( relay )
{
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_006065e3 ) );
	fn_00718f10( 1, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_0060668e ) );
	fn_00718f10( 2, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_0060690e ) );
	fn_00719050();
	fn_006069d2();
}
