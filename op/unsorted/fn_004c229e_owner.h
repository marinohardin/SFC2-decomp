//	fn_004c229e_owner.h: the object of 0x1c bytes a drop-down list measures its entries with.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004c229e_owner_h
#define fn_004c229e_owner_h 1

#include "unsorted/t_004ce434.h"
#include "unsorted/t_004ce41b.h"

class tString;
class tBitmapFontEx;

void fn_005d80e0( void * );

// MATCH-ONLY: makes the member's cleanup, 0x004ce434, run as a member destructor.
class fn_004c2095_member : public t_004ce434
{
public:
	// MATCH-ONLY: the constructor 0x004ce41b is run here, so that no unwind state of this
	// member stands around the call.
	fn_004c2095_member() { ((t_004ce41b *)this)->t_004ce41b::t_004ce41b(); }
	// Runs the owner's out-of-line constructor (0x004c2292); unsorted/fn_004C1565.cpp defines it.
	fn_004c2095_member( void *owner );
	~fn_004c2095_member() { ((t_004ce41b *)this)->t_004ce41b::~t_004ce41b(); }
};

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
// HYPOTHESIS: the member at tDropList +0x1cc is one: its constructor 0x004c2292, 0x004c22b0 and
// 0x004c22e8 stand next to 0x004c229e, and 0x004ce434, which ends it, next to 0x004ce4ea.
class fn_004c229e_owner
{
public:
	// 0x004c2292, out of line. unsorted/tDropItem.h declares the same body as fn_004c2095_twin's
	// constructor; the unit that builds one here (unsorted/fn_004C1565.cpp) defines this inline.
	fn_004c229e_owner();
	// Expanded in tDropList's destructor (0x004c19c7).
	~fn_004c229e_owner();

	fn_004c229e_owner * fn_004c229e(int a1);
	int fn_004ce4ea(int);
	// 0x004c22e8: HYPOTHESIS: the width of a text.
	int fn_004c22e8( const tString &text );
	// 0x004c22b0 (ret 0x10): HYPOTHESIS: sets the object up with the font named by a string of
	// the string table; the last argument is not used.
	void fn_004c22b0( int a1, int a2, const char *name, int a4 );
	void fn_004ce447( const tString &font, int a1, int a2 );

	// HYPOTHESIS: a font (tBitmapFontEx) and six values; 0x004ce4ea copies them, taking its own font
	// by name.
	fn_004c2095_member m_00;
	int		m_04;
	int		m_08;
	int		m_0c;
	int		m_10;
	int		m_14;
	int		m_18;
};

// MATCH-ONLY: the empty body at 0x005d80e0, called with the object in ecx and nothing pushed.
inline fn_004c229e_owner::~fn_004c229e_owner()
{
	typedef void (__fastcall *fn_005d80e0_Call)( void * );
	((fn_005d80e0_Call)fn_005d80e0)( this );
}

#endif	// fn_004c229e_owner_h
