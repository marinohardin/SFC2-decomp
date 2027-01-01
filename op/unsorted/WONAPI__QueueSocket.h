//	WONAPI__QueueSocket.h: the socket a tWONInterSwitchConnection holds.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__QueueSocket_h
#define WONAPI__QueueSocket_h 1

#include "unsorted/fn_005d913f_object.h"

namespace WONAPI { class SocketOp; }
namespace WONAPI { class AsyncOp; }

// MATCH-ONLY: WONAPI_QUEUESOCKET_BUILT is set by the unit that builds and destroys the socket alone,
// which needs its base and members; the others keep the plain view.
#ifdef WONAPI_QUEUESOCKET_BUILT
#include <list>
#include "unsorted/WONAPI__AsyncSocket.h"

#include "unsorted/tObject_006d2b30.h"

class tThread;

// MATCH-ONLY: the list iterator's step the original shares (0x006e3ce0), by list<tThread*>'s name;
// declared as a specialization, so that VC6 calls it.
typedef std::list< tThread* > fn_006e3ce0_list;
template<> fn_006e3ce0_list::iterator fn_006e3ce0_list::iterator::operator++( int );

// MATCH-ONLY: the library's ~list, whose erase of one node is the body claimed as
// tObject_006d2b30::fn_006d2b30 (0x006d2b30).
inline void fn_006cf930_erase( tObject_006d2b30* owner, std::list< tElement_006dbc40 >::iterator first,
	std::list< tElement_006dbc40 >::iterator last )
{
	while( first != last )
		owner->fn_006d2b30( reinterpret_cast< const std::list< tElement_006dbc40 >::iterator& >(
			static_cast< const fn_006e3ce0_list::iterator& >( reinterpret_cast< fn_006e3ce0_list::iterator& >( first )++ ) ) );
}
template<> inline std::list< tElement_006dbc40 >::~list()
{
	fn_006cf930_erase( reinterpret_cast< tObject_006d2b30* >( this ), begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}

// MATCH-ONLY: the body of 0x0046de63, which 0x006cf930 expands for each of the six.
inline void fn_006cf830_release( void* object )
{
	if( ::InterlockedDecrement( reinterpret_cast< LONG* >( object ) + 1 ) <= 0 )
		delete reinterpret_cast< fn_0046de63_Object* >( object );
}

// HYPOTHESIS: the socket's counted pointers; 0x006cf830 zeroes six.
template< class T > class fn_006cf830_ptr
{
public:
	fn_006cf830_ptr() : m_value( 0 ) {}
	~fn_006cf830_ptr()
	{
		if( m_value )
			fn_006cf830_release( m_value );
	}

	T* m_value;
};

#define WONAPI_QUEUESOCKET_BASE WONAPI::AsyncSocket
#elif defined( WONAPI_QUEUESOCKET_POLYMORPHIC )
// MATCH-ONLY: the socket is an AsyncSocket (0x006cea30 ends with that class's destructor); only the
// units that need the base and the counted members set the switch.
#include <list>
#include "unsorted/WONAPI__AsyncSocket.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/tElement_006dbc40.h"
template<> std::list<tElement_006dbc40>::iterator std::list<tElement_006dbc40>::erase( iterator _F, iterator _L );	// 0x006d2b70
#define WONAPI_QUEUESOCKET_BASE AsyncSocket
#else
#define WONAPI_QUEUESOCKET_BASE fn_0046de63_object
#endif

// Name from the exe's RTTI, vftable 0x007b9d24; 0x005d7616 and 0x005d77d2 allocate 0x70 bytes.
// HYPOTHESIS: the base, whose first dword is then the vftable pointer: the counted pointer's
// assignment (0x005d91cc) takes the socket. The type of the constructor's parameter is a guess.
namespace WONAPI { class QueueSocket : public WONAPI_QUEUESOCKET_BASE
	{
	public:
		QueueSocket( long param_1 );	// 0x006cf830
		// HYPOTHESIS: void members of this class; 0x005d7a18 and 0x005d7b4e call them on the
		// connection's socket, the first two with its completion objects.
		void fn_006cfaa0( fn_0046de63_object* completion );
		void fn_006cfb50( fn_0046de63_object* completion );
		// HYPOTHESIS: a void member; ends the operation, one of the two that the socket runs.
		void fn_006cfc90( AsyncOp* op );
		void fn_006cfee0( SocketOp* op );
		// HYPOTHESIS: void; 0x006cfee0 calls it on the socket once the operation is set.
		void fn_006cff90();
		// HYPOTHESIS: inline; 0x005d8940 loads the handle as an expanded getter does (a plain
		// member access compiles differently there). The original's name is not known.
		unsigned int get_field_20() const { return field_20; }

#ifdef WONAPI_QUEUESOCKET_BUILT
		AsyncSocket* fn_006cf8b0();	// a slot of the vftable

		fn_006cf830_ptr< fn_0046de63_Object > field_4c;
		fn_006cf830_ptr< fn_0046de63_Object > field_50;
		fn_006cf830_ptr< fn_0046de63_object > field_54;
		fn_006cf830_ptr< fn_0046de63_object > field_58_ptr;
		fn_006cf830_ptr< SocketOp > field_5c_ptr;
		fn_006cf830_ptr< fn_0046de63_Object > field_60;
		std::list< tElement_006dbc40 > field_64;
#elif defined( WONAPI_QUEUESOCKET_POLYMORPHIC )
		// It declares no destructor: the original's stores no vftable.
		void fn_006d03e0();	// slot 1, over AsyncSocket's 0x006ce960
		void fn_006d0500();	// a slot of the vftable

		// HYPOTHESIS: counted pointers; the class each one points at is not told apart here.
		SmartPtr< fn_0046de63_Object > field_4c;	// the completion an operation without one gets
		SmartPtr< fn_0046de63_Object > field_50;	// the running operation's own completion
		SmartPtr< fn_0046de63_Object > field_54;	// the completions 0x006cfaa0 and 0x006cfb50 set
		SmartPtr< fn_0046de63_Object > field_58;
		SmartPtr< fn_0046de63_Object > field_5c;	// the receive operation
		SmartPtr< fn_0046de63_Object > field_60;	// the running operation
		std::list<tElement_006dbc40> field_64;	// the waiting operations
#else
	private:
		char field_10[ 0x20 - 0x10 ];

	public:
		unsigned int field_20;	// the socket handle: 0x005d837b passes it to getpeername

	private:
	public:
		// HYPOTHESIS: 0x006ce9b0 passes it to the new socket's constructor.
		long field_24;

	private:
		char field_28[ 0x54 - 0x28 ];

	public:
		// HYPOTHESIS: counted pointers to the completion objects that 0x006cfaa0 and 0x006cfb50
		// set; kept as plain pointers here.
		fn_0046de63_object* field_54;
		fn_0046de63_object* field_58;
		// HYPOTHESIS: a counted pointer to the receive operation that 0x006cfee0 sets.
		SocketOp* field_5c;

	private:
		char field_60[ 0x70 - 0x60 ];
#endif
	};
}

#ifdef WONAPI_QUEUESOCKET_BUILT
// MATCH-ONLY: the socket's other members read these two as plain pointers: a cast of the receive
// operation, which the counted pointer's class does not allow, and the registers of 0x006cfc90.
#define field_58 field_58_ptr.m_value
#define field_5c field_5c_ptr.m_value
#endif

// HYPOTHESIS: the same socket seen through its vftable, which the base above keeps as a plain
// dword; 0x005d804b calls slot 1 (0x006d03e0), whose name is not known.
class fn_006d03e0_object
{
public:
	virtual ~fn_006d03e0_object();
	virtual void vfunction2();	// 0x006d03e0
};

#endif
