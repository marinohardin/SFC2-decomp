//	unsorted/tState_Namespace_ScrollText__tScrollText_SFC.h
//
//	tState_Namespace_ScrollText::tScrollText_SFC, the game's scrolling text. Its functions are in
//	unsorted/tState_Namespace_ScrollText__tScrollText_SFC.cpp, unsorted/fn_0050B000.cpp and
//	unsorted/fn_0050B659.cpp.
//
//	Name from the exe's RTTI (.?AVtScrollText_SFC@tState_Namespace_ScrollText@@, derived from
//	tScrollText_Base). Its vtable 0x007aae38 keeps the base's slots 2 to 5 and 12 and fills the
//	others; slots 1 (0x0050b3c8) and 9 (0x0050b659) are bodies the linker shares with
//	tState_Namespace_HUDText::tHUDText_SFC, which reads the same offsets. The constructor is
//	0x0050b399, the destructor 0x0050b420 (deleting 0x0050b404).

#if !defined( tState_Namespace_ScrollText__tScrollText_SFC_h )
#define tState_Namespace_ScrollText__tScrollText_SFC_h

#include "Common/BaseTypes.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/tBitmapFontEx.h"

namespace tState_Namespace_ScrollText { class tScrollText_SFC : public tScrollText_Base
	{
	public:
		// Clears +0x04 to +0x18, +0x20, +0x3c and +0x40 and sets +0x28 to 0.75.
		tScrollText_SFC();
		virtual ~tScrollText_SFC();

		virtual void	vfunction2();
		virtual void	vfunction7( const char* text, long param_2 );
		virtual void	vfunction8( const unsigned short* text, long param_2 );
		virtual void	vfunction9( tGLSurface* surface );
		virtual void	vfunction10( long param_1, long param_2, long param_3, long param_4 );
		virtual void	vfunction11( float param_1 );
		virtual void	vfunction12();

		// Slot 8 hands it the length, a copy of the string it allocated and its own second
		// argument, with this in ecx.
		// HYPOTHESIS: the types, and that it is a member of this class (the symbol table names
		// none).
		void	fn_0050b792( long length, unsigned short* text, long param_3 );

		// Loads the font into field_40 on first use; false when none can be had.
		// HYPOTHESIS: a member of this class and the return type (the symbol table names none).
		bool	fn_0050b48d();

		// Slot 8 hands it the surface, +0x0c, the line's top and the line, with this in ecx.
		// It returns the line's height, which slot 8 does not use.
		// HYPOTHESIS: a member of this class and the types (the symbol table names none).
		long	fn_0050b678( tGLSurface* surface, long x, long y, void* line );

		// HYPOTHESIS: the first line of a list; each line holds the next at +0x0, its height
		// at +0xc and times at +0x18 and +0x20 (slot 8).
		void*	field_04;
		long	field_08;
		// +0x0c to +0x18: the rectangle slot 9 stores (left, top, right, bottom in the order
		// slot 8 reads them).
		long	field_0c;
		long	field_10;
		long	field_14;
		long	field_18;
		long	field_1c;
		// HYPOTHESIS: the time the scrolling stopped (slot 8). A double: the constructor stores
		// it with fldz and fstp qword.
		double	field_20;
		// Slot 11 sets it from +0x2c; the constructor to 0.75.
		float	field_28;
		// Slot 10 stores its argument times 0.04.
		float	field_2c;
		// Slot 8 stores three values its argument returns.
		long	field_30;
		long	field_34;
		long	field_38;
		// The constructor clears it with a byte store.
		bool	field_3c;
		// The font the lines are drawn in. 0x0050b48d fills it from 0x005380e3 ("Arial8"), else
		// from 0x005380dd (which returns a tBitmapFontEx*) and takes a reference through its
		// slot 9 (+0x24); slot 8 reads the line spacing through its slot 4 (+0x10).
		// The destructor (0x0050b420) gives the reference up through slot 10 (+0x28) when it is
		// set.
		tBitmapFontEx*	field_40;

		// 0x0050b4d9 unlinks the first line (+0x04, and +0x08 when it was the last) and frees
		// it and the text it holds at +0x08. Slot 1 (0x0050b3c8) calls it until the list is
		// empty, slot 8 once. The linker shares it with tState_Namespace_HUDText::tHUDText_SFC,
		// which declares it (unsorted/tHUDText_SFC.h).
	};
}

// HYPOTHESIS: 0x48 bytes; the class recovery estimated 0x44, but the double at +0x20 aligns the
// class to 8. The constructor's last store is +0x40.
typedef char tState_Namespace_ScrollText_tScrollText_SFC_size_is_0x48[ sizeof( tState_Namespace_ScrollText::tScrollText_SFC ) == 0x48 ? 1 : -1 ];

#endif
