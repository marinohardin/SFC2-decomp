// Unit:      unsorted/fn_004CA5FB.cpp

#include "unsorted/tValueBtn.h"
#include "unsorted/fn_005298A6.h"

// HYPOTHESIS: the second base, at +0x180, with its own vftable (0x007a351c); its name, virtuals
// and member types are read from the constructor alone.
class fn_004ca630_base
{
public:
	fn_004ca630_base() { m_10 = 0.0; m_09 = 1; m_08 = 0; m_0a = 0; }
	virtual ~fn_004ca630_base();

	char m_08;
	char m_09;
	char m_0a;
	double m_10;
};

// HYPOTHESIS: the class is unknown: a value button with two more bases. The last, 8 bytes at
// +0x198, is built before the vftables are stored, so it is a base and not a member.
class fn_004ca630_class : public tValueBtn, public fn_004ca630_base, public fn_005298a6_Object
{
public:
	fn_004ca630_class();
};
typedef char fn_004ca630_class_size_is_0x1a0[ sizeof( fn_004ca630_class ) == 0x1a0 ? 1 : -1 ];

// FUNCTION: STARFLEETOP 0x004ca5fb
fn_004ca630_class* fn_004ca5fb()
{
	return new fn_004ca630_class;
}

// FUNCTION: STARFLEETOP 0x004ca630
fn_004ca630_class::fn_004ca630_class()
{
	field_40 |= 8;
}
