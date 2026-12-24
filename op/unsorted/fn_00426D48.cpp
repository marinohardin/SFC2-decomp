// Unit:      unsorted/fn_00426D48.cpp
// Functions: 0x00426d48 to 0x00426f1a, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

#include "unsorted/C_0052a2b5.h"
#include "unsorted/C_0060e11e.h"
#include "unsorted/fn_00426988_Class.h"
#include "unsorted/fn_00427145_Owner.h"
#include "unsorted/fn_004587a5_Object.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tMatchedMission.h"
#include "unsorted/tObject_0090b730.h"
#include "unsorted/tObject_0090be60.h"
#include "unsorted/tObject_0092deb4.h"

tMatchedMission *fn_005edc3b();
C_0060e11e *fn_0060e11e();
char __fastcall fn_00522a09( fn_0090bed4_Object *self, int, void *pTeam );

// MATCH-ONLY: 0x00427145 returns a copy of the mission by value, and the original's local is that
// result. Its claimed declaration spells the hidden result pointer out as a parameter, so this holds
// the storage the call fills. (Called through a by-value member pointer, VC6 copies the result again.)
class fn_00426f1a_Mission
{
public:
	fn_00426f1a_Mission( tMatchedMission *pOwner )
	{
		reinterpret_cast<fn_00427145_Owner *>( pOwner )->fn_00427145( (fn_00427145_Owner *)fBytes );
	}
	~fn_00426f1a_Mission()
	{
		Get().tMatchedMission::~tMatchedMission();
	}
	tMatchedMission& Get()
	{
		return *(tMatchedMission *)fBytes;
	}

private:
	char fBytes[sizeof( tMatchedMission )];
};

// MATCH-ONLY: 0x00522a09 is claimed as a free __fastcall function with a dummy edx argument, which
// would load edx here; the original calls it as a member with one stack argument.
typedef char (fn_0090bed4_Object::*fn_00522a09_member)( void *pTeam );
inline fn_00522a09_member AsMember( char (__fastcall *function)( fn_0090bed4_Object *, int, void * ) )
{
	union
	{
		char (__fastcall *function)( fn_0090bed4_Object *, int, void * );
		fn_00522a09_member member;
	} call;
	call.function = function;
	return call.member;
}

// HYPOTHESIS: an inline member of the team object that sets its race and a copy of it.
inline void SetRace( fn_00426988_Class *pTeam, int aRace )
{
	pTeam->me0 = aRace;
	pTeam->me4 = aRace;
}

// HYPOTHESIS: the object of a team, made on first use. A new one gets its race from the mission's
// team, or else from the script's team record: a fixed race, one of a mask, or any but the player's.
// The header's return type is its callers' view of the object.
// HYPOTHESIS: not exact: the original keeps the random race in ecx (here edx) and tests it at the
// end of its first two loops (do ... while, which here moves the player's race out of edi).
// FUNCTION: STARFLEETOP 0x00426f1a
std::vector<int> *tObject_0090be60::fn_00426f1a( int aValue )
{
	if( aValue < 0 || aValue >= 20 )
		return 0;

	if( field_0x54[aValue] == 0 )
	{
		field_0x54[aValue] = (tObject_00426ca8 *)new fn_00426988_Class( aValue );
		(g_p0090bed4->*AsMember( fn_00522a09 ))( field_0x54[aValue] );
		if( gObject_0090b730.fn_0060ca56() )
		{
			fn_00426f1a_Mission mission( fn_005edc3b() );
			bool found = false;
			for( std::vector<tPlayingTeamInfo>::iterator it = mission.Get().field_9c.begin(); it != mission.Get().field_9c.end(); ++it )
			{
				if( it->field_0x28 == aValue )
				{
					found = true;
					if( field_0x00[aValue] == -2 )
						field_0x00[aValue] = it->field_0x1c;
				}
			}
			if( !found )
			{
				C_0060e11e *script = fn_0060e11e();
				if( script )
				{
					C_0052a2b5 *record = script->fn_0052a2b5( aValue );
					if( record && field_0x00[aValue] == -2 )
						field_0x00[aValue] = g_0090bf18.fn_0045ba1b( record->m_4c, record->m_50 );
				}
			}
			SetRace( (fn_00426988_Class *)field_0x54[aValue], field_0x00[aValue] );
		}
		else if( gObject_0090b730.fn_0060ca6c() )
		{
			C_0060e11e *script = fn_0060e11e();
			if( script )
			{
				C_0052a2b5 *record = script->fn_0052a2b5( aValue );
				if( field_0x00[aValue] == -2 )
				{
					int playerRace = gObject_0092deb4->vfunction39();
					unsigned int mask = record->m_50;
					int race;
					switch( record->m_4c & 0xffff0000 )
					{
					default:
						if( mask == 0 )
							race = rand() % 18;
						else
						{
							race = rand() % 18;
							while( !( mask & ( 1 << race ) ) )
								race = rand() % 18;
						}
						field_0x00[aValue] = race;
						break;
					case 0x70000:
						mask &= ~( 1 << playerRace );
						if( mask == 0 )
						{
							race = rand() % 18;
							while( race == playerRace )
								race = rand() % 18;
						}
						else
						{
							race = playerRace;
							while( !( mask & ( 1 << race ) ) )
								race = rand() % 18;
						}
						field_0x00[aValue] = race;
						break;
					case 0x10000:
						field_0x00[aValue] = playerRace;
						break;
					}
				}
				SetRace( (fn_00426988_Class *)field_0x54[aValue], field_0x00[aValue] );
			}
		}
	}
	return (std::vector<int> *)field_0x54[aValue];
}
