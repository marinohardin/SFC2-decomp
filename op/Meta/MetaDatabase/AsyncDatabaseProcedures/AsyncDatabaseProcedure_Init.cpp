// Unit:      Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDatabaseProcedure_Init.cpp
// Functions: 0x00573e8e to 0x00573f6d, 3 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"

// Name from the exe's symbol table; only the virtual destructor is declared.
namespace nAsyncDatabaseProcedure { class tInit : public tAsyncDatabaseProcedure
	{
	public:
		virtual ~tInit();
	};
}

// MATCH-ONLY: only the deleting destructor is claimed. The call at 0x00573f54 goes to
// 0x00560585, which the harness knows as the base's destructor.
// FUNCTION: STARFLEETOP 0x00573f51
nAsyncDatabaseProcedure::tInit::~tInit()
{
}
