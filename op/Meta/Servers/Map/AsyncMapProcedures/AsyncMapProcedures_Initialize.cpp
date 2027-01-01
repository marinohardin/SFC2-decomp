// Unit:      Meta/Servers/Map/AsyncMapProcedures/AsyncMapProcedures_Initialize.cpp
// Functions: 0x005aca6f to 0x005aca6f, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/nAsyncMapProcedures__tInitialize.h"
#include "unsorted/tAddressMgr.h"

// The SDK's template body, which Common/MemberCallback.h leaves to the units that instantiate it.
template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// Empty lines keep the validates on the original's lines, 50 and 51.

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005aca63
void fn_005aca63()
{
	atexit( fn_004bd431 );
}












// FUNCTION: STARFLEETOP 0x005aca6f
nAsyncMapProcedures::tInitialize::tInitialize( void* ctlr, void* relay ) :
	field_44( (fn_005b76c9_class*)ctlr ),
	fpMyRelay( (fn_005adca2_class*)relay ),
	field_4c( tAddressMgr::Instance()->fn_005d2d7e() ),
	field_1c8( false ),
	field_1c9( false )
{
	validate( ctlr );
	validate( relay );
	fn_00718f10( 0, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005acd98 ) );
	fn_00718f10( 1, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005ace51 ) );
	fn_00718f10( 2, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005acebc ) );
	fn_00718f10( 3, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005acf64 ) );
	fn_00718f10( 4, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005ad2cd ) );
	fn_00718f10( 5, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005ad450 ) );
	fn_00718f10( 6, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005ad580 ) );
	fn_00718f10( 7, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005ad744 ) );
	fn_00718f10( 8, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005ad831 ) );
	fn_00718f10( 9, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005ad971 ) );
	fn_00718f10( 10, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005ada95 ) );
	fn_00718f10( 11, new tMemberCallback<tInitialize,const nDataStore::tBuffer*>( this, fn_005adbfe ) );
	fn_00719050();
}
