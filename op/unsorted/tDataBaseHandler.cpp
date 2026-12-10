// Original file unknown. The class is known from RTTI.

#include "Common/Thread/Optex.h"

// MATCH-ONLY: the original expands the scoped lock inline.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: only the layout fn_00574f77 needs: the vtable's slots and the optex at +0xb8.
class tDataBaseHandler
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();

	bool fn_00574f77();

protected:
	char	m004[0xb4];
	tOptex	m0b8;
};

// FUNCTION: STARFLEETOP 0x00574f77
bool tDataBaseHandler::fn_00574f77()
{
	tOptex::tGuard guard( &m0b8 );
	vfunction13();
	return false;
}
