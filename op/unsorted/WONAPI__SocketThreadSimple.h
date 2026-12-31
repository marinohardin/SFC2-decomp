//	WONAPI__SocketThreadSimple.h: the library's socket thread without events.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__SocketThreadSimple_h
#define WONAPI__SocketThreadSimple_h 1

#include <set>
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/WONAPI__SocketThreadEx.h"

class fn_006d1500_operation;	// in unsorted/fn_006D1000.cpp

// Name from the exe's RTTI; 0x006f23c0 stores its vftable. HYPOTHESIS: the member: a set of 4-byte
// elements, by the name the symbol table has for its _Buynode.
namespace WONAPI { class SocketThreadSimple : public WONAPI::SocketThread
	{
	public:
		SocketThreadSimple() {}
		virtual ~SocketThreadSimple();	// 0x006d1540

		std::set< tSmartPtr<tLanguageTag> > field_30;

		// HYPOTHESIS: slots of the vftable; the parameters' class.
		void fn_006d17d0( fn_006d1500_operation* op );
		void fn_006d1890( fn_006d1500_operation* op );
		void fn_006d19a0( unsigned long milliseconds );
		void fn_006d1ab0();
	};
}

#endif	// WONAPI__SocketThreadSimple_h
