//	WONAPI__SocketThreadSimple.h: the library's socket thread without events.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__SocketThreadSimple_h
#define WONAPI__SocketThreadSimple_h 1

#include <set>
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/WONAPI__SocketThreadEx.h"

// Name from the exe's RTTI; 0x006f23c0 stores its vftable. HYPOTHESIS: the member: a set of 4-byte
// elements, by the name the symbol table has for its _Buynode.
namespace WONAPI { class SocketThreadSimple : public WONAPI::SocketThread
	{
	public:
		SocketThreadSimple() {}
		virtual ~SocketThreadSimple();	// 0x006d1540

		std::set< tSmartPtr<tLanguageTag> > field_30;

		void fn_006d1ab0();
	};
}

#endif	// WONAPI__SocketThreadSimple_h
