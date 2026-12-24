//	tShuttlePanel.cpp: tShuttlePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea6Panel.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShuttleBaySystem.h"
#include "unsorted/tFlashShuttle.h"
#include "unsorted/tSFCRadio.h"
#include "unsorted/tObject_0040ce21.h"

class fn_004bf152_owner;
class fn_004d3ef7_object;

extern tEntityMgr g_008e1060;

bool fn_004d31b2( long arg1, long arg2 );
fn_004d3ef7_object *fn_004d3232( long arg1, long arg2, long arg3, long arg4, long arg5 );
void fn_004d3306( long arg1 );
void fn_004d3340( const char *arg1 );
long fn_004d3551( long arg1, long arg2 );
void fn_004d3564( const char *arg1, const char *arg2, int arg3 );

// HYPOTHESIS: the type, as fn_004D3143.cpp declares it.
extern fn_004bf152_owner *g_0092df0c;
// HYPOTHESIS: the panel's name, a pointer to a string (as tTractorPanel's g_0084d194).
extern const char *g_0084d190;
// HYPOTHESIS: the names of the buttons in field_18 and field_38.
extern const char *g_0084d1fc[8];
extern const char *g_0084d21c[8];
// HYPOTHESIS: a global handed to fn_004d3232 as its third argument (as tShieldsPanel's g_00917098).
extern long g_0091709c;

class tShuttlePanel : public tArea6Panel
{
public:
	// HYPOTHESIS: the argument's type; the panel keeps it in the base's weapon pointer.
	tShuttlePanel( tShuttleBaySystem *system );			// 0x004926b9
	virtual ~tShuttlePanel();						// slot 0, 0x00492d04
	virtual void vfunction5( int *p );					// slot 4, 0x00492e55
	virtual void vfunction6();							// slot 5, 0x00492d61
	// HYPOTHESIS: refreshes the panel before slot 5 moves the highlight.
	void fn_00492858();

	bool field_0c;					// HYPOTHESIS: the type; the constructor sets the byte to 1
	tSFCRadio *field_10;			// the group "ShuttleCommands"
	tSFCRadio *field_14;			// the group "mShuttleSlots"
	tFlashShuttle *field_18[8];		// the buttons of field_14 that g_0084d1fc names
	tFlashShuttle *field_38[8];		// the shuttle buttons
	char pad58[0x98 - 0x58];
	int field_98[8];				// HYPOTHESIS: the kind of each entry; 5 and up is another group
	int field_b8[8];				// HYPOTHESIS: the bay slot of each entry
	int field_d8;					// HYPOTHESIS: the type; the constructor clears it
};

// FUNCTION: STARFLEETOP 0x004926b9
tShuttlePanel::tShuttlePanel( tShuttleBaySystem *system )
{
	field_08 = g_0084d190;
	field_0c = true;
	field_04 = (tBaseWeapon *)system;
	static tObject_0040ce21 marker( "A6 shuttle" );
	field_10 = dynamic_cast<tSFCRadio *>(
		(tVisObject *)fn_004d3232( (long)"ShuttleCommands", (long)"A6_TEMPLATE", g_0091709c, 0, 0 ) );
	field_14 = dynamic_cast<tSFCRadio *>(
		(tVisObject *)fn_004d3232( (long)"mShuttleSlots", (long)"A6_TEMPLATE", g_0091709c, 0, 0 ) );
	if( field_14 )
	{
		fn_004d31b2( (long)"mShuttleTypes", 0 );
		fn_004d3340( "mShuttleTypes" );
		for( int i = 0; i < 8; i++ )
		{
			field_18[i] = dynamic_cast<tFlashShuttle *>( field_14->fn_004bf152( (long)g_0084d1fc[i] ) );
			field_38[i] = dynamic_cast<tFlashShuttle *>( field_14->fn_004bf152( (long)g_0084d21c[i] ) );
			if( field_18[i] )
				field_18[i]->field_18c = field_10;
			if( field_38[i] )
				field_38[i]->field_18c = field_10;
		}
		fn_00492858();
		g_0092df0c = (fn_004bf152_owner *)field_14;
	}
	field_d8 = 0;
}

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

// FUNCTION: STARFLEETOP 0x00492e55
void tShuttlePanel::vfunction5( int *p )
{
	tShuttleBaySystem *bay = (tShuttleBaySystem *)field_04;
	tEntity *player = g_008e1060.mGetPlayersControledEntity();
	switch( *p )
	{
	case 0x100ca:
		{
			int n = fn_004d3551( (long)"A6_SHUTTLE", (long)"mShuttleSlots" );
			if( n > 8 )
			{
				n -= 9;
				int slot = field_b8[n];
				int command = fn_004d3551( (long)"A6_SHUTTLE", (long)"ShuttleCommands" ) - 1;
				if( field_98[n] >= 5 )
					bay->vfunction120( slot, command );
				else
					bay->vfunction121( slot, command );
			}
			else
			{
				int command = fn_004d3551( (long)"A6_SHUTTLE", (long)"ShuttleCommands" ) - 1;
				if( player->vfunction12() == -1 && command != 2 )
				{
					command = 2;
					fn_004d3564( "A6_SHUTTLE", "ShuttleCommands", 2 );
				}
				bay->field_4cc = command;
			}
		}
		break;
	case 0x100c9:
		bay->fn_00450021();
		field_14->fn_004bf1d1();
		break;
	}
}
