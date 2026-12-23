#include "Tiger/tgfsys.h"
#include "Tiger/tstring.h"

// HYPOTHESIS: the platform-independent directory the exe's symbols name; twDir's members at +0x04,
// +0x14 and +0x24 sit where these accessors read, so they are taken to be tgDir's. Only the two
// virtuals defined here are declared, so their slots are not those of the original.
class tgDir
{
public:
	virtual tString	&mGetName( void );
	virtual tDir	mGetParentDir( void );

	tVolume	f_04;
	tDir	f_14;
	tString	f_24;
};

// FUNCTION: STARFLEETOP 0x006211c0
tString &tgDir::mGetName( void )
{
	return f_24;
}

// The original stores tCookie's vtable where this build stores fn_SessionCookie's, as in
// tVolIterator::mFirst (Tiger/tgfsys.cpp). The instructions otherwise agree.
// FUNCTION: STARFLEETOP 0x00621210
tDir tgDir::mGetParentDir( void )
{
	return f_14;
}
