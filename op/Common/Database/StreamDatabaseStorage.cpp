// Unit:      Common/Database/StreamDatabaseStorage.cpp
#define XSTRING_OUT_OF_LINE_APPEND	// MATCH-ONLY: append of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_ERASE	// MATCH-ONLY: erase of basic_string is called, never emitted here
#define DATABASEID_OUT_OF_LINE_COPY	// MATCH-ONLY: the ID's copy constructor is the out-of-line copy in unsorted/fn_00564870.cpp (0x00564909)
#define XSTRING_OUT_OF_LINE_COPY	// MATCH-ONLY: the copy constructor of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_FREEZE	// MATCH-ONLY: _Freeze of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: the constructor calls the string's assign (0x00403b49)
#define DATASTORE_OUT_OF_LINE_BUFFER_GET	// MATCH-ONLY: tBuffer::Get is the out-of-line copy in unsorted/fn_0042A000.cpp (0x0042a31c)
#define DATASTORE_OUT_OF_LINE_READ	// MATCH-ONLY: operator>> calls the out-of-line tInput::Read (0x0042a377)
#define VECTOR_BYTE_FOLDED_CONSTRUCTOR	// MATCH-ONLY: operator>> builds its buffer's vector through 0x006dbb20
#define VECTOR_BYTE_FOLDED_DESTRUCTOR	// MATCH-ONLY: and destroys it through 0x00571a7a
#define DATASTORE_EXPANDED_DEFAULT_CTOR	// MATCH-ONLY: operator>> expands the buffer's constructor, SaveBlock calls it (0x0053b216)
#define OSTREAM_SEEK	// MATCH-ONLY: SaveBlock expands the library's seekp and tellp
#define ISTREAM_SEEK	// MATCH-ONLY: operator>> expands the library's tellg and seekg
#include "unsorted/fn_00402e5d_streambuf.h"	// MATCH-ONLY: the stream buffer's members are called, never emitted here
#define OSTREAM_DECLARED_WRITE	// MATCH-ONLY: write is called (0x0070c780), never emitted here
#include "unsorted/fn_005b6086_istream.h"	// MATCH-ONLY: read and flush are called, never emitted here
#include <vector>
// MATCH-ONLY: only the constructor, declared: the name the symbol table has for the folded 0x006dbb20.
namespace std
{
template<> class vector< unsigned short, allocator< unsigned short > >
{
public:
	explicit vector( const allocator< unsigned short >& _Al );
private:
	allocator< unsigned short > allocator;
	unsigned short* _First;
	unsigned short* _Last;
	unsigned short* _End;
};
}
#include "unsorted/fn_00428430_vector.h"	// MATCH-ONLY: the block's operator<< calls the game's range insert (0x00428430)
#include "Common/Database/Database.h"
#include "Common/Database/DatabaseObject.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Exceptions/Validate.h"
#define FN_004034A5_FILEBUF_EXPANDED	// MATCH-ONLY: the file streams' constructors and destructors expand the buffer's
#include "unsorted/fn_004034a5_filebuf.h"	// MATCH-ONLY: its other members are called, never emitted here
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
#include "unsorted/fn_004041d0_filebuf.h"












// The four bytes every database file starts with.
extern const char g_007bb554[4];

// Declared as defined elsewhere, so this unit only calls it (0x00450d17).
namespace std
{
template<> string __cdecl operator+( const string& _L, const char* _R );
}

namespace nDatabase
{
// 0x0088c884, by its name in the SDK library: the storage's file in the database's directory.
extern const char* DEFAULT_FILENAME;
}

// The index's insert (0x0070cf60) and its iterator increment (0x0070d680), in headers for the units
// that claim them; with the first, this unit's copy of the insert is the same.
#include "unsorted/fn_0070cf60_insert.h"
#include "unsorted/fn_0070d680_tree.h"
#include "unsorted/fn_0070d6d0_insert.h"











// HYPOTHESIS: the global's name is not known; 0x0070c770 sets it.
extern bool g_00c7fc9e;

// The SDK's inline functions of the buffer and its reader, expanded into operator>> below as in the
// original.
inline nDataStore::tBuffer::tBuffer()
{
	fBuffer.reserve( 0 );
}

inline nDataStore::tBuffer::~tBuffer()
{
}

inline nDataStore::tInput::tInput( const tBuffer* buffer ) :
	fInputFlags( fDefaultInputFlags ),
	fCleanUpBuffer( false ),
	fGetPos( 0 ),
	fBuffer( buffer )
{
	// MATCH-ONLY: validate( fBuffer ) written out with the original's file and line.
	if( !(fBuffer) )
	{
		nException::tValidationFailed failed( "fBuffer", ".\\DataStore\\DataStoreInput.cpp", 43 );
		failed.ReportException();
	}
}

inline void nDataStore::tInput::AddFlags( iInputFlags newFlags, bool replaceNewFlags )
{
	fInputFlags = replaceNewFlags ? newFlags : ( fInputFlags | newFlags );
}

namespace nDatabase
{

// Reads a block: its size, whose top bit marks a free one, then the buffer that holds the object's type
// name and the object. The rest of the block is skipped.
// FUNCTION: STARFLEETOP 0x0070ac90
std::istream& operator>>( std::istream& input, tStreamDatabaseStorage::tBlock& block )
{
	block.field_00 = false;
	block.field_08 = input.tellg();
	input.read( (char*)&block.field_04, sizeof( block.field_04 ) );

	if( block.field_04 & 0x80000000 )
	{
		block.field_20 = NULL;
		block.field_04 &= 0x7fffffff;

		nDataStore::tBuffer buffer;
		input >> buffer;

		int32 unused = block.field_04 - buffer.Size();
		if( unused > 0 )
			input.seekg( unused, std::ios::cur );
	}
	else
	{
		nDataStore::tBuffer buffer;
		input >> buffer;

		int32 unused = block.field_04 - buffer.Size();
		if( unused > 0 )
			input.seekg( unused, std::ios::cur );

		nDataStore::tInput data( &buffer );
		data.AddFlags( nDataStore::tInput::kReadCRC | nDataStore::tInput::kReadVersion, true );

		std::string name;
		data >> name;

		iAllocatorID allocID = tDynamicAllocator::Instance()->mGetAllocatorID( name.c_str() );
		// MATCH-ONLY: validate() written out with the original's file and line.
		if( !(allocID != kInvalidAllocatorID) )
		{
			nException::tValidationFailed failed( "allocID != kInvalidAllocatorID", "F:\\Projects\\Taldren\\Projects\\Common\\Database\\StreamDatabaseStorage.cpp", 150 );
			failed.ReportException();
		}

		block.field_20 = dynamic_cast< tDatabaseObject* >( tDynamicAllocator::Instance()->mAllocateClass( allocID ) );

		if( g_00c7fc9e )
		{
			block.field_20->fObjectVersion = 0;
			block.field_20->StreamIn( data );
		}
		else
			data >> *block.field_20;
	}

	return input;
}

// HYPOTHESIS: an inline accessor, whose name and class are not known: with the typeid written in
// operator<< itself VC6 loads the object into another register.
inline const type_info& fn_0070b080_type( const tStreamDatabaseStorage::tBlock& block )
{
	return typeid( *block.field_20 );
}

// Writes the object's type name, then the object.
// FUNCTION: STARFLEETOP 0x0070b080
nDataStore::tOutput& operator<<( nDataStore::tOutput& output, tStreamDatabaseStorage::tBlock& block )
{
	std::string name = fn_0070b080_type( block ).raw_name();

	output << name << *block.field_20;

	return output;
}

// MATCH-ONLY: leaves no code. Its call in the constructor takes the share of VC6's inline budget that
// keeps _Tidy (0x005da20a) a call for field_08 while the two temporaries' destructors expand it, as in
// the original; what used that budget there is not recovered.
inline int fn_0070b1b0_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4] + p[5] * p[6];
}

// FUNCTION: STARFLEETOP 0x0070b1b0
tStreamDatabaseStorage::tStreamDatabaseStorage( const std::string& name ) :
	field_04( true ),
	field_18( 0 )
{
	field_08 = name + "\\" + DEFAULT_FILENAME;

	ReadObjectsFromFile();
	fn_0070b1b0_budget( (const int*)this );
}

// The destructor of the storage's index is the compiler's own.
// FUNCTION: STARFLEETOP 0x0070b300 ??1?$map@VtID@nDatabase@@VtBlock@tStreamDatabaseStorage@2@U?$less@VtID@nDatabase@@@std@@V?$allocator@VtBlock@tStreamDatabaseStorage@nDatabase@@@6@@std@@QAE@XZ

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

}

// The SDK's inline functions of the writer, expanded into SaveBlock below as in the original.
inline nDataStore::tOutput::tOutput( int32u initSize ) :
	fOutputFlags( fDefaultOutputFlags ),
	fCleanUpBuffer( true ),
	fBuffer( new tBuffer( initSize ) )
{
	// MATCH-ONLY: validate( fBuffer ) written out with the original's file and line.
	if( !(fBuffer) )
	{
		nException::tValidationFailed failed( "fBuffer", ".\\DataStore\\DataStoreOutput.cpp", 33 );
		failed.ReportException();
	}
}

inline nDataStore::tBuffer* nDataStore::tOutput::Close( bool cleanUpBuffer )
{
	tBuffer* buffer = fBuffer;
	if( fBuffer != NULL )
	{
		if( cleanUpBuffer )
		{
			delete buffer;
			fBuffer = NULL;
			return NULL;
		}
		fBuffer = NULL;
	}
	return buffer;
}

inline nDataStore::tOutput::~tOutput()
{
	Close( fCleanUpBuffer );
}

inline void nDataStore::tOutput::AddFlags( iOutputFlags newFlags, bool replaceNewFlags )
{
	fOutputFlags = replaceNewFlags ? newFlags : ( fOutputFlags | newFlags );
}

inline const nDataStore::tBuffer* nDataStore::tOutput::GetBuffer() const
{
	return fBuffer;
}

namespace nDataStore
{
inline std::ostream& operator<<( std::ostream& outputStream, const tOutput& output )
{
	return outputStream << *output.GetBuffer();
}
}

namespace nDatabase
{

// HYPOTHESIS: an inline test, whose name and class are not known: with the comparison written in
// SaveBlock itself VC6 expands the constructor of streampos (0x00403e38), which the original calls.
inline bool fn_0070c100_is_set( const std::streampos& pos )
{
	return std::streampos( 0 ) != pos;
}

inline bool fn_0070c100_is_placed( const tStreamDatabaseStorage::tBlock& block )
{
	return fn_0070c100_is_set( block.field_08 );
}

// Writes a block: its size, then the buffer that holds the object. A block that has outgrown its place
// in the file is marked free there and moves to a free block that is large enough, or to the file's end.
// HYPOTHESIS: 97.60%: VC6 expands pubseekoff (0x0070ca80) in the last seek to the end, where the original
// calls it as in the two places before; the registers after it differ for that reason only.
// FUNCTION: STARFLEETOP 0x0070c100
void tStreamDatabaseStorage::SaveBlock( std::ofstream& file, tBlock& block )
{
	nDataStore::tOutput output;
	output.AddFlags( nDataStore::tOutput::kOutputVersion | nDataStore::tOutput::kOutputCRC, true );
	output << block;

	int32u size = output.GetBuffer()->Size();
	int32u blockSize = block.fn_0070c400_get04();

	if( size > blockSize )
	{
		if( fn_0070c100_is_placed( block ) )
		{
			int32u freeSize = blockSize | 0x80000000;
			file.seekp( block.fn_0070c400_get08() );
			file.write( (const char*)&freeSize, sizeof( freeSize ) );
			field_30.push_back( block );
		}

		if( FindBlockInFreeList( block, size ) )
		{
			file.seekp( block.fn_0070c400_get08() );
			blockSize = block.fn_0070c400_get04();
		}
		else
		{
			file.seekp( 0, std::ios::end );
			block.fn_0070c400_set08( file.tellp() );
			block.fn_0070b560_set04( size );
			blockSize = block.fn_0070c400_get04();
		}
	}
	else
	{
		if( fn_0070c100_is_placed( block ) )
			file.seekp( block.fn_0070c400_get08() );
		else
		{
			file.seekp( 0, std::ios::end );
			blockSize = size;
		}
	}

	file.write( (const char*)&blockSize, sizeof( blockSize ) );
	file << output;
	block.fn_0070b560_set00( false );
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

// MATCH-ONLY: the map's operator[] as 0x0070c490 expands it, which calls the map's insert (0x0070caa0).
struct fn_0070c490_map : public std::map< tID, tStreamDatabaseStorage::tBlock >
{
	typedef tStreamDatabaseStorage::tBlock tBlock;
	tBlock& at( const tID& _Kv )
	{
		iterator _P = insert( value_type( _Kv, tBlock() ) ).first;
		return ( ( *_P ).second );
	}
};

// FUNCTION: STARFLEETOP 0x0070c490
void tStreamDatabaseStorage::Free( tID id )
{
	tBlock& block = ( (fn_0070c490_map&)field_1c ).at( id );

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

// MATCH-ONLY: the ID's copy constructor again, after the functions that call the game's copy: the library's
// templates, which VC6 compiles last, expand it, as the claimed copies in unsorted/fn_0070C000.cpp do.
inline nDatabase::tID::tID( const tID& copy ) : nDataStore::tStreamable( copy ), fObjectID( copy.fObjectID ) {}
