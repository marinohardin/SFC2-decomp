#include <stdlib.h>
#include <string>
#include "Common/Thread/Optex.h"
#include "unsorted/fn_005d6a72_list.h"
#include "unsorted/c_auto_ptr.h"
#include "unsorted/fn_004bcfd3_class.h"
#include "unsorted/tMessageDialog.h"
#include "unsorted/tUnnamed_004bcfd3.h"

// Defined in unsorted/fn_00520000.cpp and unsorted/fn_0046A000.cpp; declared here so that they stay
// calls.
template<> std::list<int>::_Nodeptr std::list<int>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );
template<> std::list<int>::iterator std::list<int>::insert( iterator _P, const int& _X );

// HYPOTHESIS: the SDK's scoped lock, expanded inline in this unit.
inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// HYPOTHESIS: a class derived from that list that owns a lock at +0xc.
class fn_004bd1ee_object : public fn_005d6a72_list
{
public:
	tOptex m0c;
};

// MATCH-ONLY: empty body; the bytes are only the implicit member construction.
// FUNCTION: STARFLEETOP 0x004bd03d
fn_004bcfd3_class::fn_004bcfd3_class()
{
}

// FUNCTION: STARFLEETOP 0x004bd088
void tUnnamed_004bcfd3::fn_004bd088()
{
	// The class of 0x004bcfd3's object under the name 0x0046a46a calls it by.
	fn_004bcfd3_class* self = (fn_004bcfd3_class*)this;
	tOptex::tGuard guard( &self->m0c );
	if( !self->m00.empty() )
	{
		for( std::list<int>::iterator it = self->m00.begin(); it != self->m00.end(); ++it )
		{
			((tMessageDialog*)*it)->vfunction1();
		}
	}
}

// FUNCTION: STARFLEETOP 0x004bd0e5
void fn_004bcfd3_class::fn_004bd0e5( tMessageDialog* param_1 )
{
	tOptex::tGuard guard( &m0c );
	m00.insert( m00.end(), (const int&)param_1 );
	guard.Leave();
}

// FUNCTION: STARFLEETOP 0x004bd135
void fn_004bcfd3_class::fn_004bd135( tMessageDialog* param_1 )
{
	m0c.Enter();
	for( std::list<int>::iterator it = m00.begin(); it != m00.end(); )
	{
		if( *it == (int)param_1 )
			it = m00.erase( it );
		else
			++it;
	}
	m0c.Leave();
}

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

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global with an empty destructor (the lone
// `ret` at 0x004bd431); the object is not known, so it is written as a function.
// FUNCTION: STARFLEETOP 0x004bd238
void fn_004bd238()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x004bd28d
// FUNCTION: STARFLEETOP 0x004bd281
// FUNCTION: STARFLEETOP 0x004bd24e
std::string g_0091f8d0 = "MetaNewsText";
// FUNCTION: STARFLEETOP 0x004bd2e3
// FUNCTION: STARFLEETOP 0x004bd2d7
// FUNCTION: STARFLEETOP 0x004bd2a4
std::string g_0091f8c0 = "MetaNewsTextSlider";
