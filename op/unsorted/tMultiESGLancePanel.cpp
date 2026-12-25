// Unit:      unsorted/tMultiESGLancePanel.cpp
// Functions: 0x0049542a to 0x004954d4, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMultiplePanel.h"
#include "unsorted/tMultiMaulerPanel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: as tMultiMaulerPanel; only the slots 0x004954d4 uses are declared.
class tMultiESGLancePanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );
	virtual void vfunction8();
	virtual tBaseWeapon *vfunction9( int n );
};

// Defined in unsorted/fn_004D3143.cpp; reads the value of a named radio in a group.
long fn_004d3551( long arg1, long arg2 );

// HYPOTHESIS: points at "A6_ESGLANCE", the panel's name.
extern const char *g_0084d1b0;

// FUNCTION: STARFLEETOP 0x0049542a
void tMultiESGLancePanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d1b0;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
		mode = pWeapon->vfunction64() ? 2 : 1;
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other = pWeapon->vfunction64() ? 2 : 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_ESGLANCE", "ESGLanceRadio", mode );
}

// FUNCTION: STARFLEETOP 0x00495498
tBaseWeapon *tMultiMaulerPanel::vfunction9( int n )
{
	tBaseWeapon *pWeapon = 0;
	int tries = 0;
	while ( pWeapon == 0 )
	{
		pWeapon = tMultiplePanel::vfunction9( n );
		if ( pWeapon == 0 )
			return 0;
		if ( pWeapon->vfunction13() != 0x18 )
			pWeapon = 0;
		if ( ++tries > 100 )
			break;
	}
	return pWeapon;
}

// FUNCTION: STARFLEETOP 0x004954d4
void tMultiESGLancePanel::vfunction5( int *p )
{
	if ( *p == 0x100b4 )
	{
		tBaseWeapon *pWeapon = 0;
		// The radio's values start at 1.
		int mode = fn_004d3551( (long)"A6_ESGLANCE", (long)"ESGLanceRadio" ) - 1;
		switch ( mode )
		{
		case 0:
			while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 )
				pWeapon->vfunction63();
			break;
		case 1:
			while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 )
			{
				pWeapon->vfunction62();
				vfunction2( 1 );
			}
			break;
		}
	}
}
