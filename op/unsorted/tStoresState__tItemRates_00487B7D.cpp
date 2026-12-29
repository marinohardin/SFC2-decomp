// Unit:      unsorted/tStoresState__tItemRates_00487B7D.cpp
// Functions: 0x00487b7d to 0x00487b7d, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define tItemRates_IMPLICIT_COPY 1	// MATCH-ONLY: this unit emits the implicit copy constructor

#include "unsorted/tStoresState.h"
#include "unsorted/tStoresState__tFighterInfo.h"

// FUNCTION: STARFLEETOP 0x00487b7d ??0tItemRates@tStoresState@@QAE@ABV01@@Z

// MATCH-ONLY: never called; it makes the compiler emit the implicit copy constructor here.
tStoresState::tItemRates *fn_00487b7d_use( const tStoresState::tItemRates& source )
{
	return new tStoresState::tItemRates( source );
}
