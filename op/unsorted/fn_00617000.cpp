// Unit:      unsorted/fn_00617000.cpp
// Functions: 0x00617055 to 0x00617fb0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <map>
#include <stdlib.h>
#include <string.h>
#include <vector>

#include "unsorted/fn_00614330_Owner.h"
#include "unsorted/fn_00616000_DirectPlayHolder.h"
#include "unsorted/fn_00616000_Error.h"
#include "unsorted/fn_006141b0_class.h"
#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00432c88_Object.h"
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
// Its size and the fields 0x00617bc0 reads fit DirectPlay's DPSESSIONDESC2.
struct fn_00617cd0_Record
{
	long f0;
	unsigned long f4;	// HYPOTHESIS: the session's flags
	GUID f8;	// HYPOTHESIS: the session's id
	GUID f18;
	unsigned long f28;	// HYPOTHESIS: the most players
	unsigned long f2c;	// HYPOTHESIS: the current players
	const char* f30;	// HYPOTHESIS: the session's name
	const char* f34;
	long f38;
	long f3c;
	long f40;
	long f44;
	long f48;
	long f4c;
};

// HYPOTHESIS: the 0x180-byte object 0x00617bc0 makes from a record; 0x006185e0 is its constructor.
class fn_006185e0_class
{
public:
	fn_006185e0_class( fn_0060f640_str name, GUID id, unsigned long flags, unsigned long maxPlayers,
		unsigned long players, const void* pData, int size );
	char fPad[0x180];
};

// HYPOTHESIS: 0x00617960 and 0x00617bc0 do not use this either; they are taken to be members
// because they sit beside the two that are.
class fn_00617cd0_owner
{
public:
	long fn_00617960( long hr );
	void fn_00617bc0( const fn_00617cd0_Record* pRecord, fn_006185e0_class** ppObject );
	long fn_00617cd0( fn_00617cd0_Record* pRecord, const char* pData, int size );
	void fn_00617d50( long* pValue, int* pLeft, const void* pData );
};

// The values fit DirectPlay's results (0x88770000 + n), turned into other codes.
// HYPOTHESIS: the tests and the order of the cases match. The original's default reads the
// argument from the stack again, once, and every other way to it jumps there; the rebuilt code
// keeps the argument in eax, so its table lookups use another register.
// FUNCTION: STARFLEETOP 0x00617960
long fn_00617cd0_owner::fn_00617960( long hr )
{
	long result;
	switch ( hr )
	{
	case 0:
		result = 0;
		break;
	case 0x887700dc:
		result = 0x46b;
		break;
	case 0x8877014a:
		result = 0x46e;
		break;
	case 0x8877000a:
		result = 0x46f;
		break;
	case 0x88770154:
		result = 0x470;
		break;
	case 0x8877001e:
		result = 0x401;
		break;
	case 0x88770028:
	case 0x8877003c:
	case 0x88770096:
		result = 0x1b;
		break;
	case 0x887700f0:
		result = 0x4da;
		break;
	case 0x80070057:
	case 0x88770078:
	case 0x88770186:
		result = 0x16;
		break;
	case 0x88770082:
	case 0x887700fa:
		result = 2;
		break;
	case 0x8877010e:
		result = 0x834;
		break;
	case 0x887700e6:
		result = 0x834;
		break;
	case 0x80004001:
		result = 1;
		break;
	case 0x88770005:
		result = 6;
		break;
	case 0x8877015e:
		result = 0x14b9;
		break;
	case 0x88770168:
	case 0x88770816:
		result = 0x1451;
		break;
	default:
		result = hr;
		break;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x00617bc0
void fn_00617cd0_owner::fn_00617bc0( const fn_00617cd0_Record* pRecord, fn_006185e0_class** ppObject )
{
	unsigned long flags = pRecord->f4;
	long data[4];
	data[0] = pRecord->f40;
	data[1] = pRecord->f44;
	data[2] = pRecord->f48;
	data[3] = pRecord->f4c;
	if ( flags & 0x20 )
		flags = 0x1000;
	*ppObject = new fn_006185e0_class( pRecord->f30, fn_00432c88_Object( pRecord->f8 ).m_0, flags,
		pRecord->f28, pRecord->f2c, data, sizeof( data ) );
}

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

// HYPOTHESIS: the value kept in 0x00617da0's map; +0x20 is a number no two entries share.
struct fn_00617da0_Entry
{
	char fPad[0x20];
	long f20;
};

// The library's lower_bound of that map is 0x00613240, in another unit.
typedef std::map< unsigned long, fn_00617da0_Entry* > fn_00617da0_map;
template<> fn_00617da0_map::_Imp::const_iterator fn_00617da0_map::_Imp::lower_bound( const unsigned long& _Kv ) const;

// MATCH-ONLY: the library's iterator step written inline, where op/xtree leaves it out of line:
// 0x00617da0 has it expanded.
template<> inline void fn_00617da0_map::_Imp::const_iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}

// HYPOTHESIS: the owner is not known.
class fn_00617da0_owner
{
public:
	long fn_00617da0( unsigned long key ) const;
	char fPad[0x80];
	fn_00617da0_map f80;
};

// The number of the key's entry, or the lowest one from 1 that no entry has.
// FUNCTION: STARFLEETOP 0x00617da0
long fn_00617da0_owner::fn_00617da0( unsigned long key ) const
{
	long number = 0;
	fn_00617da0_map::const_iterator it = f80.find( key );
	if ( it != f80.end() )
	{
		long found = ( *it ).second->f20;
		if ( found != 0 )
			return found;
	}
	bool used = true;
	while ( used )
	{
		used = false;
		++number;
		for ( it = f80.begin(); it != f80.end(); ++it )
		{
			if ( ( *it ).second->f20 == number )
			{
				used = true;
				break;
			}
		}
	}
	return number;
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

// Once a second: the rate from the bytes sent since the last time, less those still queued.
// FUNCTION: STARFLEETOP 0x00617eb0
void fn_00616000_DirectPlayHolder::fn_00617eb0()
{
	unsigned long now = g_00c3b62c->fn_00614330();
	if ( (unsigned long)f154 + 1000 < now )
	{
		float sent = 0.0f;
		unsigned long messages = 0;
		unsigned long bytes = 0;
		if ( v38( &messages, &bytes ) == 0 )
		{
			if ( (unsigned long)f14c < bytes )
				sent = 0.0f;
			else
				sent = (unsigned long)f14c - bytes;
		}
		f158 = ( (unsigned long)f150 + sent ) / ( ( now - f154 ) * 0.001f );
		f14c = (unsigned long)f14c - sent;
		f150 = 0;
		f154 = g_00c3b62c->fn_00614330();
	}
}

// HYPOTHESIS: a player; the list 0x00617fb0 adds it to is kept in the order of +0x1c.
struct fn_00617fb0_Player
{
	char fPad[0x1c];
	unsigned long f1c;
	char fPad20[0x18];
	long f38;
};

// MATCH-ONLY: the vector's members by the names the executable's one copy of each is known under.
class tCoopThread;
typedef std::vector< tCoopThread* > fn_00617fb0_vector;

// FUNCTION: STARFLEETOP 0x00617fb0
void fn_00616000_DirectPlayHolder::fn_00617fb0( std::vector< fn_00617fb0_Player* >* pPlayers, fn_00617fb0_Player* pPlayer )
{
	std::vector< fn_00617fb0_Player* >::iterator it = pPlayers->begin();
	int count = pPlayers->size();
	for ( int i = 0; i < count; ++it, ++i )
	{
		fn_00617fb0_Player* pOther = *it;
		if ( pOther->f1c >= pPlayer->f1c )
		{
			if ( pOther->f1c == pPlayer->f1c )
			{
				fn_006123b0( "Error: player should not have same id" );
				if ( v16() )
				{
					long data[2];
					data[0] = pPlayer->f38;
					data[1] = ( (fn_00617da0_owner*)this )->fn_00617da0( 0 );
					fn_006161f0( 0, fD8, data, sizeof( data ), 1, 4 );
				}
				return;
			}
			break;
		}
	}
	( (fn_00617fb0_vector*)pPlayers )->insert( (fn_00617fb0_vector::iterator)it, (tCoopThread* const&)pPlayer );
}
