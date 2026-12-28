//	tSupplyDockItem.h: tSupplyDockItem, the base of the four item panels of the supply dock
//	(shuttles, missiles, fighters, misc), and the 0x64-byte member it holds at +0x10.
// Evidence:  RTTI and vtable 0x0079fc7c (fourteen slots; the first thirteen are declared); the layout from the constructor's
//            stores (0x0048612c); the classes were declared in Source/states/SupplyDockItem.cpp
//            (original file unknown)

#ifndef tSupplyDockItem_h
#define tSupplyDockItem_h 1

#include <string>
#include "unsorted/fn_004d2636_object.h"

class tValueBase;
class fn_004d288f_object;
class fn_004457b7_object;

// HYPOTHESIS: the 0x64-byte member at +0x10 (+0x08 in tSupplyDockShipInfo), a view of the object
// 0x004d2636 destroys: the owners' destructors call that destructor on it directly.
class tObject_0045e574
{
public:
	tObject_0045e574() {}
	void fn_004d269b( long arg1, void *a, bool b );
	void fn_004d2797( long arg1, void *a, long arg3 );
	void fn_004d26fb( tValueBase *value, void *a );
	void fn_004d27fa( void *a );
	fn_004d288f_object *fn_004d288f( const void *key );
	fn_004d2636_object m00;
};
typedef char tObject_0045e574_size_is_0x64[ sizeof( tObject_0045e574 ) == 0x64 ? 1 : -1 ];

// HYPOTHESIS: layout from the constructor's stores, 0x7c bytes; "mask" is from the validate text.
class tSupplyDockItem
{
public:
	tSupplyDockItem( long arg1, long arg2, long arg3, long mask, long arg5 );

	virtual long vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5( fn_004457b7_object *target );
	virtual long vfunction6();
	virtual void vfunction7( long *msg );
	virtual void vfunction8( void *a, bool b );
	virtual long vfunction9() { return 0; }
	virtual long vfunction10() { return 0; }
	virtual double vfunction11();
	virtual long vfunction12() { return 0; }
	virtual bool vfunction13( long delta );
	long fn_0060cdb8( long arg );

	long m04;
	long m08;
	long m0c;
	tObject_0045e574 m10;
	long m74;
	long m78;
};
typedef char tSupplyDockItem_size_is_0x7c[ sizeof( tSupplyDockItem ) == 0x7c ? 1 : -1 ];

#endif // tSupplyDockItem_h
