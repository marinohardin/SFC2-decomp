//	tActionBase.h: tActionBase, the base of the actions a control runs, and tEventAction.
// Evidence:  class (RTTI: tActionBase is a tNotifier, vftable 0x007a2288; constructor 0x004bf5ef,
// destructor 0x004bf654; tEventAction's constructor 0x004bf5c8 stores its vftable 0x007a227c;
// original file unknown)

#ifndef tActionBase_h
#define tActionBase_h 1

#include <functional>

#include "Tiger/tstring.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: the original inlined the comparison of two names into the tree insert of the map of
// names to event actions (0x00483463); std::less compares them with mStrCmp here for that.
namespace std
{
	template<> struct less<tString> : public binary_function<tString, tString, bool>
	{
		bool operator()( const tString& _X, const tString& _Y ) const
			{ return _X.mStrCmp( _Y ) < 0; }
	};
}

// The destructor (0x004bf654) stores the vftable and runs tNotifier's; the constructor
// (0x004bf5ef) expands tNotifier's inline (the set's _Init, 0x00436a66), clears +0x18 and stores
// the vftable. Object size 0x1c (the member at +0x18 is the base's: its constructor clears it).
class tActionBase : public tNotifier
{
public:
	tActionBase();
	virtual ~tActionBase();
	// Slot 1. The base's (0x00611980) only returns 0; tEventAction's (0x004bf639) hands the
	// first argument to the callback at +0x1c with +0x20 when the second is below 2, else +0x24.
	// The controls call it on the notifier they follow (tNotifiee +0x4) with themselves and a
	// code: tDisableToggle::vfunction43 (0x004c963b) passes (this, 1).
	// HYPOTHESIS: the argument and return types.
	virtual int vfunction2( void *sender, long code );

	// HYPOTHESIS: a short; tEventAction's constructor (0x004bf5c8) stores a word there.
	short m18;
};

typedef char tActionBase_size_is_0x1c[ sizeof( tActionBase ) == 0x1c ? 1 : -1 ];

// HYPOTHESIS: member types and names; the class name is the RTTI name of the vtable stored.
class tEventAction : public tActionBase
{
public:
	tEventAction(long param_1);
	virtual int vfunction2( void *sender, long code );	// 0x004bf639

	long m1c;
	long m20;
	long m24;
};

typedef char tEventAction_size_is_0x28[ sizeof( tEventAction ) == 0x28 ? 1 : -1 ];

#endif	// tActionBase_h
