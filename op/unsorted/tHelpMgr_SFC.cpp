// Unit:      unsorted/tHelpMgr_SFC.cpp
// Functions: 0x004c4d74 to 0x004c51fb, 16 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tgStrMgr.h"
#include "unsorted/tApplication.h"
#include "unsorted/tHelpMgr_SFC.h"

// HYPOTHESIS: the two objects initialised here are of classes not recovered; each is only known
// to have a second virtual, and the first one's returns a one-byte success flag.
class fn_00925370_Object
{
public:
	virtual void vfunction1( void );
	virtual unsigned char vfunction2( void );
};

class fn_00925498_Object
{
public:
	virtual void vfunction1( void );
	virtual void vfunction2( void );
};

extern fn_00925370_Object *g_p00925370;
extern fn_00925498_Object *g_p00925498;

// The class is in unsorted/tHelpMgr_SFC.h; empty lines keep the line numbers.












// FUNCTION: STARFLEETOP 0x004c4fbb
unsigned char tHelpMgr_SFC::fn_004c4fbb( void )
{
	if ( !g_p00925370->vfunction2() )
		return 0;

	g_p00925498->vfunction2();

	tStrMgrCore *strings = &m20;
	strings->mLoadStringFile( "assets/strings/quicktips.txt", false );

	m8c = g_p008cc580->vfunction5( "Debug", "UIDebug", 0 );
	return 1;
}
