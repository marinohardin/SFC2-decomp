//	fn_005e92ef_erase.h: the one-element erase of the map panel's vector.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005e92ef_erase_h
#define fn_005e92ef_erase_h 1

#include <vector>
#include "unsorted/fn_005e4942_owner.h"
#include "unsorted/fn_005ea9ce_pred.h"

// HYPOTHESIS: 0x005e0d50 is the element's destructor.
class fn_005e0d50_owner
{
public:
	void fn_005e0d50();
};

// The library's vector::erase( iterator ) for the 100-byte element of the map panel.
// MATCH-ONLY: written as a specialization; it is emitted by unsorted/fn_005E9000.cpp.
// FUNCTION: STARFLEETOP 0x005e92ef
template<> inline
std::vector< fn_005ea9ce_elem >::iterator std::vector< fn_005ea9ce_elem >::erase( iterator _P )
{
	fn_005ea9ce_elem *last = _Last;
	fn_005ea9ce_elem *dest = _P;
	for ( fn_005ea9ce_elem *src = _P + 1; src != last; ++dest, ++src )
		((fn_005e4942_owner*)dest)->fn_005e4942( (const fn_005e4942_owner*)src );
	fn_005ea9ce_elem *e = _Last;
	for ( fn_005ea9ce_elem *p = e - 1; p != e; ++p )
		((fn_005e0d50_owner*)p)->fn_005e0d50();
	--_Last;
	return _P;
}

#endif // fn_005e92ef_erase_h
