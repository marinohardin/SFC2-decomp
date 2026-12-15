// Unit:      unsorted/tHelpMgr_SFC.cpp
// Functions: 0x004c4d74 to 0x004c51fb, 16 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tgStrMgr.h"
#include "unsorted/tApplication.h"
#include "unsorted/tHelpMgr_Base.h"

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

// HYPOTHESIS: only the members this function touches; the bytes between are not recovered.
class tHelpMgr_SFC : public tHelpMgr_Base
{
public:
	virtual unsigned char fn_004c4fbb( void );

	char m04[0x1c];
	tStrMgrCore m20;
	char m_pad[0x8c - 0x20 - sizeof( tStrMgrCore )];
	unsigned char m8c;
};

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
