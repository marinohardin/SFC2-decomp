// Meta/WON/WONInterSwitchConnection.cpp

#include "Common/Thread/Thread.h"

class tWONInterSwitchConnection
{
public:
	virtual bool fn_005d7ec8();

protected:
	// HYPOTHESIS: only the flag's offset and its tInterlockedType<bool> base are known (a
	// tInterlockedScalar<bool> as in tThread); the members before it are not yet recovered.
	char						field_4[ 0x18c ];
	tInterlockedScalar< bool >	field_190;
};

// FUNCTION: STARFLEETOP 0x005d7ec8
bool tWONInterSwitchConnection::fn_005d7ec8()
{
	return field_190 ? true : false;
}
