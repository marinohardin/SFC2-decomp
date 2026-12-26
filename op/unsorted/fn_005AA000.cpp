// Unit:      unsorted/fn_005AA000.cpp
// Functions: 0x005aa099 to 0x005aa2fa, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <map>
#include <string>

#include "Common/Log/LogStream.h"
#include "Common/Settings.h"
#include "unsorted/fn_0052e000_tree.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/nAsyncMapProcedures__tChangeHexAttribute.h"
#include "unsorted/tCurrentTime.h"	// tCurrentTime, whose name 0x0055f269 has
#include "unsorted/tHexPoint.h"
#include "unsorted/tMetaMapHex.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// HYPOTHESIS: the original's maximum macro; 0x005aa099 evaluates its second argument twice.
#define fn_005aa099_max( a, b ) ( ( (a) > (b) ) ? (a) : (b) )

// For each entry of the hex's map whose value is the change's third number, adds the change's first
// number to the hex's two numbers under that key (operation 0), or takes it away down to the
// settings' minimum (operation 1).
// HYPOTHESIS: the map's values are integers, which the accessor 0x0053a2fc exposes as floats (as in
// Meta/Servers/Map/MapCtlrS.cpp).
// MATCH-ONLY: the casts reach folded and placeholder members under the names the symbol table has:
// the change's three numbers (+0xc, 0x0055f269; +0x10, 0x005e8f21; +0x14, 0x005e8f25) and the
// iterator's increment (0x0052e144).
// FUNCTION: STARFLEETOP 0x005aa099
void nAsyncMapProcedures::tChangeHexAttribute::fn_005aa099( long param_1, const nStoredProcedureArguments::tRequestChangeHexAttribute::tPlayLoad& change, tMetaMapHex& hex )
{
	if( ( (const tHexPoint&)change ).fn_005e8f21() != 1 )
	{
		nLog::error << "Unknown political action requested" << nLog::report;
		throw;
	}

	for( std::map< int32, float >::iterator it = hex.fn_0053a2fc().begin(); it != hex.fn_0053a2fc().end(); ( (fn_0052e144_Iterator&)it ).fn_0052e144() )
	{
		std::map< int32, float >::value_type& entry = *it;
		if( ( (fn_005e89fd_layout&)change ).fn_005e8f25() == *(const int32*)&entry.second )
		{
			switch( param_1 )
			{
			case 0:
				hex.fn_0053a5b2( hex.fn_0053a3bc( it->first ) + ( (tCurrentTime&)change ).fn_0055f269(), it->first );
				hex.fn_0053a602( hex.fn_0053a414( it->first ) + ( (tCurrentTime&)change ).fn_0055f269(), it->first );
				break;
			case 1:
				{
					long minimum;
					fn_005d481f()->GetValue( "Score/Base/Transition/MinimumVictoryPoints", &minimum );
					hex.fn_0053a5b2( fn_005aa099_max( minimum, hex.fn_0053a3bc( it->first ) - ( (tCurrentTime&)change ).fn_0055f269() ), it->first );
					hex.fn_0053a602( fn_005aa099_max( minimum, hex.fn_0053a414( it->first ) - ( (tCurrentTime&)change ).fn_0055f269() ), it->first );
				}
				break;
			default:
				nLog::error << "Operation: " << (int)param_1 << " not supported" << nLog::report;
				throw;
			}
		}
	}
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005aa2e2
void fn_005aa2e2()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005aa2ee
void fn_005aa2ee()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005aa2fa
void fn_005aa2fa()
{
	atexit(fn_004bd431);
}
