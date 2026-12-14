//	tArea6Panel.h: tArea6Panel, the base of the weapon and system panels of area 6.
// Evidence:  RTTI; vtable 0x007a0264 (seven slots); the constructor 0x0048f07d calls no base
//            constructor and the destructor 0x0048f0b0 no base destructor, so the class has
//            no base; the panels' constructors (0x0048fb97, 0x0048fecc) store the weapon at +4
//            and the panel's name ("A6_DISRUPTOR", "A6_EMPTY") at +8 (original file unknown)

#ifndef tArea6Panel_h
#define tArea6Panel_h 1

class tBaseWeapon;

class tArea6Panel
{
public:
	tArea6Panel();										// 0x0048f07d
	virtual ~tArea6Panel();								// slot 0, 0x0048f0b0
	// 0x0048ef5e: true when 0x004d338b( 0x1009b ) is at least the argument.
	virtual bool vfunction2( int n );					// slot 1
	// 0x0048f0bb: hands the name to 0x004d3340 and clears both fields.
	virtual void vfunction3();							// slot 2
	// 0x0048fb73: hands the name to 0x004d3331, then calls slot 6.
	virtual void vfunction4();							// slot 3
	// 0x00401038 (folded): an empty body that pops one argument; tMultiplePanel's override
	// takes a pointer.
	virtual void vfunction5( int *p );					// slot 4, HYPOTHESIS: the type
	virtual void vfunction6();							// slot 5, 0x004bd431 (folded, empty)
	virtual void vfunction7();							// slot 6, 0x004bd431 (folded, empty)

	tBaseWeapon *field_04;		// the weapon the panel shows; 0 for an empty panel
	const char *field_08;		// the panel's name
};
// HYPOTHESIS: 0xc, from the fields the constructor and destructor touch; the multiple panels
// that derive from it are 0x14 (0x0048f0e0).
typedef char tArea6Panel_size_is_0xc[ sizeof( tArea6Panel ) == 0xc ? 1 : -1 ];

#endif // tArea6Panel_h
