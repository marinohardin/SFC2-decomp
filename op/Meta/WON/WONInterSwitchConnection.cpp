// Meta/WON/WONInterSwitchConnection.cpp

#include "Common/Thread/Thread.h"

class tWONInterSwitchConnection
{
public:
	virtual bool fn_005d7ec8();
	// HYPOTHESIS: the vtable slots between these two are not declared yet.
	virtual bool fn_005d80ce();

protected:
	// HYPOTHESIS: only the flags' offsets and their tInterlockedType<bool> base are known
	// (tInterlockedScalar<bool> as in tThread); the members before them are not yet recovered.
	char						field_4[ 0x16c ];
	tInterlockedScalar< bool >	field_170;
	tInterlockedScalar< bool >	field_190;
};

// FUNCTION: STARFLEETOP 0x005d7ec8
bool tWONInterSwitchConnection::fn_005d7ec8()
{
	return field_190 ? true : false;
}

// FUNCTION: STARFLEETOP 0x005d80ce
bool tWONInterSwitchConnection::fn_005d80ce()
{
	return field_170 ? false : true;
}
