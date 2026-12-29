// Unit:      unsorted/fn_00510000.cpp
// Functions: 0x00510470 to 0x005105f4, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tApp3dBase.h"
#include "unsorted/tBasicFileMirror.h"
#include "unsorted/tBasicFileCache.h"
#include "unsorted/tSndMgr_Miles.h"

// The cast of vfunction32: the original tests only the low byte of its result.
// FUNCTION: STARFLEETOP 0x00510470
void tSndMgr_Miles::fn_00510470( unsigned long param_1 )
{
	tBasicFile *file;
	if ( field_10[param_1].field_44 )
		file = field_2408;
	else
		file = field_240c;
	AIL_init_sample( field_10[param_1].field_0 );
	if ( field_10[param_1].field_68 )
		field_10[param_1].field_40 = 0;
	else
	{
		field_10[param_1].field_40 = field_2420.fn_0050bd71( field_10[param_1].field_8 );
		if ( !field_10[param_1].field_40 )
		{
			if ( field_10[param_1].field_18 > 0x3e800 )
			{
				field_10[param_1].field_40 = file;
				if ( !file->mSeekSet( field_10[param_1].field_2c ) )
				{
					vfunction37( param_1 );
					return;
				}
			}
			else
			{
				if ( !file->mSeekSet( field_10[param_1].field_2c ) )
				{
					vfunction37( param_1 );
					return;
				}
				field_10[param_1].field_4c = field_2420.fn_0050bdc4( field_10[param_1].field_8, 0 );
				if ( field_10[param_1].field_4c )
				{
					field_10[param_1].field_50 = new tBasicFileMirror( file, field_10[param_1].field_4c );
					field_10[param_1].field_40 = field_10[param_1].field_50;
					if ( field_10[param_1].field_50 )
					{
						field_2420.field_c += field_10[param_1].field_18;
						field_2420.field_10++;
						field_2438.push_front( std::pair< long, long >( (long)field_10[param_1].field_8, 50 ) );
						vfunction33( field_10[param_1].field_8 );
					}
				}
			}
		}
		else
		{
			field_10[param_1].field_48 = field_10[param_1].field_40;
			vfunction33( field_10[param_1].field_8 );
		}
	}
	if ( !field_10[param_1].field_40 )
	{
		field_10[param_1].field_40 = file;
		if ( !file->mSeekSet( field_10[param_1].field_2c ) )
		{
			vfunction37( param_1 );
			return;
		}
	}
	if ( (char)vfunction32( param_1 ) && dc_SetUpSampleFromWaveHeader( param_1, field_10[param_1].field_18 ) )
	{
		field_10[param_1].field_10 = dc_ServiceSample( param_1 );
		field_10[param_1].field_3c = field_10[param_1].field_10;
	}
	else
		vfunction37( param_1 );
	field_10[param_1].field_55 = 0;
}

// The linker shares this body with other vtable slots that answer false to one argument.
// FUNCTION: STARFLEETOP 0x005105f4
bool tApp3dBase::vfunction15(int)
{
	return false;
}
