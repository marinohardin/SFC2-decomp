//	WONAPI__ServerRequestOp.h: the operation that sends a server a request and waits for the reply.
// Evidence:  class (RTTI: WONAPI::ServerRequestOp; original file unknown)

#ifndef WONAPI__ServerRequestOp_h
#define WONAPI__ServerRequestOp_h 1

#include "unsorted/fn_0046de63_Object.h"
#ifdef WONAPI_SERVERREQUESTOP_MEMBERS	// MATCH-ONLY: for the unit that defines the constructor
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
#else
#include "unsorted/fn_006e0520_owner.h"
typedef fn_006e0520_owner fn_006dea40_base;
#define SERVERREQUESTOP_RESULT m30
#endif

// Name from the exe's RTTI, which gives it the bases WONAPI::ServerOp, AsyncOpWithTracker and
// AsyncOp. HYPOTHESIS: fn_006e0520_owner stands for the last of them, whose members are claimed
// there; and the constructor takes the counted object as a plain pointer.
namespace WONAPI { class ServerRequestOp : public fn_006dea40_base
	{
	public:
		ServerRequestOp( fn_0046de63_Object* param_1 );	// 0x006dea40
		virtual ~ServerRequestOp();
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
#ifdef WONAPI_SERVERREQUESTOP_MEMBERS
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
