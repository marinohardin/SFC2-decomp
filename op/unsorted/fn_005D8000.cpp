// Unit:      unsorted/fn_005D8000.cpp
// Functions: 0x005d8845 to 0x005d8ff5, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <winsock2.h>
#include <string>
#include "Common/Thread/Thread.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/WON/WONInterSwitchConnection.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/tWONMemberCallback.h"
#include "Common/SmartPtr.h"

// HYPOTHESIS: the class of 0x005d8ab2 is not known; only its callback at +0x12c is read.
class fn_005d8ab2_owner
{
public:
	void fn_005d8ab2( WONAPI::SmartPtr< WONAPI::AsyncOp > op );

	char				field_00[ 0x12c ];
	tCallback<int32>*	field_12c;
};

// FUNCTION: STARFLEETOP 0x005d8845
WONAPI::SendMsgOp::SendMsgOp( fn_0046de63_object* data, long param_2 ) :
	SendBytesOp( 0, param_2 ),
	field_64( reinterpret_cast< fn_0046de63_Object* >( data ) )
{
}

// HYPOTHESIS: the argument's pointed-at class.
// FUNCTION: STARFLEETOP 0x005d8ab2
void fn_005d8ab2_owner::fn_005d8ab2( WONAPI::SmartPtr< WONAPI::AsyncOp > op )
{
	if( op.get()->field_30 == 0 )
	{
		tThreadPool::Instance()->QueueWorkItem( field_12c, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x005d8d1d
void tWONInterSwitchConnection::fn_005d8d1d( long param_1 )
{
	if( !field_1c4 )
	{
		fn_005d8940();
	}
	else
	{
		field_21ec->vfunction6();
	}
}

// HYPOTHESIS: the pointed-at class. The body is the template's in WONAPI__SocketOp.h.
// MATCH-ONLY: the explicit specialization gives the claim a definition in this unit.
// FUNCTION: STARFLEETOP 0x005d8e02
template<>
inline WONAPI::SmartPtr< WONAPI::SendMsgOp >::SmartPtr( WONAPI::SendMsgOp* value ) :
	m_value( value ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( value ) + 1 ), value ) : 0 )
{
}

// MATCH-ONLY: the explicit instantiation makes this unit emit it.
template class WONAPI::SmartPtr< WONAPI::SendMsgOp >;

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005d8e6f_owner
{
public:
	int fn_005d8e6f();

	int	m_0;
};

// FUNCTION: STARFLEETOP 0x005d8e6f
int fn_005d8e6f_owner::fn_005d8e6f()
{
	return m_0;
}

// HYPOTHESIS: the callback's call of its member, as 0x005d6f55; the name is not known.
// FUNCTION: STARFLEETOP 0x005d8e72
template<> void tWONMemberCallback< tWONInterSwitchConnection, WONAPI::SmartPtr< WONAPI::AsyncOp > >::fn_005d8e72( WONAPI::SmartPtr< WONAPI::AsyncOp > argument )
{
	( m_object->*m_method )( argument );
}

// MATCH-ONLY: serves 0x005d8ec8, the tInterlockedScalar<bool> deleting destructor; the
// explicit specialization gives the claim a destructor definition in this unit. It is inline, as
// the template's own is, so that every unit's copy is of one kind.
// FUNCTION: STARFLEETOP 0x005d8ec8
template<>
inline tInterlockedScalar< bool >::~tInterlockedScalar()
{
}

// MATCH-ONLY: the explicit instantiation makes this unit emit it.
template class tInterlockedScalar< bool >;

// MATCH-ONLY: the explicit instantiation makes this unit emit the constructor of 0x005d8ef2.
template class tInterlockedType< bool >;

// HYPOTHESIS: the pointed-at class is one with its tRefCount at offset 0; no caller shows which.
// FUNCTION: STARFLEETOP 0x005d8f63
template<> tRefCount* tSmartPtr< tRefCount >::operator=( tRefCount* pPtr )
{
	if( fObject != pPtr )
	{
		if( fObject )
		{
			fObject->Release();
		}
		if( pPtr )
		{
			fObject = pPtr;
			pPtr->AddRef();
			return fObject;
		}
		fObject = 0;
	}
	return fObject;
}
