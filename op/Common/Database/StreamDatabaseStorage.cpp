// Unit:      Common/Database/StreamDatabaseStorage.cpp
#define DATABASEID_OUT_OF_LINE_COPY	// MATCH-ONLY: the ID's copy constructor is the out-of-line copy in unsorted/fn_00564870.cpp (0x00564909)
#define XSTRING_OUT_OF_LINE_COPY	// MATCH-ONLY: the copy constructor of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_FREEZE	// MATCH-ONLY: _Freeze of basic_string is called, never emitted here
#include "unsorted/fn_005b6086_istream.h"	// MATCH-ONLY: read and flush are called, never emitted here
#include "unsorted/fn_00428430_vector.h"	// MATCH-ONLY: the block's operator<< calls the game's range insert (0x00428430)
#include "Common/Database/Database.h"
#include "Common/Database/DatabaseObject.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#include "unsorted/fn_00404230_open.h"
#include <typeinfo.h>
// MATCH-ONLY: two members of the library's filebuf that the functions below call, forwarded to the
// copies in unsorted/fn_00404000.cpp by the names they are claimed under.
#include "unsorted/fn_0040499a_Obj.h"

template<> inline void std::filebuf::_Init( FILE* _Fp, _Initfl _Which )
{
	( (fn_0040499a_Obj *)this )->fn_0040499a( (char **)_Fp, _Which );
}

template<> inline std::filebuf* std::filebuf::close()
{
	return (std::filebuf *)( (fn_00404230_Obj *)this )->fn_00404267();
}

// MATCH-ONLY: as above, for the library's ios::init.
#include "unsorted/fn_004043de_Ios.h"

template<> inline void std::basic_ios< char, std::char_traits< char > >::init( std::streambuf* _S, bool _Isstd )
{
	( (fn_004043de_Ios *)this )->fn_004043de( _S, _Isstd );
}

// MATCH-ONLY: the library's ostream constructor, which calls init. CreateFileA expands it, and only
// one call deep does VC6 push init's arguments where the original does, so the forwarder above does
// not serve. The virtual base is found through the vbtable by hand: a cast to it adds a null test.
inline std::basic_ostream< char, std::char_traits< char > >::basic_ostream( std::streambuf* _S, bool _Isstd, bool _Doinit )
{
	if( _Doinit )
		( (fn_004043de_Ios *)( (char *)this + ( *(int **)this )[1] ) )->fn_004043de( _S, _Isstd );
}

// The library's istream constructor.
inline std::basic_istream< char, std::char_traits< char > >::basic_istream( std::streambuf* _S, bool _Isstd )
	: _Chcount( 0 )
{
	init( _S, _Isstd );
}

// MATCH-ONLY: the library's filebuf constructor, with its locale built by the game's copy of the locale's
// constructor (0x00404184) under the name it is claimed by. CreateFileA expands the filebuf's.
#include "unsorted/fn_00404184_Locale.h"

__forceinline std::_Uninitialized fn_00404184_build( std::locale* pLocale )
{
	( (fn_00404184_LocaleT<char> *)pLocale )->fn_00404184_LocaleT<char>::fn_00404184_LocaleT();
	return std::_Noinit;
}

template<> inline std::basic_filebuf< char, std::char_traits< char > >::basic_filebuf( FILE* _F )
	: _Loc( fn_00404184_build( &_Loc ) )
{
	_Init( _F, _Newfl );
}

// The four bytes every database file starts with.
extern const char g_007bb554[4];

// The index's iterator increment.
// MATCH-ONLY: written inline, where op/xtree leaves it out of line: ReleaseObjectsFromMemory has it
// expanded in its first loop, and the other functions here call it (0x0070d680).
typedef std::map< nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock >::_Imp fn_0070d680_tree;
template<> inline void fn_0070d680_tree::iterator::_Inc()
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

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x0070b2e0
// FUNCTION: STARFLEETOP 0x0070b3f0
tStreamDatabaseStorage::~tStreamDatabaseStorage()
{
	if( field_04 )
		CompactDatabaseFile();
	else
		SaveObjectsToFile();

	ReleaseObjectsFromMemory();
}

// HYPOTHESIS: an inline accessor, whose name and class are not known: with the typeid written in
// operator<< itself VC6 loads the object into another register.
inline const type_info& fn_0070b080_type( const tStreamDatabaseStorage::tBlock& block )
{
	return typeid( *block.field_20 );
}

// Writes the object's type name, then the object.
// MATCH-ONLY: defined here, not in address order: as the first function of the file VC6 writes its
// epilogue out twice. The original's file has operator>> (0x0070ac90) before it; once that is
// written here, this moves back above the destructor.
// FUNCTION: STARFLEETOP 0x0070b080
nDataStore::tOutput& operator<<( nDataStore::tOutput& output, tStreamDatabaseStorage::tBlock& block )
{
	std::string name = fn_0070b080_type( block ).raw_name();

	output << name << *block.field_20;

	return output;
}

// FUNCTION: STARFLEETOP 0x0070b560
void tStreamDatabaseStorage::CompactDatabaseFile()
{
	field_30.clear();

	for( std::map< tID, tBlock >::iterator it = field_1c.begin(); it != field_1c.end(); ++it )
	{
		it->second.fn_0070b560_set00( true );
		it->second.fn_0070b560_set04( 0 );
		it->second.SetStreamPos( 0 );
	}

	CreateFileA();
	SaveObjectsToFile();
}

// FUNCTION: STARFLEETOP 0x0070b600
std::streampos tStreamDatabaseStorage::tBlock::SetStreamPos( std::streampos pos )
{
	field_08 = pos;
	return pos;
}

// FUNCTION: STARFLEETOP 0x0070b630
void tStreamDatabaseStorage::ReleaseObjectsFromMemory()
{
	for( std::map< tID, tBlock >::iterator it = field_1c.begin(); it != field_1c.end(); it++ )
	{
		delete it->second.fn_0070b630_get20();
	}

	field_1c.clear();
	field_30.clear();
}

// FUNCTION: STARFLEETOP 0x0070b740
void tStreamDatabaseStorage::CreateFileA()
{
	std::ofstream file( field_08.c_str(), std::ios::out | std::ios::trunc | std::ios::binary );

	file.write( g_007bb554, sizeof( g_007bb554 ) );
	int32u count = 0;
	file.write( (const char*)&count, sizeof( count ) );
	file.write( (const char*)&field_18, sizeof( field_18 ) );
}

// FUNCTION: STARFLEETOP 0x0070b940
void tStreamDatabaseStorage::ReadObjectsFromFile()
{
	ReleaseObjectsFromMemory();

	std::ifstream file( field_08.c_str(), std::ios::in | std::ios::binary );

	if( file.is_open() )
	{
		char signature[4];
		file.read( signature, sizeof( signature ) );
		if( memcmp( signature, g_007bb554, sizeof( signature ) ) != 0 )
			throw std::string( "bad file signature" );

		int32u count;
		file.read( (char*)&count, sizeof( count ) );
		file.read( (char*)&field_18, sizeof( field_18 ) );

		for( int32u i = 0; i < count; i++ )
		{
			tBlock block;
			file >> block;

			if( block.fn_0070b630_get20() == 0 )
				field_30.push_back( block );
			else
				field_1c[block.fn_0070b630_get20()->GetID()] = block;
		}
	}
	else
		CreateFileA();
}

// FUNCTION: STARFLEETOP 0x0070bc80
void tStreamDatabaseStorage::RecoverData( tDatabase* pDatabase )
{
	for ( tObjectNode* node = field_20->_Left; node != field_20; Inc( node ) )
	{
		pDatabase->RecoverObjectFromStorage( node->field_40 );
	}
}

// FUNCTION: STARFLEETOP 0x0070bcf0
void tStreamDatabaseStorage::Store( const tID& id )
{
	field_1c[id].field_00 = true;
}

// FUNCTION: STARFLEETOP 0x0070bd10
void tStreamDatabaseStorage::SaveObjectsToFile()
{
	std::ofstream file( field_08.c_str(), std::ios::in | std::ios::out | std::ios::binary );

	for( std::map< tID, tBlock >::iterator it = field_1c.begin(); it != field_1c.end(); ++it )
	{
		if( it->second.fn_0070bd10_get00() )
			SaveBlock( file, it->second );
	}

	int32u count = field_1c.size() + field_30.size();
	file.seekp( sizeof( g_007bb554 ) );
	file.write( (const char*)&count, sizeof( count ) );
	file.write( (const char*)&field_18, sizeof( field_18 ) );
}

// FUNCTION: STARFLEETOP 0x0070bf70
tID tStreamDatabaseStorage::AddToStorage( tDatabaseObject* pObject )
{
	tID id( ++field_18 );
	pObject->SetID( id );

	tBlock block;
	block.fn_0070b560_set00( true );
	block.fn_0070bf70_set20( pObject );
	field_1c[id] = block;

	return tID( id, 0 );
}

// FUNCTION: STARFLEETOP 0x0070c0e0
void tStreamDatabaseStorage::Flush()
{
	SaveObjectsToFile();
	CompactDatabaseFile();
}

// FUNCTION: STARFLEETOP 0x0070c400
bool tStreamDatabaseStorage::FindBlockInFreeList( tBlock& block, int32u size )
{
	for( std::vector< tBlock >::iterator it = field_30.begin(); it != field_30.end(); ++it )
	{
		int32u blockSize = it->fn_0070c400_get04();
		if( blockSize >= size )
		{
			block.fn_0070b560_set04( blockSize );
			block.fn_0070c400_set08( it->fn_0070c400_get08() );
			field_30.erase( it );
			return true;
		}
	}

	return false;
}

// FUNCTION: STARFLEETOP 0x0070c490
void tStreamDatabaseStorage::Free( tID id )
{
	tBlock& block = field_1c[id];

	if( std::streampos( 0 ) != block.field_08 )
	{
		std::ofstream file( field_08.c_str(), std::ios::in | std::ios::out | std::ios::binary );

		int32u size = block.fn_0070c400_get04() | 0x80000000;
		file.seekp( block.fn_0070c400_get08() );
		file.write( (const char*)&size, sizeof( size ) );

		field_30.push_back( block );
	}

	block.fn_0070b630_get20()->Kill();

	int32u eraseCount = field_1c.erase( id );
	if( !(eraseCount == 1) )
	{
		nException::tValidationFailed failed( "eraseCount == 1", "F:\\Projects\\Taldren\\Projects\\Common\\Database\\StreamDatabaseStorage.cpp", 479 );
		failed.ReportException();
	}
}

}
