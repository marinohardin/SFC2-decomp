// Unit:      unsorted/fn_004CAF1B.cpp
// Functions: 0x004caf1b to 0x004caf40, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <string.h>
#include "unsorted/fn_004bf6b9_owner.h"
#include "unsorted/fn_004cb62a_map.h"
#include "unsorted/tApplication.h"	// g_p008cc580
#include "unsorted/tListBox_Base.h"	// g_00c69100
#include "unsorted/tVisGroup.h"

int fn_0046abb3();

// HYPOTHESIS: a byte that gates the call; its meaning is not known.
extern unsigned char g_0092553c;

// FUNCTION: STARFLEETOP 0x004caf1b
void fn_004bf6b9_owner::fn_004caf1b( fn_004d3ef7_object* arg1 )
{
	if( g_0092553c >= 1 )
	{
		int value = fn_0046abb3();
		if( value )
			fn_004caf40( arg1, value );
	}
}

// HYPOTHESIS: an entry of the table the second argument points to; a null name ends the table.
struct fn_004caf40_Entry
{
	long field_00;	// the control id
	const char *field_04;	// the name of its cast member
};

// HYPOTHESIS: enters every object below a group in the map, under the id its cast member's name has
// in the table.
// FUNCTION: STARFLEETOP 0x004caf40
void fn_004bf6b9_owner::fn_004caf40( fn_004d3ef7_object* arg1, long arg2 )
{
	if( g_0092553c >= 1 )
	{
		if( !field_40 )
		{
			field_41 = g_p008cc580->vfunction5( "Debug", "UIDebug", 0 );
			field_40 = 1;
		}
		if( arg1 )
		{
			for( tObjBase* child = ( (tObjBase*) arg1 )->field_24; child; child = child->field_04 )
			{
				tVisGroup* group = dynamic_cast< tVisGroup* >( child );
				if( group )
					fn_004caf40( (fn_004d3ef7_object*) group, arg2 );

				c_00677060_Result* found = g_00c69100.fn_00677060( child->field_48 );
				if( found )
				{
					tString& full = found->field_08;
					tString part;
					const char* name;
					if( full.mStrLen() > 0 && full[ 1 ] == '#' )
					{
						part = full.substr( 2 );
						name = part.mCharStr( 0 );
					}
					else
						name = full.mCharStr( 0 );

					fn_004caf40_Entry* table = (fn_004caf40_Entry*) arg2;
					const char* entry;
					for( int i = 0; ( entry = table[ i ].field_04 ) != 0; i++ )
					{
						if( stricmp( entry, name ) == 0 )
						{
							if( table[ i ].field_00 )
							{
								long& slot = ( (fn_004cb62a_map*) field_2c )->fn_004cb62a( table[ i ].field_00 );
								slot = (long) child;
							}
							break;
						}
					}
				}
			}
		}
	}
}
