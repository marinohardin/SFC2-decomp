// Unit:      unsorted/fn_0047A000.cpp
// Functions: 0x0047ad51 to 0x0047aff7, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00402fe2_sstream.h"

#include "Common/Log/LogStream.h"
#include "Switch/Switch.h"
#include "unsorted/fn_004587a5_Object.h"
#include "unsorted/fn_00714170_owner.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kSetPlayerTeam.h"
#include "unsorted/tObject_0092deb4.h"
#include "unsorted/tState_ContCampaign.h"

// HYPOTHESIS: event 1 is a player who joined (the text says kPlayerJoin), player 1 is the host, and
// 0x2b is the command kSetPlayerTeam. fn_00714170 is called on the switch.
// FUNCTION: STARFLEETOP 0x0047ad51
void tState_RunCampaign::fn_0047ad51()
{
	tString text;
	long player;
	int event;

	while( ( event = gNetControl.fn_00431e04( &player ) ) != 0 )
	{
		switch( event )
		{
		case 1:
			if( player > 1 )
			{
				std::stringstream stream;
				stream << std::endl;
				stream << "I hear a kPlayerJoin of a Client";
				stream << std::endl;
				fn_00479f71( &stream );
			}
			else if( player == 1 )
			{
				std::stringstream stream;
				stream << std::endl;
				stream << "I am the host";
				stream << std::endl;
				fn_00479f71( &stream );
			}

			nLog::info << "Start Meta message caching" << nLog::report;
			( (fn_00714170_owner *)nSwitch::tSwitch::fn_00713b20() )->fn_00714170();
			gNetControl.fn_00433685( player );

			if( player == gNetControl.fn_00431c79() )
			{
				std::stringstream stream;
				stream << std::endl;
				stream << "I am playerID: ";
				stream << player;
				stream << std::endl;
				fn_00479f71( &stream );

				gNetControl.fn_00431551();

				tNetMsg_kSetPlayerTeam msg;
				msg.field_0x4 = player;
				msg.field_0x8 = gObject_0092deb4->vfunction33();
				gNetControl.mQueueMsg( &msg, 0x2b, -1, -1.0 );
				g_0090bf18.fn_0045b76b( 1 );
			}
			break;
		}
	}
}

// Unit-local stand-in: an object that keeps a number as text at +0x1204. The name is not known.
struct fn_0047aff7_owner
{
	char field_00[0x1204];
	std::string field_1204;
	void fn_0047aff7( long value );
};

// FUNCTION: STARFLEETOP 0x0047aff7
void fn_0047aff7_owner::fn_0047aff7( long value )
{
	std::stringstream stream;
	stream << value;
	field_1204 = stream.str();
}
