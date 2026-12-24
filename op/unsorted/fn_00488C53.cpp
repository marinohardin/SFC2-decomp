// Unit:      unsorted/fn_00488C53.cpp
// Functions: 0x00488c53 to 0x00488ecf, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00403d05_String.h"
#include "unsorted/fn_00488e86_owner.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tState_TutorialSelector.h"

namespace tState_Namespace_TutorialSelector
{

// FUNCTION: STARFLEETOP 0x00488c53
void tState_TutorialSelector::fn_00488c53()
{
	tString text;
	if ( field_94->vfunction70() >= 0 && (unsigned int)field_94->vfunction70() < (unsigned int)field_94->vfunction44() )
	{
		fn_0048870a_mission *mission = ( *(std::vector< fn_0048870a_mission * > *)&field_a0 )[ field_94->vfunction70() ];
		text = tString( "~F:Arial12~" ) + tString( mission->m_14.c_str() );
		fn_004d3179( "TutorialDetailsTitle", text );

		// HYPOTHESIS: std::string::find( '<' ), whose body is claimed on the stand-in class.
		char mark = '<';
		unsigned int pos = ( (const fn_00403d05_String *)&mission->m_24 )->fn_00403d05( &mark, 0, 1 );
		if ( pos != std::string::npos && pos + 1 < mission->m_24.size() )
		{
			tString details( mission->m_24.substr( pos + 1 ).c_str() );
			text = tString( "~F:Arial10~" ) + tString( details );
		}
		else
			text = "";
		fn_004d3179( "TutorialDetails", text );
	}
	else
	{
		fn_004d3179( "TutorialDetailsTitle", text );
		fn_004d3179( "TutorialDetails", text );
	}
}

}

// FUNCTION: STARFLEETOP 0x00488e86
int fn_00488e86_owner::fn_00488e86(int a1)
{
	return fn_00488ecf(m_8, 1, a1);
}
