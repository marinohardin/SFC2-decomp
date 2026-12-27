//	tNebula_Global.h: tNebula_Global, the abstract nebula backdrop.
// Evidence:  class (RTTI; original file unknown)

#ifndef tNebula_Global_h
#define tNebula_Global_h 1

class tView3D;

// The vtable (0x007aad54) holds the deleting destructor (0x005088f7, which inlines the
// destructor's vtable store) and seven _purecall slots (0x00737f86), so every method after the
// destructor is pure. Their names are not known; each takes the name of tNebula_GlobalExt's
// override in the same slot (vtable 0x007aad80). Size 4 (RTTI class recovery; the vtable
// pointer only).
class tNebula_Global
{
public:
	virtual ~tNebula_Global();
	virtual void fn_00508b54( tView3D *view ) = 0;			// slot 1
	virtual void fn_00508f5a( unsigned char ) = 0;			// slot 2
	virtual unsigned char fn_00508f68( void ) = 0;			// slot 3
	virtual void fn_00508f6c( int ) = 0;					// slot 4
	virtual void fn_00509057( const float * ) = 0;			// slot 5
	virtual void fn_00508fa7( float, float, float ) = 0;	// slot 6
	virtual void fn_00509077( float * ) = 0;				// slot 7
};

typedef char tNebula_Global_size_is_0x4[sizeof(tNebula_Global) == 0x4 ? 1 : -1];

#endif	// tNebula_Global_h
