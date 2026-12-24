// Unit:      unsorted/fn_005D47E9.cpp
// Functions: 0x005d47e9 to 0x005d481f, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include "Common/Settings.h"

// HYPOTHESIS: only what 0x005d481f needs; 0x005d4889 is its constructor.
class tServerSettings : public tSettings
{
public:
	tServerSettings();
	virtual ~tServerSettings();

	// HYPOTHESIS: 0x005d481f allocates 0x3c bytes, four more than tSettings.
	long field_38;
};

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern char g_00c388f8;
extern int g_00c388fc;

class fn_005d47e9_owner
{
public:
	void fn_005d47e9();
};

// FUNCTION: STARFLEETOP 0x005d47e9
void fn_005d47e9_owner::fn_005d47e9()
{
	g_00c388f8 = 0;
	g_00c388fc = 0;
}

// HYPOTHESIS: the two globals above are one std::auto_ptr (owner flag, then the pointer).
// FUNCTION: STARFLEETOP 0x005d481f
tSettings *fn_005d481f()
{
	if ( reinterpret_cast<std::auto_ptr<tServerSettings> &>( g_00c388f8 ).get() == 0 )
		reinterpret_cast<std::auto_ptr<tServerSettings> &>( g_00c388f8 ) = std::auto_ptr<tServerSettings>( new tServerSettings );
	return reinterpret_cast<std::auto_ptr<tServerSettings> &>( g_00c388f8 ).get();
}
