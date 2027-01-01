#if !defined( tObject_007197c0_h )
#define tObject_007197c0_h

#include "Common/BaseTypes.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/Optex.h"
#include "Common/Thread/Thread.h"

// MATCH-ONLY: the unit whose destructor expands ~tOptex names another type of the same size here
// (unsorted/fn_00429a18_guard.h).
#ifndef OBJECT_007197C0_OPTEX
#define OBJECT_007197C0_OPTEX tOptex
#endif
// MATCH-ONLY: the same for the flag, whose destructor (0x005d8ee4) that unit expands too.
#ifndef OBJECT_007197C0_FLAG
#define OBJECT_007197C0_FLAG tInterlockedScalar<bool>
#endif

// Defined in unsorted/fn_0071C000.cpp.
template<> tInterlockedScalar<short>::~tInterlockedScalar();

// HYPOTHESIS: the 0x78-byte procedure entry allocated at 0x0071b1b2.
// Its constructor starts at 0x007197c0. The last argument is reference
// counted but the concrete type is not recovered.
namespace nSwitch { class tObject_007197c0
	{
	public:
		tObject_007197c0( int32u arg, int16 id, tConstSmartPtr<tRefCount> object );

		~tObject_007197c0();	// 0x007198a0
		// MATCH-ONLY: tImpl's destructor calls it by this name, before operator delete. An inline member
		// that forwards takes a share of VC6's inline budget there and changes 0x0071a5f0.
#define fn_007198a0 ~tObject_007197c0
		void fn_00719990();
		void fn_00719a70();
		int16 fn_0071a460();
		void fn_00719ad0( int32u arg, int16 id, tConstSmartPtr<tRefCount> object );
		void fn_00719f30();
		void fn_00719ca0();
		void fn_00719e00();
		void fn_0071a060( int16 param_1, int32 param_2 );
		bool fn_0071a1a0();
		int8u fn_0071a2f0();

		OBJECT_007197C0_OPTEX field_00;
		OBJECT_007197C0_FLAG field_14;
		tInterlockedScalar<short> field_34;
		tInterlockedScalar<short> field_54;
		// HYPOTHESIS: the pointer's type; the constructor sets it to zero and its unwind state
		// shows that it has a destructor.
		tConstSmartPtr<tRefCount> field_74;
	};

	typedef char tObject_007197c0_size_is_0x78[ sizeof( tObject_007197c0 ) == 0x78 ? 1 : -1 ];
}

#endif
