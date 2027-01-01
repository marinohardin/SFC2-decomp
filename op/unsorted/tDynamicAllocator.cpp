// Unit:      unsorted/tDynamicAllocator.cpp
// Functions: 0x006fcba0 to 0x006fcc10, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)
#define OUT_OF_RANGE_VFTABLE_BY_ADDRESS	// MATCH-ONLY: see unsorted/logic_error.h
#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: assign of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: the destructor of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
#include "unsorted/fn_006fcc80_string.h"
#define LOGIC_ERROR_COPIES_DECLARED	// MATCH-ONLY: the exceptions' copy constructors are called, never emitted here
#include "unsorted/logic_error.h"	// MATCH-ONLY: the exception classes' other members are called, never emitted here
#include "Common/DynamicAllocator.h"
// FUNCTION: STARFLEETOP 0x006fcba0
iAllocatorID tDynamicAllocator::mGetAllocatorID( const type_info& type )
{
	LockDownAllocator();

	if( fAllocatorList )
	{
		for( int32u i = 0; i < fAllocatorList->size(); i++ )
		{
			if( fAllocatorList->at( i ) == type )
			{
				return i;
			}
		}
	}

	return -1;
}

// FUNCTION: STARFLEETOP 0x006fcc10
iAllocatorID tDynamicAllocator::mGetAllocatorID( const char* raw_name )
{
	LockDownAllocator();

	if( fAllocatorList )
	{
		for( int32u i = 0; i < fAllocatorList->size(); i++ )
		{
			if( fAllocatorList->at( i ) == raw_name )
			{
				return i;
			}
		}
	}

	return -1;
}
