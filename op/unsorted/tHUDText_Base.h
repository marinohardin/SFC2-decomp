//	tHUDText_Base.h: tHUDText_Base, the abstract base of the HUD text classes.
// Evidence:  RTTI; vtable 0x007aae10 (six slots: the destructor, then five slots that all hold
//            0x00737f86, which calls _amsg_exit( 0x19 ), the pure virtual call handler); the
//            destructor 0x0050a3a9 only stores the vtable; tHUDText_SFC's destructor (0x0050a360,
//            its body at 0x0050a36a) ends by storing this vtable, the inlined base destructor
//            (original file unknown)

#ifndef tHUDText_Base_h
#define tHUDText_Base_h 1

class tGLSurface;

class tHUDText_Base
{
public:
	virtual ~tHUDText_Base();							// slot 0, 0x0050a3a9
	// The names and signatures are tHUDText_SFC's overrides (vtable 0x007aadf4).
	virtual void vfunction2() = 0;						// slot 1
	virtual void vfunction3( char *param_1, long param_2 ) = 0;						// slot 2
	virtual void vfunction4( short *param_1, long param_2 ) = 0;						// slot 3
	virtual void vfunction5( tGLSurface *surface ) = 0;	// slot 4
	virtual void vfunction6( long param_1, long param_2, long param_3, long param_4 ) = 0;	// slot 5
};
// The destructor touches the vtable pointer only.
typedef char tHUDText_Base_size_is_0x4[ sizeof( tHUDText_Base ) == 0x4 ? 1 : -1 ];

// MATCH-ONLY: inline, so tHUDText_SFC's destructor expands it (0x0050a399) and the deleting
// destructor stores the vftable itself; unsorted/tHUDText_Base.cpp emits the copies.
// FUNCTION: STARFLEETOP 0x0050a3b0
// FUNCTION: STARFLEETOP 0x0050a3a9
inline tHUDText_Base::~tHUDText_Base()
{
}

#endif // tHUDText_Base_h
