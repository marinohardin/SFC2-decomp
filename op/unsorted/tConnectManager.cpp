// Unit:      unsorted/tConnectManager.cpp
// Functions: 0x004d30e5 to 0x004d3116, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// The class is in unsorted/tConnectManager.h; empty lines keep the line numbers.
#include "unsorted/tConnectManager.h"















// FUNCTION: STARFLEETOP 0x004d3154
// FUNCTION: STARFLEETOP 0x004d3148
// FUNCTION: STARFLEETOP 0x004d30e5
tConnectManager g_0092deb8;

// The object the destructor deletes; empty lines keep the line numbers.
#include "unsorted/tObject_00c68b98.h"








// FUNCTION: STARFLEETOP 0x004d30fa
// FUNCTION: STARFLEETOP 0x004d3116
tConnectManager::~tConnectManager()
{
	if( g_00c68b98 )
	{
		delete g_00c68b98;
		g_00c68b98 = 0;
	}
}
