// Unit:      unsorted/fn_00727370.cpp
// Functions: 0x00727370 to 0x00727a70, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00727680_owner
{
public:
	int fn_00727680(int a1);
	int fn_00715500(int);
};

// FUNCTION: STARFLEETOP 0x00727680
int fn_00727680_owner::fn_00727680(int a1)
{
	return fn_00715500(a1);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00727690_objm30
{
public:
	int fn_00716ff0(int);
};

class fn_00727690_owner
{
public:
	int fn_00727690(int a1);

	char	pad00[0x30];
	fn_00727690_objm30 *	m_30;
};

// FUNCTION: STARFLEETOP 0x00727690
int fn_00727690_owner::fn_00727690(int a1)
{
	return m_30->fn_00716ff0(a1);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00727a30_owner
{
public:
	fn_00727a30_owner * fn_00727a30();
};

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

// HYPOTHESIS: the owner is unknown. The member at +0x30 is a smart pointer to an object whose
// tRefCount sits at +0xc; that the object is an nSwitch::tAddress is a guess from that offset.
class fn_00727a40_owner
{
public:
	tSmartPtr<nSwitch::tAddress> fn_00727a40();

	char	pad00[0x30];
	tSmartPtr<nSwitch::tAddress>	m_30;
};

// FUNCTION: STARFLEETOP 0x00727a40
tSmartPtr<nSwitch::tAddress> fn_00727a40_owner::fn_00727a40()
{
	return m_30;
}
