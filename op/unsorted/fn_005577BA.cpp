#include "unsorted/nStoredProcedureArguments__tCreateShipsRequest.h"

// The classes are in unsorted/nStoredProcedureArguments__tCreateShipsRequest.h; empty lines keep
// the line numbers.
































// The original declares no destructor: the ones at 0x005577ba and 0x005577fe store no vtable
// pointer.
// FUNCTION: STARFLEETOP 0x005577ba ??1tCreateShipsResponse@tCreateShipsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x005577fe ??1tCreateShipsRequest@nStoredProcedureArguments@@UAE@XZ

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

// The original's constructor at 0x00557aa4, not claimed; the class's vtable and implicit
// destructor are compiled from here.
nStoredProcedureArguments::tCreateShipsRequest::tCreateShipsRequest()
{
}

// The original's default constructor at 0x00557978, not claimed; the response's vtable and
// implicit destructor are compiled from here.
// HYPOTHESIS: the unused argument of tResponse's constructor is 0.
nStoredProcedureArguments::tCreateShipsRequest::tCreateShipsResponse::tCreateShipsResponse()
	: nSwitch::tResponse( 0 )
{
}
