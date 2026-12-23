// Unit:      unsorted/twDLLMgrBase.cpp
// Functions: 0x006b58a0 to 0x006b5fa0, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>

#include "unsorted/twDLLMgrBase.h"

// FUNCTION: STARFLEETOP 0x006b5ca0
void twDLLMgrBase::mDone()
{
	tDLLInfo *next;
	for( tDLLInfo *info = field_4; info != 0; info = next )
	{
		next = info->field_000;
		if( info != 0 )
		{
			while( info->field_10c > 0 )
			{
				if( --info->field_10c == 0 )
				{
					FreeLibrary( (HMODULE)info->field_110 );
					info->field_110 = 0;
				}
			}
			if( info->field_114 != 0 )
			{
				delete info->field_114;
			}
			delete info;
		}
	}
	field_4 = 0;
	field_8 = 0;
}

// FUNCTION: STARFLEETOP 0x006b5fa0
void twDLLMgrBase::mFreeInterface( tDLLInfo *info )
{
	if( info->field_10c > 0 )
	{
		if( --info->field_10c == 0 )
		{
			FreeLibrary( (HMODULE)info->field_110 );
			info->field_110 = 0;
		}
	}
}
