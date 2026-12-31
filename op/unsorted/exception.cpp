// Unit:      unsorted/exception.cpp
// Functions: 0x007373a2 to 0x0073746c, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>

#include "exception.h"

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );

// FUNCTION: STARFLEETOP 0x007373a2
exception::exception()
{
	_m_what = 0;
	_m_doFree = 0;
}

// FUNCTION: STARFLEETOP 0x007373cf
exception::exception(const char* const& what)
{
	_m_what = (char*)operator new(strlen(what) + 1);
	if (_m_what)
		strcpy((char*)_m_what, what);
	_m_doFree = 1;
}

// FUNCTION: STARFLEETOP 0x0073740c
exception::exception(const exception& that)
{
	_m_doFree = that._m_doFree;
	if (_m_doFree)
	{
		_m_what = (char*)operator new(strlen(that._m_what) + 1);
		if (_m_what)
			strcpy((char*)_m_what, that._m_what);
	}
	else
		_m_what = that._m_what;
}

// FUNCTION: STARFLEETOP 0x007373b3
// FUNCTION: STARFLEETOP 0x00737456
exception::~exception()
{
	if (_m_doFree)
		operator delete((void*)_m_what);
}

// FUNCTION: STARFLEETOP 0x0073746c
const char* exception::what() const
{
	return _m_what ? _m_what : "Unknown exception";
}
