// Unit:      unsorted/fn_00727370.cpp
// Functions: 0x00727370 to 0x00727a70, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
#include "unsorted/fn_00727680_owner.h"






// FUNCTION: STARFLEETOP 0x00727680
int fn_00727680_owner::fn_00727680(int a1)
{
	return fn_00715500(a1);
}

#include "unsorted/fn_00727690_objm30.h"






#include "unsorted/fn_00727690_owner.h"








// FUNCTION: STARFLEETOP 0x00727690
int fn_00727690_owner::fn_00727690(int a1)
{
	return m_30->fn_00716ff0(a1);
}

#include "unsorted/fn_00727a30_owner.h"






// FUNCTION: STARFLEETOP 0x00727a30
fn_00727a30_owner * fn_00727a30_owner::fn_00727a30()
{
	return this;
}

#include "unsorted/nSwitch__tAddress.h"

// MATCH-ONLY: the SDK's smart pointer copy constructor, defined here because SmartPtr.h only
// declares it; the original inlines it.
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

#include "unsorted/fn_00727a40_owner.h"










// FUNCTION: STARFLEETOP 0x00727a40
tSmartPtr<nSwitch::tAddress> fn_00727a40_owner::fn_00727a40()
{
	return m_30;
}

// HYPOTHESIS: every byte agrees; the difference is the name of Lock at 0x0071bcf0, which the
// original shares, folded, between wrappers, and the evidence has no name for this map's.
// FUNCTION: STARFLEETOP 0x00727a70
tSingleAccessWrapper< fn_00727a40_owner::iAddresses >::iPtr fn_00727a40_owner::fn_00727a70()
{
	return ( (tSingleAccessWrapper<iAddresses>*)pad34 )->Lock();
}
