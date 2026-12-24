//	nStoredProcedureArguments__tRequestAssignCombatDamagePrestige.h
//
//	Name from the exe's RTTI (.?AVtRequestAssignCombatDamagePrestige@nStoredProcedureArguments@@),
//	whose only base is nDataStore::tStreamable. Vftable 0x007b11a4 has three slots: the scalar
//	deleting destructor 0x0054e910, StreamOut 0x005555bb and StreamIn 0x005555a9.
//	Constructors 0x0054e8d5 and 0x0054e92c, destructor 0x0054e966.
//
#if !defined( nStoredProcedureArguments__tRequestAssignCombatDamagePrestige_h )
#define nStoredProcedureArguments__tRequestAssignCombatDamagePrestige_h

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"

// The stream slots stream one sub-object at +0xc through the tStreamable operators and call
// no base.
namespace nStoredProcedureArguments { class tRequestAssignCombatDamagePrestige : public nDataStore::tStreamable
	{
	public:
		// HYPOTHESIS: one of the two constructors takes no argument; the other's arguments are
		// not recovered.
		tRequestAssignCombatDamagePrestige();
		// HYPOTHESIS: the meaning of the ID that 0x0054e92c copies is not recovered.
		tRequestAssignCombatDamagePrestige( const nDatabase::tID& param_1 );
		virtual ~tRequestAssignCombatDamagePrestige();

		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the sub-object's type, and so the class's size; only its being a
		// streamable at +0xc is known.
		nDatabase::tID field_0c;
	};
}

// HYPOTHESIS: the size, from the type of the member.
typedef char nStoredProcedureArguments_tRequestAssignCombatDamagePrestige_size_is_0x1c[ sizeof( nStoredProcedureArguments::tRequestAssignCombatDamagePrestige ) == 0x1c ? 1 : -1 ];

#endif
