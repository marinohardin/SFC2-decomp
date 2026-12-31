// Unit:      unsorted/fn_00685000.cpp
// Functions: 0x00685090 to 0x00685ac0, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define tSpriteCntl_stream 1
#define fn_00685000_cpp 1	// MATCH-ONLY: the headers give 0x00685320 the constructors it expands
#define TNOTIFIEE_PLAIN_DESTRUCTOR	// MATCH-ONLY: no copies of the deleting destructors (unsorted/tNotifiee.h)
#define TOBJBASE_PLAIN_DESTRUCTOR	// (unsorted/tVisObject.h)
#define TOBJBASE_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: this unit makes no copy of the destructors
#define TVISOBJECT_OUT_OF_LINE_DESTRUCTOR
#define TVISOBJECT_OUT_OF_LINE_CONSTRUCTOR	// MATCH-ONLY: 0x00685320 calls these three constructors
#define TVISNOTIFIEE_OUT_OF_LINE_CONSTRUCTOR
#define TACTIONUSER_OUT_OF_LINE_CONSTRUCTOR
#define TRECT_CTOR_CLAIMED	// MATCH-ONLY: 0x00685a70 is claimed on the constructor (unsorted/tVisObject.h)
#define TMAINSTAGE_FN_00674A00 1// MATCH-ONLY: 0x00685320 calls slot 48 of the stage
#include <vector>
// MATCH-ONLY: the library's class with its members declared only, so that VC6 calls them and emits
// no copy; the constructor's is the one name of the folded 0x006dbb20.
namespace std { template<> class vector< unsigned short, allocator< unsigned short > >
{
public:
	explicit vector( const allocator< unsigned short >& al = allocator< unsigned short >() );
	vector( const vector& x );
	~vector();

protected:
	allocator< unsigned short >	m_allocator;
	unsigned short	*m_first;
	unsigned short	*m_last;
	unsigned short	*m_end;
};
}
template<> void std::vector< unsigned long >::insert( iterator _P, size_type _M, const unsigned long& _X );	// 0x0071b780
#include "unsorted/tSpriteCntl.h"
#include "Tiger/tStream.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_00685a90_owner.h"
#include "unsorted/fn_00685ac0_owner.h"
#include "unsorted/tVisObject.h"
#include "unsorted/tUIStage.h"
#include "unsorted/tVisSprite.h"
#include "unsorted/tFleetEntry.h"
#include "unsorted/tSeqScene.h"
#include "unsorted/tPushToggle.h"
#include "unsorted/tPushRect.h"
#include "unsorted/tTextButton.h"
#include "unsorted/tBrowser.h"
#include "unsorted/tSlider.h"
#include "unsorted/tScrollBox.h"
#include "unsorted/tNavigatorBox.h"
#include "unsorted/tRectShape.h"
#include "unsorted/tStaticText.h"
#include "unsorted/tTableBox.h"
#include "unsorted/tTextEdit.h"
#include "unsorted/tGenericRect.h"
#include "unsorted/tGenericBitmap.h"

extern tMainStage* g_00c690d0;

long fn_004d406d( const char* name );

// HYPOTHESIS: the elements' type; writes a vector, its length first, and returns the stream.
// FUNCTION: STARFLEETOP 0x00685090
tStream& fn_00685090( tStream& s, const std::vector<void*>& v )
{
	unsigned long n = v.size();
	s << n;
	for ( unsigned long i = 0; i < n; i++ )
		s << (unsigned long)v[ i ];
	return s;
}

class tCoopThread;

// HYPOTHESIS: the reader beside tStream::operator<<( unsigned long ), inline as that one is; the exe
// has no copy of it.
inline tStream& operator>>( tStream& s, unsigned long& v )
{
	s.fn_slot2( &v, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = ( (unsigned short*)&v )[1];
		unsigned short lo = ( (unsigned short*)&v )[0];
		( (unsigned short*)&v )[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		( (unsigned short*)&v )[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
	}
	return s;
}

// HYPOTHESIS: the elements' type; reads a vector, its length first, and returns the stream.
// MATCH-ONLY: the casts name the folded _Construct (0x006727e0), size (0x00677940) and insert
// (0x0071b780) by their one symbol each.
// FUNCTION: STARFLEETOP 0x00685140
tStream& fn_00685140( tStream& s, std::vector<void*>& v )
{
	unsigned long n;
	unsigned long value;
	s >> n;
	v.clear();
	( (std::vector<tCoopThread*>&)v ).reserve( n );
	for ( unsigned long i = 0; i < n; i++ )
	{
		s >> value;
		( (std::vector<unsigned long>&)v ).push_back( value );
	}
	return s;
}

// FUNCTION: STARFLEETOP 0x006852a0
class tStream& tSpriteCntl::fn_006852a0( class tStream& s )
{
	fn_00685140( fn_00685140( fn_00685140( s, field_08 ), field_18 ), field_28 );
	return s;
}

// FUNCTION: STARFLEETOP 0x006852e0
class tStream& tSpriteCntl::fn_006852e0( class tStream& s )
{
	fn_00685090( fn_00685090( fn_00685090( s, field_08 ), field_18 ), field_28 );
	return s;
}

// MATCH-ONLY: 0x00685320 expands these constructors, which other units define out of line.
inline tRadioGroup::tRadioGroup() : tVisNotifiee( fn_kInlineTwin )
{
	field_104 = 0;
	field_10c = 0;
	field_108 = 0;
}
inline tSeqScene::tSeqScene() { fn_0067dbc0(); }
inline tPushBtnBase::tPushBtnBase() {}
inline tPushBtn::tPushBtn() {}
inline tValueBtn::tValueBtn() : tButton( fn_kInlineTwin ) { field_140 = 0; }

// The object of an id: the one the stage has, or else a new one of the asset's kind.
// FUNCTION: STARFLEETOP 0x00685320
tVisObject *fn_00685320( int kind, int id )
{
	tVisObject *object = 0;
	if ( id )
	{
		if ( g_00c690d0 )
			object = g_00c690d0->vfunction49( id );
		if ( !object )
		{
			switch ( kind )
			{
			case 1:
				return new tVisSprite;
			case 17:
				return new tRadioGroup;
			case 22:
				return new tSeqScene;
			case 3:
				return new tVisGroup;
			case 8:
				return new tPushBtn;
			case 18:
				return new tPushRect;
			case 23:
				return new tTextButton;
			case 12:
				return new tBrowser;
			case 10:
				return new tValueBtn;
			case 11:
				return new tSlider;
			case 15:
				return new tScrollBox;
			case 16:
				return new tNavigatorBox;
			case 13:
				return new tRectShape;
			case 21:
				return new tStaticText;
			case 24:
				return new tTableBox;
			case 9:
				return new tTextEdit;
			case 25:
				return new tGenericRect;
			case 26:
				return new tGenericBitmap;
			}
		}
	}
	return object;
}

// Finds the child of the name given by the id the name is turned into.
// FUNCTION: STARFLEETOP 0x00685a90
tVisObject* fn_00685a90_owner::fn_00685a90( const tString& arg1 )
{
	return ( (fn_00685ac0_owner*)this )->fn_00685ac0( fn_004d406d( ( (tString&)arg1 ).mCharStr( 0 ) ) );
}

// HYPOTHESIS: the object is a tObjBase; searches it and then its children for the id at +0x48.
// FUNCTION: STARFLEETOP 0x00685ac0
tVisObject* fn_00685ac0_owner::fn_00685ac0( long id )
{
	tVisObject* found = 0;
	if ( ( (tVisObject*)this )->field_48 == id )
		found = (tVisObject*)this;
	for ( tVisObject* child = ( (tVisObject*)this )->field_24; child && !found; child = (tVisObject*)child->field_04 )
		found = ( (fn_00685ac0_owner*)child )->fn_00685ac0( id );
	return found;
}
