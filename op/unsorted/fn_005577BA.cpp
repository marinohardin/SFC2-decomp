#include "unsorted/nStoredProcedureArguments__tCreateShipsRequest.h"
#include "unsorted/nSwitch__tAddress.h"
// The classes are in unsorted/nStoredProcedureArguments__tCreateShipsRequest.h; empty lines keep
// the line numbers.
#include "unsorted/tMetaSpecLoader.h"

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005577ae _$E17
fn_004bd431_Object g_005577ae_object;


























// The original declares no destructor: the ones at 0x005577ba and 0x005577fe store no vtable
// pointer.
// FUNCTION: STARFLEETOP 0x005577ba ??1tCreateShipsResponse@tCreateShipsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005577fe ??1tCreateShipsRequest@nStoredProcedureArguments@@UAE@XZ

// MATCH-ONLY: the library's _Ucopy, calling the construct helper by the name the tree gives it.
void fn_005578e5(tMetaSpecLoader::tCreateShipParams* _P, int _V);

inline fn_005578b0_Element* fn_00557842_ucopy( const fn_005578b0_Element* _F, const fn_005578b0_Element* _L,
	fn_005578b0_Element* _P )
{
	for( ; _F != _L; ++_P, ++_F )
		fn_005578e5( (tMetaSpecLoader::tCreateShipParams*)_P, (int)_F );
	return _P;
}

// HYPOTHESIS: the library vector's copy constructor, written out on the class's layout.
// FUNCTION: STARFLEETOP 0x00557842
fn_005578b0_Vector::fn_005578b0_Vector( const fn_005578b0_Vector& other )
{
	m00 = other.m00;
	m04 = std::allocator<fn_005578b0_Element>().allocate( other.m04 == 0 ? 0 : other.m08 - other.m04, (void*)0 );
	m08 = fn_00557842_ucopy( other.m04, other.m08, m04 );
	m0c = m08;
}

// FUNCTION: STARFLEETOP 0x005578b0
void fn_005578b0_Vector::fn_005578b0()
{
	fn_005578b0_Element* end = m08;
	for (fn_005578b0_Element* p = m04; p != end; p++)
		p->~fn_005578b0_Element();
	operator delete(m04);
	m04 = 0;
	m08 = 0;
	m0c = 0;
}

#include <new>

#include "unsorted/tMetaSpecLoader.h"
// The class is in unsorted/tMetaSpecLoader.h; empty lines keep the line numbers.




















// HYPOTHESIS: the library allocator's construct() instantiation for tCreateShipParams.
// FUNCTION: STARFLEETOP 0x005578e5
void fn_005578e5(tMetaSpecLoader::tCreateShipParams* _P, int _V)
{
	new ((void*)_P) tMetaSpecLoader::tCreateShipParams(_V);
}

// HYPOTHESIS: this is the compiler's copy constructor, hence inline; the symbol table gives its
// argument as an int, which holds the source object's address.
// FUNCTION: STARFLEETOP 0x00557912
inline tMetaSpecLoader::tCreateShipParams::tCreateShipParams(int param_1)
	: nDataStore::tStreamable(*(const tCreateShipParams*)param_1),
	field_0c(((const tCreateShipParams*)param_1)->field_0c),
	field_10(((const tCreateShipParams*)param_1)->field_10),
	field_14(((const tCreateShipParams*)param_1)->field_14),
	field_18(((const tCreateShipParams*)param_1)->field_18),
	field_1c(((const tCreateShipParams*)param_1)->field_1c),
	field_20(((const tCreateShipParams*)param_1)->field_20)
{
}

// The class's vtable and implicit destructor are compiled from its constructor, 0x00557aa4,
// defined at the end of this file.




// The response's vtable and implicit destructor are compiled from here.
// HYPOTHESIS: the unused argument of tResponse's constructor is 0.
namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00557978
tCreateShipsRequest::tCreateShipsResponse::tCreateShipsResponse()
	: nSwitch::tResponse( 0 )
{
}

};

#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x005579c7 ??_GtCreateShipsResponse@tCreateShipsRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x005579e3
tCreateShipsRequest::tCreateShipsResponse::tCreateShipsResponse( const tCreateShipsRequest* pRequest, const std::vector<nDatabase::tID>& ids )
	// HYPOTHESIS: tResponse's argument, declared int32, is the request answered.
	: nSwitch::tResponse( reinterpret_cast<int32>( pRequest ) ),
	field_10( ids ),
	// HYPOTHESIS: the getter is shared with tSellShipRequest (identical code folded).
	field_20( reinterpret_cast<const tSellShipRequest*>( pRequest )->fn_0055e613() )
{
}

// FUNCTION: STARFLEETOP 0x00557aa4
tCreateShipsRequest::tCreateShipsRequest()
{
}

// FUNCTION: STARFLEETOP 0x00557aee ??_GtCreateShipsRequest@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00557b0a
tCreateShipsRequest::tCreateShipsRequest( tSmartPtr<nSwitch::tAddress> address, int32 param_2, int32u param_3, fn_005578b0_Vector params, nDatabase::tID id )
	: nSwitch::tRequestWithResponse( address, param_2 ),
	field_18( param_3 ),
	field_1c( id ),
	field_2c( params )
{
}

};
