//	unsorted/tScrollText_Base.h
//
//	tScrollText_Base, the base of the scrolling text (tState_Namespace_ScrollText::
//	tScrollText_SFC). Its functions are in unsorted/tScrollText_Base.cpp.
//
//	Name from the exe's RTTI (.?AVtScrollText_Base@@, no base). Its destructor (0x0050b469) only
//	sets the vtable, so the class has no member: 4 bytes, as the class recovery says. The slots are
//	its vtable at 0x007aae7c, named as the class recovery counts them (from 1): slot 0 the
//	destructor (deleting 0x0050b470), slots 1 and 6 to 11 the exe's pure-virtual stub, slots 2 to 5
//	(0x0050b07d, 0x0050afe1, 0x0050b1a0, 0x0050b11d) and 12 (0x0050b227) its own.

#if !defined( tScrollText_Base_h )
#define tScrollText_Base_h

#include "Common/BaseTypes.h"

class tFormatStr;
class tGLSurface;

class tScrollText_Base
{
public:
	virtual ~tScrollText_Base();

	// The pure slots take the signatures of tScrollText_SFC's overrides.
	// Slot 1 (0x0050b3c8 in the derived class): empties the list of lines.
	virtual void	vfunction2() = 0;
	// Slot 2 (0x0050b07d): formats element 'index' of a string group and adds it, after slot
	// 12's repeat check when the delay is positive.
	// HYPOTHESIS: the argument types and order, from the callees.
	virtual void	vfunction3( tFormatStr* format, char* group, long index, long param_4, float delay );
	// Slot 3 (0x0050afe1): formats the text a string tag names and adds it, after slot 12's
	// repeat check when the delay is positive.
	// HYPOTHESIS: the argument types and order, from the callees.
	virtual void	vfunction4( tFormatStr* format, char* tag, long param_3, float delay );
	// Slot 4 (0x0050b1a0): adds element 'index' of a string group, after slot 12's repeat check
	// when the delay is positive.
	// HYPOTHESIS: the argument types, from the callees.
	virtual void	vfunction5( char* group, long index, long param_3, float delay );
	// Slot 5 (0x0050b11d): adds the text a string tag names, after slot 12's repeat check when
	// the delay is positive.
	// HYPOTHESIS: the argument types, from the callees.
	virtual void	vfunction6( char* tag, long param_2, float delay );
	// Slots 6 and 7 (0x0050b8c9, 0x0050b866): add a narrow or a wide string; both copy it into
	// a new wide string and pass it on with the second argument.
	// HYPOTHESIS: the second argument's type.
	virtual void	vfunction7( const char* text, long param_2 ) = 0;
	virtual void	vfunction8( const unsigned short* text, long param_2 ) = 0;
	// Slot 8 (0x0050b505): draws the lines on the surface.
	// HYPOTHESIS: the argument's class, from the slots the override calls (3, 7, 8, 10 and 11).
	virtual void	vfunction9( tGLSurface* surface ) = 0;
	// Slot 9 (0x0050b659): stores the four arguments at +0x0c to +0x18.
	virtual void	vfunction10( long param_1, long param_2, long param_3, long param_4 ) = 0;
	// Slots 10 and 11 (0x0050b3dc, 0x0050b3f1): set the scroll speed and the delay derived from it.
	virtual void	vfunction11( float param_1 ) = 0;
	virtual void	vfunction12() = 0;
	// Slot 12 (0x0050b227): formats the text ("%s-%d" when the count is not negative) and
	// returns false when it repeats the last text within the delay, else records it.
	// HYPOTHESIS: the argument types, from the format and the comparison.
	virtual bool	vfunction13( float delay, const char* text, int count );
};

typedef char tScrollText_Base_size_is_0x4[sizeof(tScrollText_Base) == 0x4 ? 1 : -1];

// MATCH-ONLY: inline, so tScrollText_SFC's destructor expands it (0x0050b459) and the deleting
// destructor stores the vftable itself; unsorted/tScrollText_Base.cpp emits the copies. Only those
// two units define the macro: an inline body in every includer changes other units' code.
#ifdef tScrollText_Base_INLINE_DTOR
// FUNCTION: STARFLEETOP 0x0050b470
// FUNCTION: STARFLEETOP 0x0050b469
inline tScrollText_Base::~tScrollText_Base()
{
}
#endif

#endif
