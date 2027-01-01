// Unit:      unsorted/tCastMgr.cpp
// Functions: 0x00675db0 to 0x00677010, 12 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)
#define TGENERICBMPASSET_OUT_OF_LINE_DESTRUCTOR 1	// MATCH-ONLY: this unit emits no copy of 0x0067c310
#define c_00684c00_destructor 1	// MATCH-ONLY: the factory's unwind states call one
#define tStaticTextAsset_constructor 1	// MATCH-ONLY: the factory expands it
#define TSTREAM_SWAP_CONSTRUCTOR 1	// MATCH-ONLY: 0x00676250 builds a tFileStream
#define TCONTROLASSET_CONSTRUCTOR_DECLARED 1	// MATCH-ONLY: this unit emits no copy of 0x00678ce0 and 0x0067acf0
#include "Tiger/tFile.h"
#include "unsorted/tListBox_Base.h"	// HYPOTHESIS: g_00c69100 is declared there for now
#include "unsorted/c_00692f60_Error.h"
#include "unsorted/tAsset.h"
#include "unsorted/tVisGroupAsset.h"
#include "unsorted/tButtonAsset.h"
#include <string.h>
#include <vector>
#include <map>
inline tBoundAsset::tBoundAsset() { field_5E = 0; field_5C = 0; }	// MATCH-ONLY: the original expands this constructor in the factory
#include "unsorted/tCastMgr.h"
// The classes are in unsorted/tCastMgr.h; empty lines keep the line numbers.
inline tBoundAsset::~tBoundAsset() {}	// MATCH-ONLY: tGenericRectAsset's implicit destructor (0x0067c130) expands it
inline tStaticTextAsset::tStaticTextAsset() {}	// the factory expands it; no copy of its own is known




























































































// FUNCTION: STARFLEETOP 0x00675db0
tCastMgr::tCastMgr()
	: field_108( 0x4000 )
{
	fn_00675d90();
}

#include "unsorted/fn_006782d0_map.h"
#include "unsorted/fn_00677bd0_Element.h"
#include "unsorted/ProjectivePoint.h"
#include "unsorted/tFileStream.h"
#include "Tiger/tsay.h"

tAsset* fn_00676a30( unsigned short type, int id );

// HYPOTHESIS: a global map of names to values at 0x00c69280 (head node at +4); 0x0067bd90 is
// its lower_bound, inlined here into find.
extern std::map< const tString*, int, less_ps > g_00c69280;

// FUNCTION: STARFLEETOP 0x00675ec0
int fn_00675ec0( const tString& name )
{
	std::map< const tString*, int, less_ps >::iterator it = g_00c69280.find( &name );
	if ( it == g_00c69280.end() )
		return 0;
	return (*it).second;
}

// FUNCTION: STARFLEETOP 0x00675f60
// FUNCTION: STARFLEETOP 0x00675f50
// FUNCTION: STARFLEETOP 0x00675f40
tString g_00c690d8;

// HYPOTHESIS: returns the name of the cast member an id identifies, or an empty string.
// FUNCTION: STARFLEETOP 0x00675f70
tString* fn_00675f70( int id )
{
	c_00677060_Result* found = g_00c69100.fn_00677060( id );
	if ( found )
		return &found->field_08;
	return &g_00c690d8;
}

// HYPOTHESIS: field_194 holds 0x34-byte entries whose dword at +0x30 is a length; this walks
// them until the running total reaches limit, adding the total before that entry to base.
// FUNCTION: STARFLEETOP 0x00675f90
int tCastMgr::fn_00675f90( unsigned int limit, int base )
{
	if ( base == 0 )
		return base;
	char* p = (char*)field_194._First;
	unsigned int total = 0;
	char* last = (char*)field_194._Last;
	for ( ; p != last; p += 0x34 )
	{
		unsigned int next = *(unsigned int*)( p + 0x30 ) + total;
		if ( limit <= next )
			return base + total;
		total = next;
	}
	return base;
}

// HYPOTHESIS: makes the cast file holding position pos current: finds the entry of field_194
// whose running length reaches pos and, when its number differs from field_1a4, closes field_108
// and opens the entry's file there by its name without the directory. Throws when it fails.
// FUNCTION: STARFLEETOP 0x00675fe0
unsigned char tCastMgr::fn_00675fe0( unsigned int pos )
{
	unsigned int total = 0;
	int index = 1;
	for ( fn_00675fe0_Entry* e = field_194._First; e != field_194._Last; e++, index++ )
	{
		if ( pos <= total + e->length )
		{
			if ( index != field_1a4 )
			{
				( &field_108 )->mClose();
				tString name( e->name + ".q3");
				tString path( name.mCharStr() );
				tString::iterator it = path.mStrRChr( '\\' );
				if ( it != path.end() )
				{
					tString tail( it + 1 );
					path = tail;
				}
				char* dest = field_04;
				strcpy( dest, path.mCharStr() );
				if ( !( &field_108 )->mOpenForRead( dest ) )
				{
					int id = fn_006741e0( "tQ3Error_Q3CAST_OpeningFile" );
					static tString sEmpty( g_0083b344 );
					tString text( g_00c690d0 ? g_00c690d0->fn_006740f0( id ) : sEmpty );
					text += " ";
					text += dest;
					throw c_00692f60_Error( text, 1 );
				}
				field_1a4 = index;
			}
			return 1;
		}
		total += e->length;
	}
	return 0;
}

class tCoopThread;

// MATCH-ONLY: whole-class specializations that only declare what the original calls out of line, so
// that VC6 calls the copies the original shares and emits none of its own: erase (0x0067c690), reserve (0x0067c5b0) and the
// inserts (0x00677960, 0x00678770) of the cast's files, and for the vector of assets _Destroy
// (0x006dfe40), size (0x00677940) and insert (0x0071b780), each by the one symbol it has.
namespace std
{
template<> class vector< CryptoPP::ProjectivePoint >
{
public:
	typedef CryptoPP::ProjectivePoint *iterator;
	iterator begin() { return _First; }
	iterator end() { return _Last; }
	unsigned int size() const { return _First == 0 ? 0 : _Last - _First; }
	CryptoPP::ProjectivePoint& operator[]( unsigned int _P ) { return *( begin() + _P ); }
	void reserve( unsigned int _N );
	CryptoPP::ProjectivePoint *insert( CryptoPP::ProjectivePoint *_P, const CryptoPP::ProjectivePoint& _X );
	void insert( CryptoPP::ProjectivePoint *_P, unsigned int _M, const CryptoPP::ProjectivePoint& _X );
	CryptoPP::ProjectivePoint *erase( CryptoPP::ProjectivePoint *_F, CryptoPP::ProjectivePoint *_L );
protected:
	allocator< CryptoPP::ProjectivePoint > _Alloc;
	iterator _First, _Last, _End;
};
template<> class vector< unsigned long >
{
public:
	unsigned long *end() { return _Last; }
	void insert( unsigned long *_P, unsigned int _M, const unsigned long& _X );
protected:
	allocator< unsigned long > _Alloc;
	unsigned long *_First, *_Last, *_End;
};
void _Construct( tCoopThread **_P, tCoopThread *const& _V );	// 0x006727e0
// The library's reserve, which the original expands for the vector of assets.
template<> class vector< tCoopThread* >
{
public:
	typedef tCoopThread **iterator;
	unsigned int size() const;
	unsigned int capacity() const { return _First == 0 ? 0 : _End - _First; }
	void reserve( unsigned int _N )
	{
		if ( capacity() < _N )
		{
			iterator _S = _Alloc.allocate( _N, (void *)0 );
			_Ucopy( _First, _Last, _S );
			_Destroy( _First, _Last );
			_Alloc.deallocate( _First, _End - _First );
			_End = _S + _N;
			_Last = _S + size();
			_First = _S;
		}
	}
protected:
	void _Destroy( tCoopThread **_F, tCoopThread **_L );
	iterator _Ucopy( tCoopThread *const *_F, tCoopThread *const *_L, iterator _P )
	{
		for ( ; _F != _L; ++_P, ++_F )
			_Construct( _P, *_F );
		return _P;
	}
	allocator< tCoopThread* > _Alloc;
	iterator _First, _Last, _End;
};
}
typedef std::vector< CryptoPP::ProjectivePoint > fn_00676250_files;

void fn_00676a00( unsigned short* p );

// HYPOTHESIS: the readers of a stream's numbers; the original expands them in 0x00676250 and their
// names are not known. The swap of four bytes is a call there.
static inline void fn_00676250_read( tStream& s, unsigned long& v )
{
	s.fn_slot2( &v, 4 );
	if ( s.fSwap )
		fn_00676a00( (unsigned short *)&v );
}

static inline void fn_00676250_read( tStream& s, unsigned short& v )
{
	s.fn_slot2( &v, 2 );
	if ( s.fSwap )
		v = (unsigned short)( ( v >> 8 ) | ( v << 8 ) );
}

// HYPOTHESIS: the text of an error by its name, expanded at each throw.
inline const tString& fn_00676250_text( const char *name )
{
	int id = fn_006741e0( name );
	static tString sEmpty( g_0083b344 );
	return g_00c690d0 ? g_00c690d0->fn_006740f0( id ) : sEmpty;
}

// MATCH-ONLY: 0x00677bd0's element with its constructor expanded.
struct fn_00676250_Element
{
	fn_00676250_Element() { field_b = 0; field_a = 0; field_c = 0; }

	tString	name;
	unsigned long	field_a;	// HYPOTHESIS: where the file's assets start
	unsigned long	field_b;
	unsigned long	field_c;	// HYPOTHESIS: the number of its assets
};

extern tSay g_00c693a0;
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences the warnings
// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980).
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( const char *message );
extern unsigned long g_00882ef8;	// HYPOTHESIS: the two tags a cast file may start with
extern unsigned long g_00882ef0;
extern const char g_00882f00[];	// HYPOTHESIS: the extension of an index of cast files

// HYPOTHESIS: opens the cast file name and reads its assets into field_170: those of the one file
// or, by the file's extension, of all the files an index lists.
// FUNCTION: STARFLEETOP 0x00676250
unsigned char tCastMgr::fn_00676250( char* name )
{
	bool isIndex = false;
	vfunction1();
	tString file( name );
	long dot = file.rfind( "." );
	tString extension = file.substr( dot + 1 );
	if ( extension == g_00882f00 )
		isIndex = true;
	tBufFile *input = &field_108;
	if ( !input->mOpenForRead( name ) )
	{
		tString text( fn_00676250_text( "tQ3Error_Q3CAST_OpeningFile" ) );
		text += " ";
		text += name;
		throw c_00692f60_Error( text, 1 );
	}
	tFileStream stream( input );
	unsigned long tag;
	unsigned short a, b, bits;
	unsigned long offset;
	try
	{
		fn_00676250_read( stream, tag );
		fn_00676250_read( stream, a );
		fn_00676250_read( stream, b );
		fn_00676250_read( stream, bits );
		fn_00676250_read( stream, offset );
	}
	catch ( ... )	// HYPOTHESIS: the type caught; the stream's readers throw strings
	{
		throw c_00692f60_Error( fn_00676250_text( "tQ3Error_Q3CAST_CorruptHeader" ), 1 );
	}
	if ( tag != g_00882ef8 && tag != g_00882ef0 )
		throw c_00692f60_Error( fn_00676250_text( "tQ3Error_Q3CAST_BadTag" ), 1 );
	if ( bits != 16 )
		throw c_00692f60_Error( fn_00676250_text( "tQ3Error_Q3CAST_WrongBitDepth" ), 1 );
	stream.mSetPos( offset );
	if ( isIndex )
	{
		fn_00676250_files& files = (fn_00676250_files&)field_194;
		int count;
		fn_00676250_read( stream, (unsigned long&)count );
		files.erase( files.begin(), files.end() );
		files.reserve( count );
		fn_00677bd0_Element element;
		for ( int i = 0; i < count; i++ )
		{
			element.fn_00677bf0( &stream );
			files.insert( files.end(), (const CryptoPP::ProjectivePoint&)element );
		}
	}
	else
	{
		unsigned long *info = (unsigned long *)field_160;
		fn_00676250_read( stream, info[2] );
		fn_00676250_read( stream, info[3] );
		fn_00676250_Element element;
		element.name = file.substr( 0, dot );
		element.field_a = stream.fFile->mFilePos();
		element.field_b = info[2];
		element.field_c = info[3];
		fn_00676250_files& files = (fn_00676250_files&)field_194;
		files.insert( files.end(), 1, (const CryptoPP::ProjectivePoint&)element );
	}
	unsigned int total = 0;
	unsigned int i;
	for ( i = 0; i < ( (fn_00676250_files&)field_194 ).size(); i++ )
		total += ( (fn_00676250_Element&)( (fn_00676250_files&)field_194 )[i] ).field_c;
	( (std::vector< tCoopThread* >&)field_170 ).reserve( total );
	int id = 1;
	for ( i = 0; i < ( (fn_00676250_files&)field_194 ).size(); i++ )
	{
		unsigned int count = ( (fn_00676250_Element&)( (fn_00676250_files&)field_194 )[i] ).field_c;
		stream.mSetPos( ( (fn_00676250_Element&)( (fn_00676250_files&)field_194 )[i] ).field_a );
		for ( unsigned int j = 0; j < count; j++ )
		{
			unsigned short type;
			fn_00676250_read( stream, type );
			tAsset *asset = fn_00676a30( type, id );
			if ( asset )
				asset->vfunction6( stream );
			else if ( !g_00c69414 )
			{
				const char *message = "error: bad asset!";
				( (fn_006c9980_Message)LogThreadEvent )( message );
				g_00c693a0.mSay( message );
			}
			if ( asset && (unsigned short)asset->field_5A < 0x99 )
				stream >> asset->field_08;
			if ( asset )
			{
				asset->field_04 = id;
				std::vector< unsigned long >& assets = (std::vector< unsigned long >&)field_170;
				assets.insert( assets.end(), 1, (const unsigned long&)asset );
				if ( asset->field_08.mStrLen() )
					( (fn_006782d0_map&)field_180 )[ &asset->field_08 ] = id;
			}
			id++;
		}
	}
	strncpy( field_04, name, 0x103 );
	field_04[0x103] = 0;
	field_1a4 = 0;
	fn_00675fe0( 1 );
	return true;
}

// HYPOTHESIS: byte-swaps a 32-bit value held as two 16-bit halves (network to host order).
// FUNCTION: STARFLEETOP 0x00676a00
void fn_00676a00( unsigned short* p )
{
	unsigned short b = p[1];
	unsigned short a = p[0];
	p[0] = (unsigned short)( ( b << 8 ) | ( b >> 8 ) );
	p[1] = (unsigned short)( ( a << 8 ) | ( a >> 8 ) );
}

// HYPOTHESIS: the two stores at the end of the factory are inline setters; their names are not known.
// As calls they take shares of VC6's inline budget, which decides which of the assets' base
// constructors below are expanded.
static inline void fn_00676a30_setType( tAsset* asset, unsigned short type ) { asset->field_30 = type; }
static inline void fn_00676a30_setId( tAsset* asset, int id ) { asset->field_04 = id; }
// MATCH-ONLY: leaves no code. Its two calls below take two more shares of that budget, so that
// tVisGroupAsset's constructor stays a call in kind 17 and tControlAsset's in kind 15, as in the
// original; with one call the second is expanded. What used that budget is not recovered.
static inline int fn_00676a30_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// HYPOTHESIS: makes an empty asset of the kind type names; id is stored in it (field_04).
// Kinds 2, 6, 7, 14, 19 and 20 make nothing.
// The original calls the base constructors out of line in some cases and expands them in others:
// tVisGroupAsset (0x0067acf0) in kind 17, tControlAsset (0x00678ce0) in 15 and 16, tBoundAsset
// (0x00678160) in 21 and 25, tBmpAsset (0x00678ae0) in 26; it expands tStaticTextAsset.
// FUNCTION: STARFLEETOP 0x00676a30
tAsset* fn_00676a30( unsigned short type, int id )
{
	tAsset* asset = 0;
	if ( id )
	{
		switch ( type )
		{
		case 1:
			asset = new tBmpAsset;
			break;
		case 4:
		case 5:
		case 22:
			asset = new tCastItem;
			break;
		case 17:
			asset = new tRadioGroupAsset;
			break;
		case 3:
			asset = new tVisGroupAsset( 0 );
			break;
		case 8:
			asset = new tPushBtnAsset;
			break;
		case 18:
			asset = new tPushRectAsset;
			break;
		case 23:
			asset = new tTextButtonAsset;
			break;
		case 12:
			asset = new tBrowserAsset;
			break;
		case 10:
			asset = new tValueBtnAsset;
			break;
		case 11:
			asset = new tSliderAsset;
			break;
		case 15:
			asset = new tScrollBoxAsset;
			break;
		case 16:
			asset = new tNavigatorAsset;
			break;
		case 13:
			asset = new tBoundAsset;
			break;
		case 21:
			asset = new tStaticTextAsset;
			break;
		case 24:
			asset = new tTableAsset;
			break;
		case 9:
			asset = new tTextEditAsset;
			break;
		case 25:
			asset = new tGenericRectAsset;
			break;
		case 26:
			asset = new tGenericBmpAsset;
			break;
		}
		if ( asset )
		{
			fn_00676a30_setType( asset, type );
			fn_00676a30_setId( asset, id );
			fn_00676a30_budget( (const int*)asset );
			fn_00676a30_budget( (const int*)asset );
		}
	}
	return asset;
}

// HYPOTHESIS: deletes every cast item held in field_170, closes the file and resets.
// FUNCTION: STARFLEETOP 0x00677010
void tCastMgr::vfunction1()
{
	std::vector<void *>::iterator it = field_170.begin();
	for ( ; it != field_170.end(); it++ )
	{
		tAsset* item = (tAsset*)*it;
		if ( item )
			delete item;
	}
	field_108.mClose();
	fn_00675d90();
}
