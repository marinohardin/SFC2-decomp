// Unit:      Meta/Servers/Character/CharacterCtlrS.cpp
// Functions: 0x00598b8b to 0x00598b8b, 1 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#define TCHARACTERCTLRS_LOCKED_POINTER
#include "unsorted/tCharacterCtlrS.h"
#include "Common/Exceptions/Validate.h"
#include "Common/MemberCallback.h"
#include "unsorted/fn_005c427c_Owner.h"
#include "unsorted/fn_00599c87_tree.h"
#include "unsorted/tServerStats.h"

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();
// HYPOTHESIS: returns the server's counters; the name is not known.
tServerStats *fn_005d4943();

// The SDK's template constructor, which Common/MemberCallback.h leaves to the units that
// instantiate it.
template< typename tnMemberClass, typename tnResult >
inline tMemberCallback<tnMemberClass,tnResult>::tMemberCallback( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}

// HYPOTHESIS: the tree with the constructor of the library's map, as unsorted/tCastMgr.h has it: an
// allocator byte, a comparison byte and the multi flag at +0x0c.
struct fn_00598b8b_map : public fn_00599c87_tree
{
	struct _Pr {};
	struct _A {};

	fn_00598b8b_map( const _Pr& pred = _Pr(), const _A& al = _A() )
	{
		*(_A*)&m00[0] = al;
		*(_Pr*)&m00[1] = pred;
		*(bool*)&m0c[0] = false;
		fn_00599cfb();
	}
};

// MATCH-ONLY: the casts name the callback's function by the stand-in it is claimed with and the
// settings' function by the class it is claimed on.
// FUNCTION: STARFLEETOP 0x00598b8b
tCharacterCtlrS::tCharacterCtlrS( void* relay ) :
	field_08( fn_005d4c97()->DefaultThreadObjectUse() ),
	field_198( (tCharacterRelayS*)relay ),
	field_304( new fn_00598b8b_map ),
	field_31c( 0 ),
	field_320( 0 )
{
	typedef tMemberCallback< tCharacterCtlrS, nSwitch::tAddress::tStatusChangeInfo > tStatusCallback;

#line 40
	validate( relay );
#line 58 "CharacterCtlrS.cpp"

	( (fn_005c427c_Owner*)&field_1c )->fn_0059b8c6();
	field_31c = new tStatusCallback( this, reinterpret_cast< tStatusCallback::iMemberFunction >( &tCharacterCtlrS::fn_005995c8 ) );
	field_324 = fn_005d4943()->fn_005d4a81();
	*field_324.field_0.get() = 0;
}
