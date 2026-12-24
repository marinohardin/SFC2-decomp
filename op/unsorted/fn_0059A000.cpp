// Unit:      unsorted/fn_0059A000.cpp
// Functions: 0x0059a137 to 0x0059a416, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>
#include "Common/Thread/Optex.h"
#include "Common/Thread/ThreadEvent.h"
#include "Common/Thread/WaitForObject.h"
#include "Common/SmartPtr.h"

// MATCH-ONLY: the destructor restated with throw(), which Optex.h does not declare: the original's
// ~fn_0059a25d_Object stores no try state before calling it. Its body is the one at 0x004296c8.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

// HYPOTHESIS: a red-black tree node with a 0x5c-byte value and its iterator; not identified.
struct fn_0059a137_Node
{
	fn_0059a137_Node	*m00_left;
	fn_0059a137_Node	*m04_parent;
	fn_0059a137_Node	*m08_right;
	char	m0c_value[0x5c];
	char	m68_color;
	char	m69_isnil;
};

class fn_0059a137_Iterator
{
public:
	void fn_0059a137();

	fn_0059a137_Node	*m00_node;
};

// HYPOTHESIS: the iterator's decrement (_Dec).
// FUNCTION: STARFLEETOP 0x0059a137
void fn_0059a137_Iterator::fn_0059a137()
{
	if( m00_node->m68_color == 0 && m00_node->m04_parent->m04_parent == m00_node )
		m00_node = m00_node->m08_right;
	else if( !m00_node->m00_left->m69_isnil )
	{
		fn_0059a137_Node *p = m00_node->m00_left;
		while( !p->m08_right->m69_isnil )
			p = p->m08_right;
		m00_node = p;
	}
	else
	{
		fn_0059a137_Node *p;
		while( m00_node == ( p = m00_node->m04_parent )->m00_left )
			m00_node = p;
		m00_node = p;
	}
}

// HYPOTHESIS: the class is not named by the exe; only its first member, an unsigned value, is known.
class fn_0059a172_Object
{
public:
	bool fn_0059a172(unsigned long value) const;

	unsigned long m_00;
};

#include "unsorted/fn_0059a25d_Object.h"
// The classes are in unsorted/fn_0059a25d_Object.h; empty lines keep the line numbers.

















// FUNCTION: STARFLEETOP 0x0059a172
bool fn_0059a172_Object::fn_0059a172(unsigned long value) const
{
	bool below = m_00 < value;
	return below;
}

// HYPOTHESIS: the class is not named by the exe; an event at +0x08, a string at +0x14 and the
// timeout of the wait at +0x24.
class fn_0059a17e_object
{
public:
	std::string fn_0059a17e();

	char	pad00[0x08];
	tThreadEvent	m_08;
	std::string	m_14;
	int32u	m_24;
};

// FUNCTION: STARFLEETOP 0x0059a17e
std::string fn_0059a17e_object::fn_0059a17e()
{
	tWaitForObject::Wait( m_08, m_24 );
	return m_14;
}

#include "unsorted/tStatTracker.h"

// MATCH-ONLY: the counter's auto_ptr as the flag and the pointer the assignment reads and writes.
template<class T>
struct fn_0059a1f8_view
{
	bool	fOwns;
	T*	fPtr;
};

// FUNCTION: STARFLEETOP 0x0059a1f8
template<class T>
tStatCounter<T>& tStatCounter<T>::operator=( const tStatCounter<T>& other )
{
	if( this != &other ) {
		fn_0059a1f8_view<T>* to = reinterpret_cast<fn_0059a1f8_view<T>*>( &field_0 );
		const fn_0059a1f8_view<T>* from = reinterpret_cast<const fn_0059a1f8_view<T>*>( &other.field_0 );
		if( to->fOwns ) {
			if( to->fPtr ) {
				delete to->fPtr;
				to->fPtr = 0;
			}
			to->fOwns = false;
		}
		if( from->fOwns ) {
			to->fOwns = true;
			to->fPtr = new T( *from->fPtr );
		} else {
			to->fOwns = false;
			to->fPtr = from->fPtr;
		}
	}
	return *this;
}

template class tStatCounter<long>;

// FUNCTION: STARFLEETOP 0x0059a25d
inline fn_0059a25d_Object::~fn_0059a25d_Object()
{
	fn_0059a416();
}

// MATCH-ONLY: never called; makes VC6 emit the destructor above out of line.
#pragma inline_depth( 0 )
void fn_0059a25d_use( fn_0059a25d_Object* object )
{
	object->~fn_0059a25d_Object();
}
#pragma inline_depth()

// HYPOTHESIS: the analysis names 0x0059a28c and 0x0059a2ec slots of
// tMemberCallback<tCharacterCtlrS,nSwitch::tAddress::tStatusChangeInfo>;
// fn_0057a96e_info stands in for tStatusChangeInfo.
#include "unsorted/fn_0057a96e_info.h"
#include "Common/MemberCallback.h"

#include "unsorted/tCharacterCtlrS.h"
// The class is in unsorted/tCharacterCtlrS.h; empty lines keep the line numbers.

// FUNCTION: STARFLEETOP 0x0059a28c
template< typename tnMemberClass, typename tnResult >
void tMemberCallback<tnMemberClass,tnResult>::operator()( tnResult result )
{
	(fpMemberClass->*fpMemberFunction)( result );
}

// HYPOTHESIS: the bodies are identical, so which of 0x0059a28c and 0x0059a2ec is operator() and which Callback is a guess from their order.
// FUNCTION: STARFLEETOP 0x0059a2ec
template< typename tnMemberClass, typename tnResult >
void tMemberCallback<tnMemberClass,tnResult>::Callback( tnResult result )
{
	(fpMemberClass->*fpMemberFunction)( result );
}

template class tMemberCallback<tCharacterCtlrS, fn_0057a96e_info>;

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x0059a3cf.
// HYPOTHESIS: a reference counted object with 0x0c bytes of another base before tRefCount.
struct fn_0059a3cf_base
{
	virtual ~fn_0059a3cf_base();

	char	m_04[0x08];
};

class fn_0059a3cf_refobject : public fn_0059a3cf_base, public tRefCount
{
};

// HYPOTHESIS: the member at +0x04, known by its copy constructor at 0x00599b5d.
struct fn_00599b5d
{
	fn_00599b5d(const fn_00599b5d&);
};

struct fn_0059a3cf_elem
{
	fn_0059a3cf_elem(const fn_0059a3cf_elem&);

	tConstSmartPtr<fn_0059a3cf_refobject>	m_00;
	fn_00599b5d	m_04;
};

// FUNCTION: STARFLEETOP 0x0059a3a2
void fn_0059a3a2(fn_0059a3cf_elem* _P, const fn_0059a3cf_elem& _V)
{
	new ((void*)_P) fn_0059a3cf_elem(_V);
}

// FUNCTION: STARFLEETOP 0x0059a3cf
fn_0059a3cf_elem::fn_0059a3cf_elem(const fn_0059a3cf_elem& _X)
	: m_00( _X.m_00 ), m_04( _X.m_04 )
{
}

// FUNCTION: STARFLEETOP 0x0059a416
void fn_0059a25d_Object::fn_0059a416()
{
	m_04.Enter();
	if (m_00 != 0) {
		delete m_00;
		m_00 = 0;
	}
	m_04.Leave();
}
