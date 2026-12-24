#include <string>
#include "Common/Thread/Optex.h"
#include "unsorted/fn_005d6a72_list.h"
#include "unsorted/c_auto_ptr.h"

// HYPOTHESIS: a class derived from that list that owns a lock at +0xc.
class fn_004bd1ee_object : public fn_005d6a72_list
{
public:
	tOptex m0c;
};

// FUNCTION: STARFLEETOP 0x004bd187
template<>
c_auto_ptr<fn_004bd1ee_object> &c_auto_ptr<fn_004bd1ee_object>::operator=( const c_auto_ptr<fn_004bd1ee_object> &_Y ) throw()
{
	if ( _Ptr != _Y.get() )
	{
		if ( _Owns )
			delete _Ptr;
		_Owns = _Y._Owns;
		_Ptr = _Y.release();
	}
	else if ( _Y._Owns )
		_Owns = true, _Y.release();
	return *this;
}

// FUNCTION: STARFLEETOP 0x004bd1d1
template<>
c_auto_ptr<fn_004bd1ee_object>::~c_auto_ptr()
{
	if ( _Owns )
		delete _Ptr;
}

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x004bd1ee ??1fn_004bd1ee_object@@QAE@XZ

// MATCH-ONLY: exists only to make this unit emit the destructor above; not a function of the
// original.
void fn_emit_004bd1ee(fn_004bd1ee_object* p)
{
	p->fn_004bd1ee_object::~fn_004bd1ee_object();
}

// MATCH-ONLY: exists only to make this unit emit the assignment above; not a function of the
// original.
void fn_emit_004bd187(c_auto_ptr<fn_004bd1ee_object>* p, const c_auto_ptr<fn_004bd1ee_object>* q)
{
	*p = *q;
}

// FUNCTION: STARFLEETOP 0x004bd281
// FUNCTION: STARFLEETOP 0x004bd24e
std::string g_0091f8d0 = "MetaNewsText";
// FUNCTION: STARFLEETOP 0x004bd2d7
// FUNCTION: STARFLEETOP 0x004bd2a4
std::string g_0091f8c0 = "MetaNewsTextSlider";
