// Unit:      unsorted/nStoredProcedureArguments__tPushMatchedMission_005EC09E.cpp
// Functions: 0x005ec09e to 0x005ec09e, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tPushMatchedMission.h"

// tPushMatchedMission's implicit copy constructor: it stores the vftable after the members, as
// only the compiler's own does, so it has no source line.
// FUNCTION: STARFLEETOP 0x005ec09e ??0tPushMatchedMission@nStoredProcedureArguments@@QAE@ABV01@@Z

// MATCH-ONLY: never called; it makes VC6 emit 0x005ec09e out of line, which nothing else in
// this unit uses.
// The class is declared abstract (tStreamable's StreamIn is still named vfunction3 below it), so
// the copy is made as the base of a derived class.
class fn_005ec09e_emitter : public nStoredProcedureArguments::tPushMatchedMission
{
public:
	fn_005ec09e_emitter( const nStoredProcedureArguments::tPushMatchedMission& source );
	virtual void StreamIn( nDataStore::tInput& input );
};

#pragma inline_depth( 0 )
fn_005ec09e_emitter::fn_005ec09e_emitter( const nStoredProcedureArguments::tPushMatchedMission& source )
	: nStoredProcedureArguments::tPushMatchedMission( source )
{
}
#pragma inline_depth()
