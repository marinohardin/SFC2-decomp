// Unit:      unsorted/fn_00689000.cpp
// Functions: 0x00689030 to 0x00689590, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TCONTROL_SLOT46_TAKES_POINT 1	// MATCH-ONLY: see tControl.h
#include "unsorted/tControl.h"

// The class is in unsorted/tNavRect.h; empty lines keep the line numbers.
#include "unsorted/tNavRect.h"
#include "unsorted/tNavigatorBox.h"
#define C_00689740_ENTRY_CONSTRUCTOR 1	// MATCH-ONLY: see tAsset.h
#include "unsorted/tAsset.h"
#include "unsorted/tScrollNotifier.h"
#include "unsorted/fn_006795f0_write.h"


extern unsigned char g_00c69384;	// HYPOTHESIS: only its address is used

// FUNCTION: STARFLEETOP 0x00689030
void *tNavRect::vfunction41()
{
	return &g_00c69384;
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x00689040
tNavRect *tNavRect::fn_00689040( unsigned char flags )
{
	this->tNavRect::~tNavRect();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// MATCH-ONLY: 0x00689060 expands this, which another unit defines out of line.
inline tControl::~tControl() { fn_00686060(); }

// The body is empty in the original: all of it is the compiler's own work.
// FUNCTION: STARFLEETOP 0x00689060
tNavRect::~tNavRect()
{
}

// MATCH-ONLY: tObjBase's first slots as 0x006890e0 calls them. It sign-extends the four corners
// before the call through +0x20, as for int parameters (0x0046b776 and 0x004c5ad6 do too), while
// tObjBase::vfunction9 (0x0067cc70) is claimed with short ones.
class fn_006890e0_child
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9( int left, int top, int right, int bottom );
};

// Places the frame over the part of the content the notifier says is visible, to scale.
// FUNCTION: STARFLEETOP 0x006890e0
void tNavigatorBox::fn_006890e0()
{
	if ( !field_0x4 )
		return;
	tScrollNotifier *notifier = dynamic_cast< tScrollNotifier * >( field_0x4 );
	if ( notifier )
	{
		tPoint size= notifier->m20;
		tPoint pos = notifier->get_m18();
		tPoint content = notifier->m1c;
		tRect rect;

		int height = field_34.mHeight();
		int range = content.y > size.y ? content.y : size.y;
		int y = -pos.y;
		rect.top = ( y * height + range / 2 ) / range + field_34.top;
		rect.bottom = ( ( y + size.y ) * height + range / 2 ) / range + field_34.top;

		int width = field_34.mWidth();
		range = content.x > size.x ? content.x : size.x;
		int x = -pos.x;
		rect.left = ( x * width + range / 2 ) / range + field_34.left;
		rect.right = ( ( x + size.x ) * width + range / 2 ) / range + field_34.left;

		if ( field_24->field_4C )
			field_24->vfunction7( rect.left, rect.top );
		else
			((fn_006890e0_child *)field_24)->vfunction9( rect.left, rect.top, rect.right, rect.bottom );
	}
}

// FUNCTION: STARFLEETOP 0x00689260
void tNavigatorBox::vfunction37( tAsset *asset )
{
	tNavigatorAsset *navigator = dynamic_cast< tNavigatorAsset * >( asset );
	tControl::vfunction37( asset );
	if ( navigator )
	{
		field_34.mSet( 0, 0, navigator->field_B0, navigator->field_B2 );
		m08 = navigator->field_B4;
		if ( navigator->field_DC )
		{
			int image = fn_0067cc50( navigator->field_DC );
			int height = field_34.mHeight();
			fn_006849d0( image );
			fn_0067cd70( 0, height - field_34.mHeight() );
		}
		if ( navigator->field_E0 )
		{
			field_24->fn_006849d0( fn_0067cc50( navigator->field_E0 ) );
			tVisObject *child = field_24;
			c_tObjBase_Field4C *shape = child->field_4C;
			child->field_34.mOffset( shape->field_04, shape->field_06 );
			shape->field_04 = shape->field_06 = 0;
		}
		if ( m08.mStrLen() )
			fn_00684920( m08 );
	}
}

// HYPOTHESIS: the original used the copy of its rectangle in a call that is compiled out; which
// call is not known. MATCH-ONLY: the copy's stores stay only when such a call takes its address.
// FUNCTION: STARFLEETOP 0x00689380
void tNavigatorBox::vfunction8( const tRect *area )
{
	if ( field_10 )
	{
		tRect rect = field_34;
		if ( 0 )
			tObjBase::vfunction8( &rect );
		tObjBase::vfunction8( area );
	}
}

// The counterpart of 0x006890e0: scrolls the content to where the frame was moved.
// FUNCTION: STARFLEETOP 0x006893c0
void tNavigatorBox::fn_006893c0()
{
	int dx = field_24->field_34.left - field_34.left;
	int dy = field_24->field_34.top - field_34.top;
	tScrollNotifier *notifier = dynamic_cast< tScrollNotifier * >( field_0x4 );
	if ( notifier )
	{
		tPoint content = notifier->get_m1c();
		int width = field_34.mWidth();
		int height = field_34.mHeight();
		field_114 = 1;
		notifier->fn_00688270( -( content.x * dx / width ), -( content.y * dy / height ), false );
		field_114 = 0;
	}
}

// Writes tTableAsset's vector: the count, then each element.
// FUNCTION: STARFLEETOP 0x00689480
tStream& fn_00689480( tStream& s, std::vector<c_00689740_Entry>& v )
{
	fn_006795f0_write( s, v.size() );
	for ( std::vector<c_00689740_Entry>::iterator it = v.begin(); it != v.end(); ++it )
		fn_006795f0_write( fn_006795f0_write( s, it->field_00 ) << it->field_04, it->field_2C );
	return s;
}

void fn_00676a00( unsigned short* p );

// MATCH-ONLY: the library's insert (0x00689f30) by its address: under its own name this unit emits
// a copy of it.
struct fn_00689f30_vector : public std::vector<c_00689740_Entry> { void fn_00689f30( c_00689740_Entry* where, unsigned int n, const c_00689740_Entry& x ); void push_back( const c_00689740_Entry& x ) { fn_00689f30( end(), 1, x ); } };

// MATCH-ONLY: the original expands the long's reader twice in 0x00689590 and calls its swap
// (0x00676a00) the third time; this is the expanded form.
static inline tStream& fn_00689590_read( tStream& s, int& v )
{
	s.fn_slot2( &v, 4 );
	if ( s.fSwap )
	{
		unsigned short hi = ( (unsigned short*)&v )[1];
		unsigned short lo = ( (unsigned short*)&v )[0];
		hi = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
		lo = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
		( (unsigned short*)&v )[0] = hi;
		( (unsigned short*)&v )[1] = lo;
	}
	return s;
}

// Reads what 0x00689480 writes, and appends it to the vector.
// FUNCTION: STARFLEETOP 0x00689590
tStream& fn_00689590( tStream& s, std::vector<c_00689740_Entry>& v )
{
	int count;
	fn_00689590_read( s, count );
	for ( ; count; --count )
	{
		c_00689740_Entry entry;
		( (fn_00689f30_vector&)v ).push_back( entry );
		c_00689740_Entry& e = v.back();
		fn_00689590_read( s, e.field_00 );
		unsigned short* p = (unsigned short*)&e.field_2C;
		tStream& t = s >> e.field_04;
		t.fn_slot2( p, 4 );
		if ( t.fSwap )
			fn_00676a00( p );
	}
	return s;
}
