//	WONAPI__QueueSocket.h: the socket a tWONInterSwitchConnection holds.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__QueueSocket_h
#define WONAPI__QueueSocket_h 1

#include "unsorted/fn_005d913f_object.h"

namespace WONAPI { class SocketOp; }
namespace WONAPI { class AsyncOp; }

// Name from the exe's RTTI, vftable 0x007b9d24; 0x005d7616 and 0x005d77d2 allocate 0x70 bytes.
// HYPOTHESIS: the base, whose first dword is then the vftable pointer: the counted pointer's
// assignment (0x005d91cc) takes the socket. The type of the constructor's parameter is a guess.
// MATCH-ONLY: the socket is polymorphic (0x006ce990 stores a vftable over its first dword); only
// the unit that needs that sees a base with a virtual function, of the same size.
#ifdef WONAPI_QUEUESOCKET_POLYMORPHIC
class fn_006ce990_base
{
public:
	virtual ~fn_006ce990_base();
	long m04;
	long m08;
	long m0c;
};
#define WONAPI_QUEUESOCKET_BASE fn_006ce990_base
#else
#define WONAPI_QUEUESOCKET_BASE fn_0046de63_object
#endif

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
	};
}

// HYPOTHESIS: the same socket seen through its vftable, which the base above keeps as a plain
// dword; 0x005d804b calls slot 1 (0x006d03e0), whose name is not known.
class fn_006d03e0_object
{
public:
	virtual ~fn_006d03e0_object();
	virtual void vfunction2();	// 0x006d03e0
};

#endif
