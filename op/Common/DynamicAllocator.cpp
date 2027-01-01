//	DynamicAllocator.cpp
//
//	Three of the unit's functions so far. The native build lifts this unit's VC6 object (DESIGN
//	§7.2, tools/objlift/); the rest of the unit (0x006fc490 to 0x006fcb40, game/UNITS.tsv) is
//	still the exe's lifted code.
//

#define OUT_OF_RANGE_VFTABLE_BY_ADDRESS	// MATCH-ONLY: see unsorted/logic_error.h
#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#define DYNAMIC_ALLOCATOR_PUBLIC_INFO	// MATCH-ONLY: std::_Unguarded_partition is fn_006FD000.cpp's
#define LOGIC_ERROR_COPIES_DECLARED	// MATCH-ONLY: the exceptions' copy constructors are called, never emitted here
#include "unsorted/logic_error.h"	// MATCH-ONLY: the exception classes' other members are called, never emitted here
#include "unsorted/fn_006fd030_sort.h"	// MATCH-ONLY: std::sort's _Sort as the original has it
#include "unsorted/fn_006fcc80_vector.h"	// Common/DynamicAllocator.h, and the list's vector members of fn_006FC000.cpp
#include <string.h>
#include <algorithm>
// FUNCTION: STARFLEETOP 0x006fc490
tAllocatedClass::tAllocatedClass() : fAllocID( -1 ) {}
// FUNCTION: STARFLEETOP 0x006fc4a0
// FUNCTION: STARFLEETOP 0x006fc4c0
tAllocatedClass::~tAllocatedClass() {}
// FUNCTION: STARFLEETOP 0x006fc4d0
int32 tAllocatedClass::operator==( const type_info& type )
{
	int32 valid = ( typeid( *this ) == type );
	if( !valid )
	{
		valid = typeid( this ) == type;
	}
	return valid;
}
// FUNCTION: STARFLEETOP 0x006fc500
int32 tDynamicAllocator::tAllocatorInfo::operator<( const tAllocatorInfo& allocInfo ) const
{
	if( fTypeID )
	{
		if( allocInfo.fTypeID )
		{
			return strcmp( fTypeID->raw_name(), allocInfo.fTypeID->raw_name() ) <= 0;
		}
		else
		{
			return true;
		}
	}
	else
	{
		return false;
	}
}

// FUNCTION: STARFLEETOP 0x006fc580
int32 tDynamicAllocator::tAllocatorInfo::operator==( const type_info& type ) const
{
	if( fTypeID )
	{
		return *fTypeID == type;
	}
	else
	{
		return false;
	}
}

// FUNCTION: STARFLEETOP 0x006fc5a0
int32 tDynamicAllocator::tAllocatorInfo::operator==( const char* raw_name ) const
{
	if( fTypeID )
	{
		if( strcmp( fTypeID->raw_name(), raw_name ) == 0 )
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else
	{
		return false;
	}
}
tDynamicAllocator* tDynamicAllocator::fpDynamicAllocator = 0;
// FUNCTION: STARFLEETOP 0x006fc640
// FUNCTION: STARFLEETOP 0x006fc630
// FUNCTION: STARFLEETOP 0x006fc610
tCleanupGlobalPointer< tDynamicAllocator > tDynamicAllocator::fCleanupSingletion = &tDynamicAllocator::fpDynamicAllocator;

// FUNCTION: STARFLEETOP 0x006fc690
tDynamicAllocator* tDynamicAllocator::Instance()
{
	if( fpDynamicAllocator == 0 )
	{
		fpDynamicAllocator = new tDynamicAllocator;
	}

	return fpDynamicAllocator;
}

// FUNCTION: STARFLEETOP 0x006fc700
tDynamicAllocator::tDynamicAllocator()
{
	fAllocatorListLocked = false;
	fAllocatorList = 0;
}

// FUNCTION: STARFLEETOP 0x006fc710
tDynamicAllocator::~tDynamicAllocator()
{
	delete fAllocatorList;
}

// FUNCTION: STARFLEETOP 0x006fc750
void tDynamicAllocator::LockDownAllocator()
{
	if( fAllocatorListLocked )
	{
		return;
	}

	fAllocatorListLocked = true;

	for( int32u i = 0; i < fAllocatorList->size(); i++ )
	{
		( *fAllocatorList )[ i ].fAllocator->mAssignAllocID( i );
	}
}

// FUNCTION: STARFLEETOP 0x006fc790
void tDynamicAllocator::mAddToAllocList( const type_info& type, tAllocator* alloc )
{
	if( fAllocatorListLocked )
	{
		return;
	}

	if( !fAllocatorList )
	{
		fAllocatorList = new tAllocatorList;
	}

	tAllocatorInfo info;
	info.fTypeID = &type;
	info.fAllocator = alloc;

	fAllocatorList->push_back( info );

	std::sort( fAllocatorList->begin(), fAllocatorList->end() );
}

// FUNCTION: STARFLEETOP 0x006fcb40
tAllocatedClass* tDynamicAllocator::mAllocateClass( iAllocatorID typeAllocID )
{
	LockDownAllocator();

	int32 count = fAllocatorList->size();
	if( typeAllocID < 0 || typeAllocID >= count )
	{
		return 0;
	}

	const tAllocatorInfo& info = fAllocatorList->at( typeAllocID );
	return info.fAllocator->mAllocate();
}
