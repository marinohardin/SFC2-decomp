//	tNebula_GlobalExt.h: tNebula_GlobalExt, the nebula backdrop drawn behind a tactical scene.
// Evidence:  class (RTTI; original file unknown)

#ifndef tNebula_GlobalExt_h
#define tNebula_GlobalExt_h 1

#include "Tiger/tvectormath.h"
#include "unsorted/tNebula_Global.h"

class tView3D;

// Derives from tNebula_Global (RTTI; the deleting destructor 0x00508a36 calls ~tNebula_Global
// 0x00508a2f). Vtable 0x007aad80, slots in declaration order; method names are not known.
// Size 0x28 (RTTI class recovery estimate); layout from the vtable's functions.
class tNebula_GlobalExt : public tNebula_Global
{
public:
	tNebula_GlobalExt();
	// No destructor of its own: the deleting destructor calls ~tNebula_Global directly.
	// HYPOTHESIS: draws the backdrop; the argument is a renderer object whose class is not
	// known (it is called through its vtable at +0x24 to +0x134).
	virtual void fn_00508b54( int * );					// slot 1
	virtual void fn_00508f5a( unsigned char );			// slot 2: field_04 = argument != 0
	virtual unsigned char fn_00508f68( void );			// slot 3: returns field_04
	virtual void fn_00508f6c( int );					// slot 4: a preset colour 0..5, else 0
	virtual void fn_00509057( const float * );			// slot 5: slot 6 with three floats
	virtual void fn_00508fa7( float, float, float );	// slot 6: sets the colour, clamped to 0..1
	virtual void fn_00509077( float * );				// slot 7: copies the colour out
	// HYPOTHESIS: a member: it reads the switch and the texture handle through ecx. It sets the
	// view's state and puts it back with nothing drawn between; no caller is known.
	void fn_00508a52( tView3D *view );

	unsigned char	field_04;		// +0x04 the on switch (slots 1 to 3)
	int				field_08;		// +0x08 a texture handle, loaded by slot 1 while negative
	float			field_0c;		// +0x0c the factor that derives field_1c from field_10
	tPoint3			field_10;		// +0x10 the colour (slots 6 and 7)
	tPoint3			field_1c;		// +0x1c the derived colour slot 1 draws with
};

typedef char tNebula_GlobalExt_size_is_0x28[sizeof(tNebula_GlobalExt) == 0x28 ? 1 : -1];

#endif	// tNebula_GlobalExt_h
