// Functions: 0x0043d9c7 to 0x0043da0f, original file unknown.

// HYPOTHESIS: the owning class is not identified. It writes a 32-bit member at +0x80, where a
// class derived from tRepairableShipSystem would start its own members; 0x0043da0f names a
// system "Sensors". Only the offset is recovered, so the class stands in here.
class fn_0043d9c7_Object
{
public:
    void fn_0043d9c7(int param_1);

    char pad0[0x80];
    int field_80;
};

// FUNCTION: STARFLEETOP 0x0043d9c7
void fn_0043d9c7_Object::fn_0043d9c7(int param_1)
{
    if (param_1 < 4)
        field_80 = 3;
    else if (param_1 <= 6)
        field_80 = 2;
    else if (param_1 <= 10)
        field_80 = 1;
    else
        field_80 = 0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0043da08_owner
{
public:
	int body_0043da08();

	char	pad00[0x80];
	int	m_80;
};

inline int fn_0043da08_owner::body_0043da08()
{
	return m_80;
}

#include "unsorted/fn_0043e366_part.h"

// FUNCTION: STARFLEETOP 0x0043da08
int fn_0043e366_part::fn_0043da08()
{
	return ((fn_0043da08_owner *)this)->body_0043da08();
}
