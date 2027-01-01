//	WONAPI__ServerRequestOp.h: the operation that sends a server a request and waits for the reply.
// Evidence:  class (RTTI: WONAPI::ServerRequestOp; original file unknown)

#ifndef WONAPI__ServerRequestOp_h
#define WONAPI__ServerRequestOp_h 1

#include "unsorted/fn_0046de63_Object.h"
#ifdef WONAPI_GETDIROP_MEMBERS	// MATCH-ONLY: for the unit of 0x006e8fb0 (GetDirOp's destructor), which expands this one's
#define WONAPI_SERVEROP_DTOR_DECLARED
#include <list>
#include "unsorted/WONAPI__ServerOp.h"
#include "unsorted/fn_005d6a66_value.h"
#include "unsorted/tElement_006dbc40.h"
typedef WONAPI::ServerOp fn_006dea40_base;
#define SERVERREQUESTOP_RESULT field_30
// HYPOTHESIS: a counted pointer that is released through 0x005d6a66.
class fn_006e8fb0_ref
{
public:
	~fn_006e8fb0_ref() { m_00.fn_005d6a66(); }

	fn_005d6a66_value m_00;
};
#elif defined( WONAPI_SERVERREQUESTOP_MEMBERS )	// MATCH-ONLY: for the unit that defines the constructor
#include <list>
#include "unsorted/fn_006cf290_object.h"
#include "unsorted/WONAPI__ServerOp.h"
typedef WONAPI::ServerOp fn_006dea40_base;
#define SERVERREQUESTOP_RESULT field_30
#elif defined( SERVERREQUESTOP_ON_SERVEROP )	// MATCH-ONLY: for the unit of the destructor (0x005d8ff5)
#include <list>
#include "unsorted/WONAPI__ServerOp.h"
typedef WONAPI::ServerOp fn_006dea40_base;
#define SERVERREQUESTOP_RESULT field_30
// The copy of the list's destructor that 0x005d8ff5 calls (0x005d6a72).
template<> std::list<int>::~list();
#elif defined( WONAPI_GETCERTOP_MEMBERS )	// MATCH-ONLY: for unsorted/fn_006D8000.cpp, where the compiler makes GetCertOp's destructor from the members
#include "unsorted/fn_006d8230_members.h"
typedef WONAPI::ServerOp fn_006dea40_base;
#define SERVERREQUESTOP_RESULT field_30
#elif defined( WONAPI_SERVERREQUESTOP_EXPANDED )	// MATCH-ONLY: for unsorted/fn_006E4000.cpp: DetectFirewallOp's destructor expands those of the pointers and the list, where GetCertOp's calls them
#include <list>
#include "unsorted/WONAPI__ServerOp.h"
typedef WONAPI::ServerOp fn_006dea40_base;
#define SERVERREQUESTOP_RESULT field_30
class tThread;
// The list's step (0x006e3ce0) and its erase of one element (0x006dd880), which the original shares
// between its lists.
typedef std::list< tThread* > fn_006e3ce0_list;
template<> fn_006e3ce0_list::iterator fn_006e3ce0_list::iterator::operator++( int );
template<> std::list< tThread* >::iterator std::list< tThread* >::erase( iterator _P );
// MATCH-ONLY: the library's range erase, its step _F++ through a pointer to the member, or VC6
// expands it.
template<> inline std::list< tThread* >::iterator std::list< tThread* >::erase( iterator _F, iterator _L )
{
	typedef fn_006e3ce0_list::iterator tIterator;
	typedef tIterator (tIterator::*iStep)( int );
	iStep step = &tIterator::operator++;
	while ( _F != _L )
		erase( ( _F.*step )( 0 ) );
	return ( _F );
}
#else
#include "unsorted/fn_006e0520_owner.h"
typedef fn_006e0520_owner fn_006dea40_base;
#define SERVERREQUESTOP_RESULT m30
#endif

// MATCH-ONLY: the vftable by address, stored by the constructor's own statement, for unsorted/fn_006DE000.cpp:
// that unit otherwise emits the vftable, and with it a speed-built copy of the claimed deleting destructor
// (0x005d9088).
#ifdef WONAPI_SERVERREQUESTOP_VFTABLE_BY_ADDRESS
extern const void* const g_007b4bac [];
namespace WONAPI { class __declspec( novtable ) ServerRequestOp; }
#define WONAPI_STORE_SERVERREQUESTOP_VFTABLE *reinterpret_cast< const void* const** >( this ) = g_007b4bac ;
#endif

// Name from the exe's RTTI, which gives it the bases WONAPI::ServerOp, AsyncOpWithTracker and
// AsyncOp. HYPOTHESIS: fn_006e0520_owner stands for the last of them, whose members are claimed
// there; and the constructor takes the counted object as a plain pointer.
namespace WONAPI { class ServerRequestOp : public fn_006dea40_base
	{
	public:
		ServerRequestOp( fn_0046de63_Object* param_1 );	// 0x006dea40
#if defined( WONAPI_GETCERTOP_MEMBERS ) || defined( WONAPI_SERVERREQUESTOP_EXPANDED ) || defined( WONAPI_GETDIROP_MEMBERS )
		virtual ~ServerRequestOp() {}
#else
		virtual ~ServerRequestOp();
#endif
		// HYPOTHESIS: virtual, as the table knows it from a vftable; the slots before it are not declared.
		virtual long fn_005d9082();
		void fn_006df6d0();
		void fn_006df7d0();
#ifdef WONAPI_SERVERREQUESTOP_MEMBERS
		// HYPOTHESIS: the slot of the vftable that AsyncOpWithTracker::fn_006de8e0 fills with a refusal;
		// not declared virtual, because the two placeholder names cannot override each other.
		bool fn_006deef0( WONAPI::AsyncOp* op, int kind );
#endif

	protected:
#ifdef WONAPI_GETDIROP_MEMBERS
		// HYPOTHESIS: the types of the members, from the calls that destroy them.
		std::list< unsigned long > field_9c;	// HYPOTHESIS: the element is one word without a destructor
		char field_a8[ 0xac - 0xa8 ];
		tElement_006dbc40 field_ac;
		char field_b0[ 0xd0 - 0xb0 ];
		fn_006e8fb0_ref field_d0;
		SmartPtr< fn_0046de63_Object > field_d4;	// HYPOTHESIS: the request, a byte block
		SmartPtr< fn_0046de63_Object > field_d8;	// HYPOTHESIS: the reply, a byte block
#elif defined( WONAPI_SERVERREQUESTOP_MEMBERS )
		// HYPOTHESIS: the members, as fn_006de910_owner has them, whose functions are this class's.
		std::list< fn_006cf290_object > field_9c;
		void* field_a8;
		SmartPtr< fn_0046de63_Object > field_ac;
		bool field_b0;
		bool field_b1;
		fn_006cf290_object field_b4;
		bool field_c8;
		int field_cc;
		SmartPtr< fn_0046de63_Object > field_d0;
		SmartPtr< fn_0046de63_Object > field_d4;	// the request
		SmartPtr< fn_0046de63_Object > field_d8;	// the reply
#elif defined( SERVERREQUESTOP_ON_SERVEROP )
		// HYPOTHESIS: the types, from what the destructor releases; the copy of the list's destructor
		// it calls is the one for int.
		std::list<int> field_9c;
		char field_a8[ 0xac - 0xa8 ];
		WONAPI::SmartPtr< fn_0046de63_Object > field_ac;
		char field_b0[ 0xd0 - 0xb0 ];
		WONAPI::SmartPtr< fn_0046de63_Object > field_d0;
		WONAPI::SmartPtr< fn_0046de63_Object > field_d4;
		WONAPI::SmartPtr< fn_0046de63_Object > field_d8;
#elif defined( WONAPI_GETCERTOP_MEMBERS )
		fn_006d8230_list field_9c;
		char field_a8[ 0xac - 0xa8 ];
		tElement_006dbc40 field_ac;
		char field_b0[ 0xd0 - 0xb0 ];
		fn_006d8230_value field_d0;
		fn_006d8230_ref field_d4;	// HYPOTHESIS: the request, a byte block
		fn_006d8230_ref field_d8;	// HYPOTHESIS: the reply, a byte block
#elif defined( WONAPI_SERVERREQUESTOP_EXPANDED )
		std::list< tThread* > field_9c;	// HYPOTHESIS: a list; its element is not known
		char field_a8[ 0xac - 0xa8 ];
		fn_006d4b60_ref< fn_0046de63_Object > field_ac;
		char field_b0[ 0xd0 - 0xb0 ];
		fn_006d4b60_ref< fn_0046de63_Object > field_d0;
		fn_006d4b60_ref< fn_0046de63_Object > field_d4;	// HYPOTHESIS: the request, a byte block
		// MATCH-ONLY: the reply read as bytes, the name the other units' layout has for it.
		__declspec( property( get = fn_reply ) ) char* field_d8;
		char* fn_reply() { return reinterpret_cast< char* >( &m_reply ); }
		fn_006d4b60_ref< fn_0046de63_Object > m_reply;	// HYPOTHESIS: the reply, a byte block
#else
		char field_3c[ 0x80 - 0x3c ];
		void* field_80;	// HYPOTHESIS: a counted pointer to the socket
		char field_84[ 0xac - 0x84 ];
		void* field_ac;	// HYPOTHESIS: a counted pointer
		char field_b0[ 0xd4 - 0xb0 ];
		fn_006d4b60_ref< fn_0046de63_Object > field_d4;	// HYPOTHESIS: the request, a byte block
		char field_d8[ 0xdc - 0xd8 ];
#endif
	};
}

#endif	// WONAPI__ServerRequestOp_h
