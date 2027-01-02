//	nAsyncMapProcedures__tMoveAIs.h
//
//	Name from the exe's RTTI (.?AVtMoveAIs@nAsyncMapProcedures@@), whose base is
//	nSwitch::tAsyncProcedure. Vftable 0x007b3f5c: the scalar deleting destructor 0x005ae56b in
//	slot 0 and 0x005af179 in slot 4 (vfunction5, the procedure's start); the other slots are
//	tAsyncProcedure's. Destructor 0x005ae587.
//
#if !defined( nAsyncMapProcedures__tMoveAIs_h )
#define nAsyncMapProcedures__tMoveAIs_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tMoveAIRequest.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tServCharacter.h"

#include <vector>
#include "unsorted/fn_005bb6fc_elem.h"

class fn_005af139_object;
class fn_005b776b_owner;

// HYPOTHESIS: the element of the vector at +0x44, 0x20 bytes. Its destructor (0x005bb6fc) is
// that of a struct whose one destructible member is a tHexPoint at +4; the name and the other
// members are not recovered.
struct fn_005bb6fc_element
{
	// HYPOTHESIS: the assignment at 0x005afa7b is taken to be this element's: the same head and
	// tHexPoint at +4, and two words that end at 0x20.
	fn_005bb6fc_element &operator=( const fn_005bb6fc_element &other );

	int32 field_00;
	tHexPoint field_04;
	int32 field_18[2];
};

// MATCH-ONLY: the library's destroy of an element calls the destructor by the name 0x005bb6fc is claimed
// under, on the class of another vector's element; the exe keeps the one body for both.
template<> inline void std::allocator<fn_005bb6fc_element>::destroy( fn_005bb6fc_element* _P )
{
	( (fn_005bb6fc_elem*)_P )->FUN_005bb6fc();
}

namespace nAsyncMapProcedures { class tMoveAIs : public nSwitch::tAsyncProcedure
{
public:
	// STARFLEETOP 0x005ae434. HYPOTHESIS: the parameter follows the sibling procedures of this
	// namespace; tMapRelayS's factory 0x005c1639 passes its +0xd4.
	tMoveAIs( void* ctlr );
	virtual ~tMoveAIs();
	virtual void vfunction5();
	// HYPOTHESIS: the callbacks for the messages the constructor registers, 16 to 19.
	void fn_005ae5ec( const nDataStore::tBuffer* buffer );
	void fn_005ae6ac( const nDataStore::tBuffer* buffer );
	void fn_005ae831( const nDataStore::tBuffer* buffer );
	// 0x005aeb78. The name is from the text it logs ("tMoveAIs::OnBattleProcessed did not get
	// back a success when requesting to process battles").
	void OnBattleProcessed( const nDataStore::tBuffer* buffer );
	// HYPOTHESIS: a member; OnBattleProcessed calls it on this object.
	void fn_005aea1f();
	// HYPOTHESIS: a member; 0x005ae831 calls it on this object.
	void fn_005aedc3();
	// HYPOTHESIS: a member; 0x005aedc3 calls it on this object with a hex and its entries.
	void fn_005aec54( const tHexPoint& location, std::vector<fn_005af139_object>& entries );

protected:
	std::vector<fn_005bb6fc_element> field_44;
	// HYPOTHESIS: the constructor's argument, on which it calls 0x005b776b.
	fn_005b776b_owner* field_54;
	std::vector<tServCharacter> field_58;
	nStoredProcedureArguments::tMoveAIRequest field_68;
	// HYPOTHESIS: the value 0x005c4290 returns.
	int field_80;
	std::vector<tHexPoint> field_84;
}; }

// HYPOTHESIS: the size; the members are the ones the destructor (0x005ae587) destroys.
typedef char nAsyncMapProcedures_tMoveAIs_size_is_0x94[ sizeof( nAsyncMapProcedures::tMoveAIs ) == 0x94 ? 1 : -1 ];

#endif
