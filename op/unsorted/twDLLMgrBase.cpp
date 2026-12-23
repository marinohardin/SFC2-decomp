// Unit:      unsorted/twDLLMgrBase.cpp
// Functions: 0x006b58a0 to 0x006b5fa0, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>

#include "unsorted/twDLLMgrBase.h"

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
