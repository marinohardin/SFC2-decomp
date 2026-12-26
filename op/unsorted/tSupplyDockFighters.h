//	tSupplyDockFighters.h: tSupplyDockFighters, the fighter panel of the supply dock. Its functions are
//	in Source/states/SupplyDockItem.cpp.
// Evidence:  class (RTTI; original file unknown)

#ifndef tSupplyDockFighters_h
#define tSupplyDockFighters_h 1

#include <string>
#include "unsorted/tSupplyDockItem.h"

// HYPOTHESIS: vtable 0x0079fd30; four slots of two longs each from the constructor's loop.
// vfunction17 is called directly from the constructor, so its slot is not confirmed; it takes
// the string 0x00447822 returns and its result is multiplied on the FPU stack.
class tSupplyDockFighters : public tSupplyDockItem
{
public:
	tSupplyDockFighters( long arg1, long arg2, long arg3, long mask, long arg5 );

	virtual long vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual long vfunction6();
	virtual void vfunction7( long *msg );
	virtual long vfunction9();
	virtual long vfunction10();
	virtual long vfunction12();
	// HYPOTHESIS: slots 13 and 14 typed as in tSupplyDockShuttles; 15, 16 and 18 take the
	// slot index (vfunction3 calls them at vtable +0x38, +0x3c and +0x44).
	virtual bool vfunction13( long delta );
	virtual void vfunction14( long value );
	virtual long vfunction15( long i );
	virtual long vfunction16( long i );
	virtual double vfunction17( const std::string &name );
	virtual long vfunction18( long i );
	// HYPOTHESIS: virtual in the exe (slot 20); declared plain until slots 13-19 are known.
	void vfunction20( long arg1, long arg2 );
	// HYPOTHESIS: called directly with the slot index; its body is not written yet.
	void fn_00486fac( long i );
	// HYPOTHESIS: each maps a bay's craft name to another name; their bodies are not written yet.
	std::string fn_0048719b( std::string name );
	std::string fn_00487236( std::string name );

	virtual bool fn_004c788a( long arg1, long arg2 );	// 0x004c788a, slot 19

	long m7c[4];
	long m8c[4];
};

#endif	// tSupplyDockFighters_h
