//	tShuttlePanel.cpp: tShuttlePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea6Panel.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tFlashShuttle.h"

class fn_004bf152_owner;

extern tEntityMgr g_008e1060;

void fn_004d3306( long arg1 );
long fn_004d3551( long arg1, long arg2 );

// HYPOTHESIS: the type, as fn_004D3143.cpp declares it.
extern fn_004bf152_owner *g_0092df0c;

class tShuttlePanel : public tArea6Panel
{
public:
	virtual ~tShuttlePanel();							// slot 0, 0x00492d04
	virtual void vfunction6();							// slot 5, 0x00492d61
	// HYPOTHESIS: refreshes the panel before slot 5 moves the highlight.
	void fn_00492858();

	char pad0c[0x38 - 0x0c];
	tFlashShuttle *field_38[8];		// the shuttle buttons
	char pad58[0x98 - 0x58];
	int field_98[8];				// HYPOTHESIS: the kind of each entry; 5 and up is another group
	int field_b8[8];				// HYPOTHESIS: the bay slot of each entry
};

// FUNCTION: STARFLEETOP 0x0049283c
// FUNCTION: STARFLEETOP 0x00492d04
tShuttlePanel::~tShuttlePanel()
{
	fn_004d3306( (long) "mShuttleCommands" );
	fn_004d3306( (long) "mShuttleSlots" );
	fn_004d3306( (long) "mShuttleTypes" );
	g_0092df0c = 0;
}

// FUNCTION: STARFLEETOP 0x00492d61
void tShuttlePanel::vfunction6()
{
	fn_00492858();
	tEntity *player = g_008e1060.mGetPlayersControledEntity();
	if( !player )
		return;
	int id = player->vfunction12();
	// HYPOTHESIS: the weapon of the shuttle panel is the ship's shuttle bay.
	tShuttleBaySystem *bay = (tShuttleBaySystem *)field_04;
	bool inBay = false;
	if( !bay )
		return;
	int slot;
	for( slot = 0; slot < 4; slot++ )
	{
		if( bay->vfunction114( slot ) == id )
		{
			inBay = true;
			goto found;
		}
	}
	for( slot = 0; slot < 4; slot++ )
	{
		if( bay->vfunction115( slot ) == id )
			goto found;
	}
	return;

found:
	int skipped = 0;
	int n;
	for( n = 0; n < 8; n++ )
	{
		if( inBay )
		{
			if( slot == field_b8[n] && field_98[n] >= 5 )
				break;
		}
		else
		{
			if( slot == field_b8[n] && field_98[n] < 5 )
				break;
			if( field_98[n] >= 5 )
				skipped++;
		}
	}
	int index = n + skipped;
	int selected = fn_004d3551( (long)"A6_SHUTTLE", (long)"mShuttleSlots" ) - 9;
	if( index < 8 && selected != index )
	{
		for( int i = 0; i < 8; i++ )
		{
			// MATCH-ONLY: as tFlashShuttle.cpp, the tFlasher part is reached from field_8, so no
			// null check comes with the base conversion.
			if( i == index )
				((tFlasher *)((char *)&field_38[i]->tFlasher::field_8 - 8))->vfunction2( true );
			else
				((tFlasher *)((char *)&field_38[i]->tFlasher::field_8 - 8))->vfunction2( false );
		}
	}
}
