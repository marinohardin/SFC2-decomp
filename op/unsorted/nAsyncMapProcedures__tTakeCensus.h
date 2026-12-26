//	nAsyncMapProcedures__tTakeCensus.h
//
//	Name from the exe's RTTI (.?AVtTakeCensus@nAsyncMapProcedures@@), whose base is
//	nSwitch::tAsyncProcedure. Vftable 0x007b4100: the scalar deleting destructor 0x005b3825 in
//	slot 0 and 0x005b40e8 in slot 4 (vfunction5, the procedure's start); the other slots are
//	tAsyncProcedure's. Destructor 0x005b3841.
//
#if !defined( nAsyncMapProcedures__tTakeCensus_h )
#define nAsyncMapProcedures__tTakeCensus_h

#include "Switch/AsyncProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/nAsyncMapProcedures__tCreateBaseAIs.h"
#include "unsorted/nStoredProcedureArguments__tTakeCensusRequest.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tServCharacter.h"

#include <vector>

class fn_005bbbcb_Object;

namespace nAsyncMapProcedures { class tTakeCensus : public nSwitch::tAsyncProcedure
{
public:
	// HYPOTHESIS: the parameter is the map relay's +0xd4, as for the sibling procedures.
	tTakeCensus( void* ctlr );
	virtual ~tTakeCensus();
	virtual void vfunction5();
	// The handlers of message kinds 15 and 16, which the constructor registers.
	void fn_005b38c4( const nDataStore::tBuffer* buffer );
	void fn_005b39c1( const nDataStore::tBuffer* buffer );
	// HYPOTHESIS: the parameters' meaning: the wanted and the present number of characters of an
	// empire; true when some are missing.
	bool fn_005b3a55( int wanted, int present, int value );
	void fn_005b3ad5();
	void fn_005b3d32( int value, int count );
	// HYPOTHESIS: adds count characters of that empire to the vector at +0x78 (not rebuilt yet).
	void fn_005b3dd4( int value, int count );
	void fn_005b4142();

protected:
	// HYPOTHESIS: the members are the ones the destructor (0x005b3841) destroys; the gaps are
	// not recovered.
	// HYPOTHESIS: the object 0x005b4142 calls 0x005bb86e on; class as at tTurnBreak +0xb0.
	fn_005bbbcb_Object* field_44;
	nStoredProcedureArguments::tTakeCensusRequest field_48;
	std::vector<tServCharacter> field_64;
	// The character relay's address, which 0x005b38c4 sends its request to.
	nSwitch::tAddress* field_74;
	fn_005521be_vector field_78;
	std::vector<nDatabase::tID> field_88;
	std::vector<nDatabase::tID> field_98;
	// HYPOTHESIS: the request's two numbers, or the controller's where they are -1;
	// 0x005b3a55 compares both unsigned.
	int32u field_a8;
	int32u field_ac;
	std::vector<tHexPoint> field_b0;
}; }

// HYPOTHESIS: the size; nothing past the last vector is known.
typedef char nAsyncMapProcedures_tTakeCensus_size_is_0xc0[ sizeof( nAsyncMapProcedures::tTakeCensus ) == 0xc0 ? 1 : -1 ];

#endif
