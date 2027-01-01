// tStrMgrCore.cpp: tStrMgrCore, the string-table core behind tgStrManager.

#define XTREE_OUT_OF_LINE_INSERT	// MATCH-ONLY: the trees' inserts are called (0x00627a80), never emitted here
#include "Tiger/tgStrMgr.h"
#include "Tiger/tbasicfile.h"
#include "unsorted/fn_00424e71_map.h"
#include "unsorted/fn_00424ea9_map.h"
// Name from the SDK library symbol at 0x00c3b650; a failed lookup returns it.
// FUNCTION: STARFLEETOP 0x00627170 _$E12
tString gErrStr( "???" );

// FUNCTION: STARFLEETOP 0x00627180
void tStrMgrCore::mDone( void )
{
	// MATCH-ONLY: as below, the erase (0x00424f27) is called by the name it is claimed under.
	{ fn_00424e71_map* map = (fn_00424e71_map*)&fn_00627180_map1; map->fn_00424f27( fn_00424e71_map::iterator( map->fHead->left ), fn_00424e71_map::iterator( map->fHead ) ); }
	// HYPOTHESIS: the member is a map<long, long> (mGetNumElements' _Lbound is that
	// instantiation), but this erase is the map<int, tString> one.
	// MATCH-ONLY: the erase (0x00424f9b) is called by the name it is claimed under.
	{ fn_00424ea9_map* map = (fn_00424ea9_map*)&fn_00627180_map2; map->fn_00424f9b( fn_00424ea9_map::iterator( map->fHead->left ), fn_00424ea9_map::iterator( map->fHead ) ); }
	for ( std::vector<tString *>::iterator it = fn_00627180_vec.begin(); it != fn_00627180_vec.end(); ++it )
	{
		delete *it;
	}
	fn_00627180_vec.clear();
	fn_00627180_count = 0;
}

// FUNCTION: STARFLEETOP 0x00627200
int tStrMgrCore::mGetStringIndex( const tString &s )
{
	std::map<tString, int, less_ss>::iterator it = fn_00627180_map1.find( s );
	if ( it != fn_00627180_map1.end() )
		return (*it).second;
	if ( fn_00627200_throwOnMiss )
		throw (eStrManagerErr)0;	// HYPOTHESIS: the original names this value; its enumerator is not recovered
	return 0;
}

// FUNCTION: STARFLEETOP 0x00627280
int tStrMgrCore::mGetStringIndex( const char *s )
{
	return mGetStringIndex( tString( s ) );
}

// FUNCTION: STARFLEETOP 0x006272e0
const tString &tStrMgrCore::mGetString( int index )
{
	if ( index > 0 && index <= fn_00627180_vec.size() )
		return *fn_00627180_vec[index - 1];
	if ( fn_00627200_throwOnMiss )
		throw (eStrManagerErr)2;	// HYPOTHESIS: the original names this value; its enumerator is not recovered
	return gErrStr;
}

// FUNCTION: STARFLEETOP 0x00627340
const tString &tStrMgrCore::mGetString( const char *s )
{
	return mGetString( mGetStringIndex( s ) );
}

// FUNCTION: STARFLEETOP 0x00627360
const tString &tStrMgrCore::mGetString( const tString &s )
{
	return mGetString( mGetStringIndex( s ) );
}

// FUNCTION: STARFLEETOP 0x00627380
long tStrMgrCore::mGetNumElements( long group )
{
	std::map<long, long>::iterator it = fn_00627180_map2.find( group );
	if ( it != fn_00627180_map2.end() )
		return (*it).second;
	return 0;
}

// FUNCTION: STARFLEETOP 0x006273e0
long tStrMgrCore::mGetNumElements( const char *group )
{
	return mGetNumElements( mGetStringIndex( group ) );
}

// FUNCTION: STARFLEETOP 0x00627400
const tString &tStrMgrCore::mGetRandStr( long group )
{
	if ( group > 0 && group <= fn_00627180_vec.size() )
	{
		long count = mGetNumElements( group );
		long index = group + rand() % count;
		return mGetString( index );
	}
	if ( fn_00627200_throwOnMiss )
		throw (eStrManagerErr)2;	// HYPOTHESIS: the original names this value; its enumerator is not recovered
	return gErrStr;
}

// FUNCTION: STARFLEETOP 0x00627470
const tString &tStrMgrCore::mGetRandStr( const char *group )
{
	return mGetRandStr( mGetStringIndex( group ) );
}

// FUNCTION: STARFLEETOP 0x00627490
const tString &tStrMgrCore::mGetGrpStr( long group, long element )
{
	if ( group > 0 && group <= fn_00627180_vec.size() )
	{
		if ( element > mGetNumElements( group ) )
		{
			if ( fn_00627200_throwOnMiss )
				throw (eStrManagerErr)1;	// HYPOTHESIS: the original names this value; its enumerator is not recovered
			return gErrStr;
		}
		return mGetString( group + element );
	}
	if ( fn_00627200_throwOnMiss )
		throw (eStrManagerErr)2;	// HYPOTHESIS: the original names this value; its enumerator is not recovered
	return gErrStr;
}

// FUNCTION: STARFLEETOP 0x00627520
const tString &tStrMgrCore::mGetGrpStr( const char *group, int element )
{
	return mGetGrpStr( mGetStringIndex( group ), element );
}

// FUNCTION: STARFLEETOP 0x00627540
unsigned char tStrMgrCore::mIsAnElement( long group, long element )
{
	if ( group > 0 && group <= fn_00627180_vec.size() )
	{
		if ( element > mGetNumElements( group ) )
		{
			if ( fn_00627200_throwOnMiss )
				throw (eStrManagerErr)1;	// HYPOTHESIS: the original names this value; its enumerator is not recovered
			return false;
		}
		return element <= mGetNumElements( group ) ? true : false;
	}
	if ( fn_00627200_throwOnMiss )
		throw (eStrManagerErr)2;	// HYPOTHESIS: the original names this value; its enumerator is not recovered
	return false;
}

// FUNCTION: STARFLEETOP 0x006275d0
unsigned char tStrMgrCore::mIsAnElement( const char *group, long element )
{
	return mIsAnElement( mGetStringIndex( group ), element );
}

// FUNCTION: STARFLEETOP 0x006275f0
unsigned char tStrMgrCore::mIsAnElement( long group, const tString &str )
{
	if ( group > 0 && group <= fn_00627180_vec.size() )
	{
		int count = mGetNumElements( group );
		for ( int i = 0; i < count; i++ )
		{
			if ( mGetString( group + i ) == str )
				return true;
		}
		return false;
	}
	if ( fn_00627200_throwOnMiss )
		throw (eStrManagerErr)2;	// HYPOTHESIS: the original names this value; its enumerator is not recovered
	return false;
}

// FUNCTION: STARFLEETOP 0x00627680
unsigned char tStrMgrCore::mIsAnElement( const char *group, const tString &str )
{
	return mIsAnElement( mGetStringIndex( group ), str );
}

// HYPOTHESIS: tWideCharFile (class name from the exe's symbol) reads a file of 16-bit
// characters through a tBasicFile in blocks of 0x400 characters; layout from mGetChar's
// accesses only.
class tWideCharFile
{
	public:
		tWideCharFile( tBasicFile &file, bool swap );
		unsigned short	mGetChar	( void );

		unsigned short	fn_006276a0_buffer[0x400];
		int				fn_006276a0_count;
		int				fn_006276a0_pos;
		unsigned char	fn_006276a0_swap;
		tBasicFile		*fn_006276a0_file;
};

// FUNCTION: STARFLEETOP 0x006276a0
unsigned short tWideCharFile::mGetChar( void )
{
	if ( fn_006276a0_pos >= fn_006276a0_count )
	{
		if ( fn_006276a0_count < 0 )
			return 0xffff;
		fn_006276a0_pos = 0;
		fn_006276a0_count = fn_006276a0_file->mRead( fn_006276a0_buffer, sizeof( fn_006276a0_buffer ) );
		if ( fn_006276a0_count & 1 )
			fn_006276a0_count--;
		fn_006276a0_count >>= 1;
		if ( fn_006276a0_count <= 0 )
		{
			fn_006276a0_count = -1;
			return 0xffff;
		}
		if ( fn_006276a0_swap )
		{
			// The original's byte swap: the test is reversed and the first character is
			// swapped each time, so the loop never runs for a block that was read.
			for ( int i = 0; i > fn_006276a0_count; i++ )
			{
				unsigned char *p = (unsigned char *)fn_006276a0_buffer;
				unsigned char c = p[0];
				p[0] = p[1];
				p[1] = c;
			}
		}
	}
	return fn_006276a0_buffer[fn_006276a0_pos++];
}

// HYPOTHESIS: a byte flag for the machine's byte order. The SDK library's symbol for it is
// gTigerEndianWord, a name fn_006A2EC0.cpp gives to another flag (0x00884900); named by address.
extern unsigned char g_0087ec34;

// HYPOTHESIS: the original inlines this into mLoadStringFile; the swap flag is the file's
// byte order against the machine's.
inline tWideCharFile::tWideCharFile( tBasicFile &file, bool swap )
{
	fn_006276a0_file = &file;
	fn_006276a0_swap = swap ^ g_0087ec34;
	fn_006276a0_count = 0;
	fn_006276a0_pos = 0;
}

// FUNCTION: STARFLEETOP 0x00627750
unsigned char tStrMgrCore::mLoadStringFile( tBasicFile &file, bool swap )
{
	tWideCharFile in( file, swap );
	tString key;
	key.mReserve( 0x81 );
	tString line;
	line.mReserve( 0x400 );
	long group = -1;
	iBasicStringElement c;

	do
	{
		c = 0;
		while ( true )
		{
			if ( c == '|' )
				break;
			c = in.mGetChar();
			if ( c == 0xffff )
				goto done;
		}

		int n = 0;
		key = "";
		c = 0;
		while ( true )
		{
			c = in.mGetChar();
			if ( c == '|' )
				break;
			if ( n >= 0x80 )
			{
				c = 0;
				while ( true )
				{
					if ( c == '|' )
						break;
					c = in.mGetChar();
					if ( c == 0xffff )
						goto done;
				}
				break;
			}
			key += c;
			n++;
			if ( c == 0xffff )
				goto done;
		}

		// MATCH-ONLY: view the member as the type whose insert the exe calls (0x0057f946); the
		// map<long, long> insert is another copy (0x006135a0).
		typedef std::map<int, long> tCountMapView;
		if ( key.mStrLen() )
		{
			group = fn_00627180_count;
			fn_00627180_map1[key] = fn_00627180_count;
			( *(tCountMapView *)&fn_00627180_map2 )[(long)fn_00627180_count] = 1;
		}
		else if ( group != -1 )
		{
			( *(tCountMapView *)&fn_00627180_map2 )[group]++;
		}

		line = "";
		c = 0;
		while ( true )
		{
			c = in.mGetChar();
			if ( c == 0xffff || c == '\r' || c == '\n' )
				break;
			line += c;
			if ( c == 0xffff )
				break;
		}

		// MATCH-ONLY: keeps vector::insert out of line, as the original's push_back calls it.
		typedef std::vector<tString *> tVec;
		void ( tVec::*pInsert )( tVec::iterator, tVec::size_type, tString *const & ) = &tVec::insert;
		tString *str = new tString( line );
		tVec &v = fn_00627180_vec;
		( v.*pInsert )( v.end(), 1, str );
		fn_00627180_count++;
	} while ( c != 0xffff );

done:
	return true;
}

// FUNCTION: STARFLEETOP 0x00627a30
unsigned char tStrMgrCore::mLoadStringFile( const char *name, bool swap )
{
	unsigned char result = false;
	tBasicFile *file = tBasicFile::mNewBasicFile();
	if ( file )
	{
		if ( file->mOpenForRead( name ) )
			result = mLoadStringFile( *file, swap );
		delete file;
	}
	return result;
}
