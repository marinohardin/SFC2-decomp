// Unit:      unsorted/fn_005A9544.cpp
// Functions: 0x005a9544 to 0x005a9959, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <sstream>
#include <string>
#include <vector>
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Settings.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/c_005cf073_Object.h"
#include "unsorted/fn_00527afe_Holder.h"
#include "unsorted/fn_005a9959_object.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/nAsyncMapProcedures__tBaseTransitionVictoryPointAdjustment.h"
#include "unsorted/nStoredProcedureArguments__tRequestBaseTransitionVictoryPointAdjustment.h"
#include "unsorted/nStoredProcedureArguments__tRequestChangeHexAttribute__tPlayLoad.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tMetaMapHex.h"

// HYPOTHESIS: the class is not recovered; the function does not use this.
class fn_005a98e1_class
{
public:
	void fn_005a98e1( const tHexPoint& point, fn_005a9959_object* object );
};

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();
// The string inserter (unsorted/fn_00404000.cpp).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );
c_005cf073_Object* fn_005b6e73();
// HYPOTHESIS: 0x005b6f26 gives the name of a base class as the settings' keys spell it. It is a
// member of the object 0x005b6e73 returns that does not use this; it is claimed as a free
// function (unsorted/fn_005B6BD9.cpp).
void* __stdcall fn_005b6f26( long classFlag );
// MATCH-ONLY: that function called as the member it is, the object in ecx and the flag on the
// stack: a structure is never passed in a register.
struct fn_005b6f26_Long
{
	long value;
};
typedef const std::string& (__fastcall *fn_005b6f26_Call)( c_005cf073_Object*, fn_005b6f26_Long );

// HYPOTHESIS: the request's getters share their bodies with other classes' (the linker folded
// them), so each is called through the class that claims it. The names of the locals are guesses
// from the settings' keys; 0x005a98e1 fills the vector with the hexes around the base's.
// FUNCTION: STARFLEETOP 0x005a9544
void nAsyncMapProcedures::tBaseTransitionVictoryPointAdjustment::fn_005a9544( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tRequestBaseTransitionVictoryPointAdjustment request;
	nDataStore::tInput input( buffer );
	input >> request;

	fn_00719050();

	long field_28 = (long)( (fn_00527afe_Holder&)request ).fn_00527afe();
	long baseClass = ( (fn_005e89fd_layout&)request ).fn_005e8f29();
	tHexPoint position( *(const tHexPoint*)( (c_00427db2&)request ).fn_0055e60f() );
	long field_24 = ( (tObject_00525081&)request ).fn_00525081();

	std::string primary = "Primary";
	std::string secondary = "Secondary";
	std::stringstream key;
	long primaryPoints;
	long secondaryPoints;

	std::ostream& stream = key;
	stream << "Score/";
	fn_00404e8a( stream, ( (fn_005b6f26_Call)fn_005b6f26 )( fn_005b6e73(), (fn_005b6f26_Long&)baseClass ) );
	stream << "/Transition/VictoryPoints/";
	fn_005d481f()->GetValue( key.str() + primary, &primaryPoints );
	fn_005d481f()->GetValue( key.str() + secondary, &secondaryPoints );

	nStoredProcedureArguments::tRequestChangeHexAttribute change( 3, field_28,
		nStoredProcedureArguments::tRequestChangeHexAttribute::tPlayLoad( primaryPoints, 1, field_24 ), position );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0xd, &change );

	std::vector< tHexPoint > neighbors;
	( (fn_005a98e1_class*)this )->fn_005a98e1( position, (fn_005a9959_object*)&neighbors );
	for( std::vector< tHexPoint >::iterator hex = neighbors.begin(); hex != neighbors.end(); ++hex )
	{
		nStoredProcedureArguments::tRequestChangeHexAttribute neighborChange( 3, field_28,
			nStoredProcedureArguments::tRequestChangeHexAttribute::tPlayLoad( secondaryPoints, 1, field_24 ), *hex );
		field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0xd, &neighborChange );
	}
}

// HYPOTHESIS: the cast: 0x005a9959 takes the address of the vector; its type is not recovered.
// FUNCTION: STARFLEETOP 0x005a98e1
void fn_005a98e1_class::fn_005a98e1( const tHexPoint& point, fn_005a9959_object* object )
{
	tMetaMapHex hex( false );
	hex.fn_0053a49c( point );
	object->fn_005a9959( (int)&hex.fn_00539ff1( -1, -1 ) );
}

// HYPOTHESIS: the out-of-line element copy construction 0x0042c9c5 (the library's _Construct).
void fn_0042c9c5( tHexPoint* dst, const tHexPoint& src );

// MATCH-ONLY: the library's _Ucopy for 0x005a9959, which calls the copy construction by the name it
// is claimed under.
inline tHexPoint* fn_005a9959_copy( const tHexPoint* first, const tHexPoint* last, tHexPoint* dst )
{
	for( ; first != last; ++dst, ++first )
		fn_0042c9c5( dst, *first );
	return dst;
}

// MATCH-ONLY: the library's vector assignment for hex points, written out as the instance's explicit
// specialization so that it has source lines here.
// FUNCTION: STARFLEETOP 0x005a9959
template<>
std::vector< tHexPoint >& std::vector< tHexPoint >::operator=( const std::vector< tHexPoint >& _X )
{
	if( this == &_X )
		;
	else if( _X.size() <= size() )
	{
		iterator _S = std::copy( _X.begin(), _X.end(), _First );
		_Destroy( _S, _Last );
		_Last = _First + _X.size();
	}
	else if( _X.size() <= capacity() )
	{
		const_iterator _S = _X.begin() + size();
		std::copy( _X.begin(), _S, _First );
		fn_005a9959_copy( _S, _X.end(), _Last );
		_Last = _First + _X.size();
	}
	else
	{
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_First = allocator.allocate( _X.size(), (void*)0 );
		_Last = fn_005a9959_copy( _X.begin(), _X.end(), _First );
		_End = _Last;
	}
	return *this;
}
