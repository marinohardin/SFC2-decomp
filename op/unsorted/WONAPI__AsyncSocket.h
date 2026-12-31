//	WONAPI__AsyncSocket.h: the socket the operations of unsorted/fn_006D1000.cpp run on.
// Evidence:  class (RTTI; original file unknown)

#ifndef WONAPI__AsyncSocket_h
#define WONAPI__AsyncSocket_h 1

#include <list>
#include "unsorted/tWONMemberCallback.h"
#include "unsorted/fn_005d90f6_section.h"
#include "unsorted/fn_006cf290_object.h"

// HYPOTHESIS: an entry of the socket's list, deleted with it.
class fn_006cdc60_entry
{
public:
	virtual ~fn_006cdc60_entry();
};

class tRef_006e15b0;
// HYPOTHESIS: the list's erase is the one of a list of tThread pointers (bodies folded).
class tThread;

// Name from the exe's RTTI. HYPOTHESIS: 0x006cde10 is its member (it stands among the class's
// functions and is called on an operation's socket), and so are the three that 0x006d1ad0 calls;
// the parameters' and the results' types; the member at +0x20 is the system's socket.
namespace WONAPI { class AsyncSocket : public WONAPI::RefCount
	{
	public:
		AsyncSocket( int type );	// 0x006cdb50
		virtual ~AsyncSocket();	// 0x006cdc60
		virtual void fn_006ce960();	// HYPOTHESIS: slot 1; closes the socket
		int fn_006cde10( tRef_006e15b0& message );
		long fn_006cdf90();
		int fn_006ce1e0( int a1, int a2 );
		int fn_006ce330( const fn_006cf290_object& address );
		AsyncSocket* fn_006cdbe0();	// HYPOTHESIS: a new socket of the same kind

#ifndef WONAPI_REFCOUNT_COUNT	// MATCH-ONLY: see tWONMemberCallback.h
		long field_04;	// HYPOTHESIS: a reference count
#endif
		fn_005d90f6_section field_08;
		unsigned int field_20;
		int field_24;	// the kind: 0 a stream, 1 datagrams
		fn_006cf290_object field_28;	// HYPOTHESIS: the address it is connected to
		char field_3c;
		bool field_3d;
		char field_3e[ 0x40 - 0x3e ];
		std::list<tThread*> field_40;	// entries, seen as fn_006cdc60_entry
	};
}

#endif	// WONAPI__AsyncSocket_h
