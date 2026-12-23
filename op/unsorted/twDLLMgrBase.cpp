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

// FUNCTION: STARFLEETOP 0x006b5ee0
void *twDLLMgrBase::mCreateInterface( const char *createFunction, int id )
{
	tDLLInfo *info = field_4;
	while( info->field_108 != id )
	{
		info = info->field_000;
	}
	if( info != 0 )
	{
		if( info->field_10c == 0 )
		{
			info->field_110 = LoadLibraryA( info->field_004 );
			if( info->field_110 == 0 )
			{
				return 0;
			}
		}
		info->field_10c++;
		HMODULE module = (HMODULE)info->field_110;
		if( module != 0 )
		{
			FARPROC create = GetProcAddress( module, createFunction );
			if( create == 0 )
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
			else
			{
				void *result = (void *)create();
				if( result != 0 )
				{
					return result;
				}
				if( info->field_10c > 0 )
				{
					if( --info->field_10c == 0 )
					{
						FreeLibrary( (HMODULE)info->field_110 );
						info->field_110 = 0;
					}
				}
			}
		}
	}
	return 0;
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
