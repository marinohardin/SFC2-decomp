//	tVisObject.h: tObjBase and tVisObject, the bases of the visual objects (tListBox_Base).
// Evidence:  class (RTTI; original file unknown)

#ifndef tVisObject_h
#define tVisObject_h 1

class tScrollBar;
class tObjBase;
class tVisObject;
class tString;
class tAsset;

// The original takes tRect from tbasic.h. The unit map has no place for a header without a unit of
// its own yet, so the part of it these units need is kept here. The members the compiler did not
// inline are out of line in the exe: mClip 0x004c2410, mMakeClippedRect 0x004c6376, mIsEmpty
// 0x0045f4e6, the default constructor 0x00685a70.
#ifndef	tbasic_tRect_h
#define	tbasic_tRect_h	1

struct tRect
{
	short	left;
	short	top;
	short	right;
	short	bottom;

#ifdef TRECT_CTOR_CLAIMED	// MATCH-ONLY: the unit that claims the out-of-line copy sees the body outside the class
	tRect();
#else
	inline tRect()
	{
		left = top = right = bottom = 0;
	}
#endif

	inline tRect( int sx, int sy, int ex, int ey )
	{
		left	= (short)sx;
		top		= (short)sy;
		right	= (short)ex;
		bottom	= (short)ey;
	};
	inline tRect( const tRect &T ) { left = T.left; top = T.top; right = T.right; bottom = T.bottom; }
	// 0x006985f0: takes the rectangle given into this one.
	void fn_006985f0( const tRect *r );
#ifdef fn_tBrowser_cpp	// MATCH-ONLY: declared in every unit it changes 0x0048eb9f and 0x0048e7be
	// HYPOTHESIS: 0x0068b7d0: gives a point of the rectangle, taken as its top left corner;
	// tBrowser's drawing (0x0068b320) hands it to the page.
	struct tPoint fn_0068b7d0() const;
#endif
	inline void mSet( int sx, int sy, int ex, int ey )
	{
		left	= (short)sx;
		top		= (short)sy;
		right	= (short)ex;
		bottom	= (short)ey;
	};
	inline tRect & operator = ( const tRect &T )
	{
		left	= T.left;
		top		= T.top;
		right	= T.right;
		bottom	= T.bottom;
		return *this;
	}

	inline unsigned char mIntersects( const tRect *pR )
	{
		return( ( left < pR->right ) && ( top < pR->bottom )
			&& ( right > pR->left ) && ( bottom > pR->top ) );
	};

	inline unsigned char mIsEnclosedBy( const tRect *pE ) const
	{
		return( ( pE->left <= left ) && ( pE->top <= top )
			&& ( pE->right >= right ) && ( pE->bottom >= bottom ) );
	};

	inline void mOffset( int deltaX, int deltaY )
	{
		left += (short)deltaX;  right  += (short)deltaX;
		top  += (short)deltaY;  bottom += (short)deltaY;
	};

#ifdef TRECT_CLIP_OUT_OF_CLASS
	inline void mClip( const tRect *pC );
#else
	inline void mClip( const tRect *pC )
	{
		if ( left < pC->left )		left	= pC->left;
		if ( top < pC->top )		top		= pC->top;
		if ( right > pC->right )	right	= pC->right;
		if ( bottom > pC->bottom )	bottom	= pC->bottom;
	};
#endif

	void mMakeClippedRect( const tRect *pClip, tRect *pNewRect ) const;

	// HYPOTHESIS: grows this rectangle to cover pR (the union); the original name is unknown.
	void fn_004c000f( const tRect *pR );

	// Out of line in the exe at 0x004c855e (defined in tScrollBar.cpp); tScrollBar::fn_004c84d7
	// (0x004c84d7) calls it.
	unsigned char mPointInside( int x, int y ) const;

#ifdef TRECT_ISEMPTY_OUT_OF_CLASS	// MATCH-ONLY: for the unit that claims 0x0045f4e6
	unsigned char mIsEmpty( void ) const;
#else
	inline unsigned char mIsEmpty( void ) const
	{
		return ( ( left >= right ) || ( top >= bottom ) );
	};
#endif

	inline int mWidth( void ) const
	{
		int		wd = right - left;
		return( wd >= 0 ? wd : 0 );
	};

	inline int mHeight( void ) const
	{
		int		ht = bottom - top;
		return( ht >= 0 ? ht : 0 );
	};
};

#ifdef TRECT_CTOR_CLAIMED
// FUNCTION: STARFLEETOP 0x00685a70
inline tRect::tRect()
{
	left = top = right = bottom = 0;
}
#endif

#endif	// tbasic_tRect_h

// tPoint from the SDK's tbasic.h, kept here for the same reason as tRect.
#ifndef	tbasic_tPoint_h
#define	tbasic_tPoint_h	1

struct tPoint
{
	short	x;
	short	y;

	tPoint() {}

// MATCH-ONLY: the unit that claims the out-of-line copy sees the body outside the class.
#if defined( TPOINT_CTOR_CLAIMED )
	tPoint( short _x, short _y );
#else
	tPoint( short _x, short _y ) : x( _x ), y( _y ) {}
#endif
	tPoint( const tPoint& point );
};

// The copy is out of line in the exe at 0x004c1d5f (a COMDAT, first emitted by tDropList's unit,
// where 0x004c1b21 passes a tPoint by value); 0x0068c7e0 and 0x00694980 call it too.
#ifndef TPOINT_COPY_DECLARED	// MATCH-ONLY: for the units built for speed, whose own copy is padded
// FUNCTION: STARFLEETOP 0x004c1d5f
inline tPoint::tPoint( const tPoint& point ) : x( point.x ), y( point.y ) {}
#endif

#if defined( TPOINT_CTOR_CLAIMED )
// FUNCTION: STARFLEETOP 0x005e0d3a
inline tPoint::tPoint( short _x, short _y ) : x( _x ), y( _y ) {}
#endif

#endif	// tbasic_tPoint_h

struct c_tListBox_Base_Item;
struct c_tScrollBar_FieldA8;

// HYPOTHESIS: the object at +0x14 is the surface the visual objects draw on (tSurface.h):
// tListBox_Base::vfunction44 (0x004c679a) fills a rectangle on it with 0x00675470.
class tSurface;

// HYPOTHESIS: the object at tObjBase +0x10 that a surface is shown on; 0x00693fc0 copies the
// pixels of a surface inside a rectangle to it at a position (tSurface::vfunction8, 0x00675a00).
class c_tObjBase_Field10
{
public:
	void fn_00693fc0( int width, void *pixels, int x, int y, const tRect *rect, unsigned char b );
};

// HYPOTHESIS: what the object at tObjBase +0x4c points to (the shape the object answers to
// when it is hit): 0x0067cf10 passes its address, and the point relative to +0x3c, to 0x00696b40;
// 0x0067cf70 sets +0x34 from its +0x4 and +0x6 and the rectangle's size from its +0x0 and +0x2.
struct c_tObjBase_Field4C
{
	short field_00;
	short field_02;
	short field_04;
	short field_06;
};

// HYPOTHESIS: 0x00696b40 tests whether the point (relative to the object) hits the shape; a
// free function, since 0x0067cf10 pushes the shape as its first argument and pops all three.
bool fn_00696b40( c_tObjBase_Field4C *shape, int x, int y );

// HYPOTHESIS: the event record that tObjBase::vfunction31 (slot 30, 0x0067d1c0) takes: the
// type is read first (0x0067d1c0 handles types 1 to 7 as mouse events with the x at +0x4 and the
// y at +0x8, and hands the other types on), tVisGroup compares it with 0x15 and passes the
// words after it to its state machine (0x0067f010). The record was first seen in
// tListBox_Base (0x004c63dd), type 0xd comes from a tScrollBar.
struct c_tListBox_Base_Event
{
	int field_00;	// the event type
	int field_04;	// HYPOTHESIS: the x of a mouse event
	int field_08;	// HYPOTHESIS: the y of a mouse event
	int field_0C;	// HYPOTHESIS: the sender's +0x48 (0x004c8a57)
	tObjBase *field_10;	// the sender
	int field_14;	// the scroll action, 1 to 9
	int field_18;	// the position for action 3
	tObjBase *field_1C;	// the object the event is for
};

// tObjBase: vftable 0x0079ee08, 36 slots (the destructor in slot 3), constructor 0x0067cb70.
// The layout is read from the constructor and from the 25 functions of 0x0067cb70 to 0x0067d590:
// the objects form a tree (+0xc the parent, +0x24 the first child and +0x28 the last, +0x4 the
// next and +0x8 the previous child of the same parent). All 36 slots are declared. The font
// tListBox_Base keeps at +0xb0 is not a tObjBase: it is a tBitmapFontEx (tBitmapFontEx.h), whose
// slots 2 and 4 are not tObjBase's slots 2 (0x0067d3a0) and 4 (0x0067d4d0). Slot 29 (0x0067d160)
// is overridden by tVisGroup, tScrollBar, tSeqScene and tMetaMapControl (0x005e4089, its vftable
// 0x007b50b0 holds it at slot 29), slot 30 (0x0067d1c0) by tVisGroup, tListBox_Base, tScrollBar
// and tMetaMapControl (0x005e4470): one event type, c_tListBox_Base_Event.
class tObjBase
{
public:
	// 0x0067cb70: sets vftable 0x0079ee08 and +0x4 to +0x5c.
	tObjBase();
	// 0x0067d870: moves pForm in front of pChild in this object's list, or to the front when pChild
	// is 0; the fleet panel's constructor repeats it until its fleet form's +0x8 is clear.
	void fn_0067d870( tVisObject *pForm, tVisObject *pChild );
#ifdef TOBJBASE_FN_0067D7B0	// MATCH-ONLY: seen by the unit of 0x0067d7b0 alone
	// HYPOTHESIS: the counterpart of 0x0067d870: moves a child behind another one, or to the end.
	void fn_0067d7b0( tVisObject *pChild, tVisObject *pAfter );
#endif
	// Out of line members of 0x0067cb70 to 0x0067d590 that are not in the vftable: 0x0067cd70
	// moves the object and its children by an offset, 0x0067cee0 sets bit 5 of +0x40 and tells
	// the parent, 0x0067cf70 sets the object's shape and its visible flag, 0x0067d310 gives up
	// the capture of +0x2c, 0x0067d4a0 sets +0x14 on the object and its children.
	void fn_0067cd70( int dx, int dy );
	void fn_0067cee0();
	void fn_0067cf70( c_tObjBase_Field4C *shape, unsigned char visible );
	bool fn_0067d310( tObjBase *child );
	void fn_0067d4a0( tSurface *surface );
	// 0x0046c408 sets bit 3 of +0x40 from the low bit of the value and tells the parent
	// (tMetaMapControl's constructor (0x005e2f95) calls it directly with 1).
	virtual void vfunction1( unsigned int n );
	// 0x0067d350: +0x30 takes the object (the capture); true when it was taken.
	virtual bool vfunction2( tObjBase *a );
	// 0x0067d3a0: the counterpart of vfunction2: when +0x30 is set, asks it the same and clears
	// +0x30 on true; when none is set, calls its own slot 12 (+0x30) and goes on to the parent.
	virtual bool vfunction3();
#ifdef TOBJBASE_PLAIN_DESTRUCTOR
	// MATCH-ONLY: as TNOTIFIEE_PLAIN_DESTRUCTOR (unsorted/tNotifiee.h), for the visible objects.
	virtual void *vfunction4( unsigned int flags );
	~tObjBase();
#else
	virtual ~tObjBase();
#endif
	// 0x0067d4d0: puts a child into this object's list before the first whose +0x44 is not
	// less than its own; returns the child.
	virtual tObjBase *vfunction5( tObjBase *child );
	// 0x0067d590: takes a child out of this object's list (and releases the capture); the
	// second value says whether to call the child's slot 17 first. Returns the child.
	virtual tObjBase *vfunction6( tObjBase *child, char flag );
	virtual void vfunction7( int x, int y );	// 0x0067cd50: places the object at a position (the fleet entry's 0x004c2f74)
	// +0x1c draws the object inside the area given (0x0067d040); tMetaMapControl's
	// override (0x005e3fdd) calls it first with its own area.
	virtual void vfunction8( const tRect *area );
	// 0x0067cc70: sets the rectangle at +0x34 and tells the parent.
	// Its callers sign-extend the four values (0x004c7732, 0x0067d6a0, 0x006890e0), so they are ints.
	virtual void vfunction9( int left, int top, int right, int bottom );
	virtual int vfunction10();	// 0x0046c436
	virtual bool vfunction11();	// +0x28: tControl's override (0x004c0942) returns a flag
	virtual void vfunction12();	// +0x2c
	virtual void vfunction13(); virtual bool vfunction14();
	virtual void vfunction15( bool a );
#ifdef TVISSTATEOBJECT_STATE_MEMBERS	// MATCH-ONLY: in every unit these signatures change 0x0048eb9f
	// Slots 16 and 17 as 0x00685b70 calls them.
	virtual bool vfunction16(); virtual void vfunction17( bool a );
#else
	virtual void vfunction16(); virtual void vfunction17();
#endif
	virtual void vfunction18();	// 0x0067ce20: hides the object and its children, tells the parent, gives up the capture
#ifdef TOBJBASE_FN_00681FA0	// MATCH-ONLY: slots 18, 21 and 24 to 26 as 0x00681fa0 calls them, seen by its unit alone
	virtual bool vfunction19();
#else
	virtual void vfunction19();
#endif
	virtual int vfunction20(); virtual void vfunction21( int n );	// HYPOTHESIS: +0x4c reads a control's value and +0x50 sets its state (the fleet entry's 0x004c27a8)
#ifdef TOBJBASE_FN_00681FA0
	virtual bool vfunction22();
#else
	virtual void vfunction22();
#endif
	virtual void *vfunction23();	// 0x0046c452: returns the address 0x00c692a8
	virtual void vfunction24( const tString &s );	// 0x00401038 (an empty function with one argument); tFleetEntry's classes pass a tString
#ifdef TOBJBASE_FN_00681FA0
	virtual int vfunction25( const tString &name );
	virtual bool vfunction26( const tString &name, tString *s );
	virtual bool vfunction27( const tString &name, int n );
#else
	virtual void vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
#endif
	virtual bool vfunction28( int a, tString *b );	// 0x0046c464: puts a string in the second argument, returns false
	virtual bool vfunction29( int a, int *b );	// 0x0046c458: clears *b, returns false
	// 0x0067d160: walks the children, calling a child's +0x58 handler (when bit 3 of its +0x40
	// is set) and its slot 29 (+0x74).
	virtual void vfunction30();
	// 0x0067d1c0: the event handler: +0x54 first, then the capture holder (+0x2c) for mouse
	// events (types 1 to 7), then the children; true when handled.
	virtual bool vfunction31( c_tListBox_Base_Event *event );
	// 0x0067cbf0: hands the area to the parent's slot 31.
	virtual void vfunction32( const tRect *area );
	// 0x0067cc10: when bit 0 of +0x40 is set, has the area take in the object's rectangle
	// (0x006985f0) and hands it to each child's slot 32.
	virtual void vfunction33( tRect *area );
	// 0x0046c477: returns a copy of the rectangle given.
	virtual tRect vfunction34( tRect r );
	// 0x0067d450: sets +0x10 (and +0x14 from it) on this object and, through slot 34, its children.
	virtual void vfunction35( c_tObjBase_Field10 *target );
	// 0x0067cf10: true when the point lies inside the rectangle at +0x34 (and in +0x4c's shape).
	virtual bool vfunction36( int x, int y );
	// HYPOTHESIS: field types and names unknown; +0x34 is the object's rectangle. The constructor
	// (0x0067cb70) sets +0x4 to +0x5c, so these are tObjBase's.
	// +0x4 and +0x8 link the objects beside this one, one each way (0x004c692a walks
	// both chains).
	tVisObject *field_04;
	tVisObject *field_08;
	// +0xc holds the parent; tScrollBar's destructor (0x004c8201) hands itself to
	// it through 0x0067d311 when its +0x80 is set.
	tVisObject *field_0C;
	c_tObjBase_Field10 *field_10;
	tSurface *field_14;
	// HYPOTHESIS: +0x18 is the child 0x0067d160 and 0x0067ce90 walk with; +0x1c holds flags whose bit 0 says the walk is done; +0x20 counts the children.
	tVisObject *field_18;
	int field_1C;
	int field_20;
	tVisObject *field_24;	// +0x24 is the first child, its siblings follow through +0x4 (the fleet entry's 0x004c2aba)
	tVisObject *field_28;	// the last child
	tVisObject *field_2C;	// the child that has the capture (0x0067d2d0, 0x0067d310)
	tObjBase *field_30;	// the object given by vfunction2
	tRect field_34;
	tPoint field_3C;	// HYPOTHESIS: a position; tSurface's constructor (0x00675080) sets it to its x and y
	int field_40;	// HYPOTHESIS: flags; tListBox_Select::vfunction31 handles a click only when bit 0 is set
	int field_44;	// HYPOTHESIS: an order (-1 for none): 0x0067d4d0 puts a child before the first one whose +0x44 is not less; the fleet panel's constructor (0x0048bd4d) sets its fleet form's to 3000
	int field_48;
	c_tObjBase_Field4C *field_4C;
	int field_50;
	// HYPOTHESIS: a handler tried before the object's own slot 30: 0x0067d1c0 calls it with the event and the object.
	bool ( *field_54 )( c_tListBox_Base_Event *event, tObjBase *object );
	// HYPOTHESIS: a function 0x0067d160 calls on a child with bit 3 of +0x40 set.
	void ( *field_58 )( tObjBase *object );
	int field_5C;
};
typedef char tObjBase_size_check[ sizeof( tObjBase ) == 0x60 ? 1 : -1 ];

// tVisObject: vftable 0x007a2340.
class tVisObject : public tObjBase
{
public:
	// HYPOTHESIS: inline; tScrollBar's constructor (0x004c8113) sets the vftable and +0x60 in place.
	// The unit of the out-of-line copy (0x006870b0) defines TVISOBJECT_OUT_OF_LINE_CONSTRUCTOR and
	// gives the body.
#ifdef TVISOBJECT_OUT_OF_LINE_CONSTRUCTOR
	tVisObject();
#else
	tVisObject()
	{
		field_60 = 0;
	}
#endif
#ifdef fn_00685000_cpp	// MATCH-ONLY: the unit of 0x00685320 alone, which calls the constructor and expands it
	__forceinline tVisObject( fn_eInlineTwin ) { field_60 = 0; }
#endif
	~tVisObject();	// virtual through tObjBase's, as in the classes below it
	// HYPOTHESIS: slot 37 of the vftable (0x004c00a8: takes +0x48 from the asset's +0x4). Declared
	// non-virtual here until tScrollBar, tVisGroup, tSeqScene and the others that declare their own
	// vfunction37 with other signatures are given the same one; a virtual would shift their slots.
	void vfunction37( tAsset *asset );
	// HYPOTHESIS: a member of tVisObject or tObjBase; it lies in the SDK library range.
	void fn_006849d0( int a );
	// HYPOTHESIS: a member of tVisObject; tListBox_Base::vfunction31 calls it directly after scrolling.
	void fn_0045f4c2();
	// HYPOTHESIS: a member of tVisObject; tListBox_Base::vfunction58 calls it directly after
	// changing an item's key.
	void fn_0045f4ec();
	// HYPOTHESIS: a member of tVisObject in the SDK library range; tListBox_Select::vfunction66
	// calls it directly when its flag is set and bit 0 of field_40 is clear.
	void fn_0067ce90();
	// tScrollBar's destructor (0x004c8201) and vfunction31 (0x004c8587) call tObjBase's
	// fn_0067d310 on the object at +0xc with themselves: the base's member, inherited here,
	// so tVisObject declares no member of its own for it.
	// HYPOTHESIS: a member of tVisObject in the SDK library range; tScrollBar::vfunction31
	// (0x004c8587) calls it on the object at +0xc with itself when a press starts, and goes on
	// only when it returns true. Its pair is 0x0067d310.
	bool fn_0067d2d0( tVisObject *object );
	int fn_0067cc50( int a );	// HYPOTHESIS: in the SDK library range; tScrollBar::mLoad (0x004c878a)

	// HYPOTHESIS: the object ends at +0x64: tScrollBar's constructor (0x004c8113) starts its own
	// members there.
	int field_60;
};

// The opening braces share the signature's line: each first line record quotes a text no unit has.
#ifndef TOBJBASE_OUT_OF_LINE_DESTRUCTOR	// for units that do not expand it
// FUNCTION: STARFLEETOP 0x004c00a1
inline tObjBase::~tObjBase() {
}
#endif
// A unit that only calls a derived class's destructor defines TVISOBJECT_OUT_OF_LINE_DESTRUCTOR and
// emits no copy of this one.
#ifndef TVISOBJECT_OUT_OF_LINE_DESTRUCTOR
// FUNCTION: STARFLEETOP 0x004c00b5
// FUNCTION: STARFLEETOP 0x004c00d1
// The second, speed-built body at 0x006870f0 is tVisSprite's implicit one (fn_00687000.cpp).
inline tVisObject::~tVisObject() {
	if ( field_60 )
		fn_006849d0( 0 );
}
#endif

typedef char tVisObject_size_check[ sizeof( tVisObject ) == 0x64 ? 1 : -1 ];

// MATCH-ONLY: the claimed out-of-class form of tRect::mClip, for the unit that emits it. For every
// other unit the body stays inside the class: defined outside, it changes the code VC6 generates
// for 0x0048e7be.
#ifdef TRECT_CLIP_OUT_OF_CLASS
// FUNCTION: STARFLEETOP 0x004c2410
inline void tRect::mClip( const tRect *pC )
{
	if ( left < pC->left )		left	= pC->left;
	if ( top < pC->top )		top		= pC->top;
	if ( right > pC->right )	right	= pC->right;
	if ( bottom > pC->bottom )	bottom	= pC->bottom;
}
#endif

#endif	// tVisObject_h
