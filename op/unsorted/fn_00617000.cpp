// Unit:      unsorted/fn_00617000.cpp
// Functions: 0x00617055 to 0x00617fb0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>
#include <stdlib.h>
#include <string.h>
#include <vector>

#include "unsorted/fn_00616000_Error.h"
#include "unsorted/fn_006141b0_class.h"
#include "unsorted/MapObject.h"	// eMapObjectType

void fn_006123b0( const char* pText );

// HYPOTHESIS: the value kept in the map; 0x00614270 is its destructor.
class fn_00614270_Entry
{
public:
	~fn_00614270_Entry();
};

// HYPOTHESIS: the value kept in 0x00617080's container; its destructor is virtual, in slot 0.
class fn_00617080_Entry
{
public:
	virtual ~fn_00617080_Entry();
};

// HYPOTHESIS: the value kept in 0x00617140's container; 0x006140e0 is its destructor.
class fn_006140e0_Entry
{
public:
	~fn_006140e0_Entry();
};

// HYPOTHESIS: the owner is not known; a member, as 0x00616fd0 is.
class fn_006172c0_owner
{
public:
	void fn_00617080( std::vector< fn_00617080_Entry* >* pEntries );
	void fn_00617140( std::vector< fn_006140e0_Entry* >* pEntries );
	void fn_00617210( std::map< long, fn_006141b0_class* >* pEntries );
	void fn_006172c0( std::map< long, long >* pEntries );
};

// The map type the executable's one copy of erase (0x00612e70) is named for.
typedef std::map< char, eMapObjectType > fn_00612e70_map;

// HYPOTHESIS: the 0xa7 bytes the harness compares match; it stops there, because the funclet
// table has no parent for this function's catch block (0x006170ff), so the tail is unchecked.
// FUNCTION: STARFLEETOP 0x00617080
void fn_006172c0_owner::fn_00617080( std::vector< fn_00617080_Entry* >* pEntries )
{
	try
	{
		if ( pEntries == 0 )
			throw fn_00616000_Error( "oldContainer", fn_00619a20_Context() );
		std::vector< fn_00617080_Entry* >::iterator it = pEntries->begin();
		while ( it != pEntries->end() )
		{
			if ( *it != 0 )
				delete *it;
			it = pEntries->erase( it );
		}
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
}

// The analysis ends this function inside its catch block, as 0x00616fd0's.
// FUNCTION: STARFLEETOP 0x00617140
void fn_006172c0_owner::fn_00617140( std::vector< fn_006140e0_Entry* >* pEntries )
{
	try
	{
		if ( pEntries == 0 )
			throw fn_00616000_Error( "oldContainer", fn_00619a20_Context() );
		std::vector< fn_006140e0_Entry* >::iterator it = pEntries->begin();
		while ( it != pEntries->end() )
		{
			if ( *it != 0 )
				delete *it;
			it = pEntries->erase( it );
		}
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
}

// The analysis ends this function inside its catch block, as 0x00616fd0's.
// MATCH-ONLY: the casts name the shared erase by its one symbol.
// HYPOTHESIS: all but one register matches: the original passes erase's result through eax, the
// rebuilt code through ecx.
// FUNCTION: STARFLEETOP 0x00617210
void fn_006172c0_owner::fn_00617210( std::map< long, fn_006141b0_class* >* pEntries )
{
	try
	{
		if ( pEntries == 0 )
			throw fn_00616000_Error( "oldMap", fn_00619a20_Context() );
		std::map< long, fn_006141b0_class* >::iterator it = pEntries->begin();
		while ( it != pEntries->end() )
		{
			if ( ( *it ).second != 0 )
				delete ( *it ).second;
			(fn_00612e70_map::iterator&)it = ( (fn_00612e70_map*)pEntries )->erase( (fn_00612e70_map::iterator&)it );
		}
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
}

// The analysis ends this function inside its catch block, as 0x00616fd0's.
// MATCH-ONLY: the casts name the shared erase by its one symbol.
// FUNCTION: STARFLEETOP 0x006172c0
void fn_006172c0_owner::fn_006172c0( std::map< long, long >* pEntries )
{
	try
	{
		if ( pEntries == 0 )
			throw fn_00616000_Error( "oldMap", fn_00619a20_Context() );
		std::map< long, long >::iterator it = pEntries->begin();
		while ( it != pEntries->end() )
		{
			if ( ( *it ).second != 0 )
				delete (fn_00614270_Entry*)( *it ).second;
			(fn_00612e70_map::iterator&)it = ( (fn_00612e70_map*)pEntries )->erase( (fn_00612e70_map::iterator&)it );
		}
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
}

// HYPOTHESIS: the owner is not known. 0x00617cd0 fills four longs of its first argument's
// record (+0x40 to +0x4c) from a byte buffer through 0x00617d50, which does not use this.
struct fn_00617cd0_Record
{
	char fPad[0x40];
	long f40;
	long f44;
	long f48;
	long f4c;
};

class fn_00617cd0_owner
{
public:
	long fn_00617cd0( fn_00617cd0_Record* pRecord, const char* pData, int size );
	void fn_00617d50( long* pValue, int* pLeft, const void* pData );
};

// HYPOTHESIS: all but the last call's argument matches: the original forms it with
// lea eax,[esi+4], the rebuilt code advances esi and pushes it.
// FUNCTION: STARFLEETOP 0x00617cd0
long fn_00617cd0_owner::fn_00617cd0( fn_00617cd0_Record* pRecord, const char* pData, int size )
{
	if ( size > 0x10 )
		return 0x401;
	int left = size;
	if ( pData != 0 )
	{
		const long* pValues = (const long*)pData;
		fn_00617d50( &pRecord->f40, &left, pValues++ );
		fn_00617d50( &pRecord->f44, &left, pValues++ );
		fn_00617d50( &pRecord->f48, &left, pValues );
		fn_00617d50( &pRecord->f4c, &left, pValues + 1 );
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00617d50
void fn_00617cd0_owner::fn_00617d50( long* pValue, int* pLeft, const void* pData )
{
	*pValue = 0;
	if ( pData != 0 )
	{
		if ( *pLeft >= 4 )
		{
			*pValue = *(const long*)pData;
			*pLeft -= 4;
		}
		else if ( *pLeft > 0 )
		{
			memcpy( pValue, pData, *pLeft );
			*pLeft = 0;
		}
	}
}

// HYPOTHESIS: a block handed to 0x006184f0: the owner's +0xd8 twice, the data size, the data.
struct fn_00617e60_Block
{
	long f0;
	long f4;
	unsigned long fSize;
	char fData[4];
};

// HYPOTHESIS: the owner is not known; 0x006184f0 is a member of it.
class fn_00617e60_owner
{
public:
	void fn_00617e60( const void* pData, unsigned long size );
	void fn_006184f0( fn_00617e60_Block* pBlock );
	char fPad[0xd8];
	long fD8;
};

// FUNCTION: STARFLEETOP 0x00617e60
void fn_00617e60_owner::fn_00617e60( const void* pData, unsigned long size )
{
	fn_00617e60_Block* pBlock = (fn_00617e60_Block*)malloc( size + sizeof( fn_00617e60_Block ) );
	pBlock->f0 = fD8;
	pBlock->f4 = fD8;
	pBlock->fSize = size;
	memcpy( pBlock->fData, pData, size );
	fn_006184f0( pBlock );
}
