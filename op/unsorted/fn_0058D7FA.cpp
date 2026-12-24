// Unit:      unsorted/fn_0058D7FA.cpp
// Functions: 0x0058d7fa to 0x0058d7fa, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <string>

#include "Common/Settings.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_0058d7fa_owner.h"
#include "unsorted/tShipYard.h"

class tObject_005391b0;

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// Defined in unsorted/fn_0058E2B1.cpp (0x0058eeed).
typedef std::map< int, tSingleAccessWrapper<tObject_005391b0>, std::less<int>, std::allocator< tSingleAccessWrapper<tObject_005391b0> > > fn_0058eeed_map;
template<> tSingleAccessWrapper<tObject_005391b0> & fn_0058eeed_map::operator[]( const int & _Kv );

// HYPOTHESIS: the wrapped object is a tShipYard, by the constructor called; the wrapper's Delete
// (0x005ff84a) is named for tObject_005391b0.
// MATCH-ONLY: the cast views the member as the map whose index operator is claimed.
// FUNCTION: STARFLEETOP 0x0058d7fa
fn_0058d7fa_owner::fn_0058d7fa_owner() :
	m_d0( new fn_0058b434_owner ),
	m_118( 1 )
{
	std::string shipSpecs;
	std::string fighterSpecs;

	m_160.fn_0058f952();
	fn_005d481f()->GetValue( "Assets/Files/ShipSpecs", &shipSpecs );
	fn_005d481f()->GetValue( "Assets/Files/FighterSpecs", &fighterSpecs );
	m_d0->fn_0058b957( shipSpecs, fighterSpecs );
	fn_0058ead3();

	for( long race = kFirstRace; race < kNumberOfRaces; race++ )
	{
		( (fn_0058eeed_map&)m_d4 )[ race ].SetPointer( (tObject_005391b0*)new tShipYard( race, (int)m_d0 ) );
	}
}
