//	fn_006e7f40_ref.h: the counted pointer whose assignment is 0x006e7f40, shared by
//	fn_006DF000.cpp and fn_006E0000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e7f40_ref_h
#define fn_006e7f40_ref_h 1

#include <windows.h>
#include "unsorted/fn_0046de63_Object.h"
#include "unsorted/fn_005d913f_object.h"

// Name from the symbol evidence for 0x006ce990; 0x006df130 allocates 0x70 bytes.
// HYPOTHESIS: the base, as QueueSocket's, the parameter's type and that 0x006cedb0 is a member.
namespace WONAPI { class BlockingSocket : public fn_0046de63_object
	{
	public:
		BlockingSocket( long param_1 );	// 0x006ce990
		int fn_006cedb0( fn_0046de63_object* message, unsigned int timeout );	// 0 when it succeeds
		int fn_006cee90( fn_0046de63_object** message, unsigned int timeout );	// 0 when it succeeds

	private:
		char field_10[ 0x70 - 0x10 ];
	};
}

// HYPOTHESIS: the operation's counted pointer to its socket. 0x006df130 calls the assignment at
// 0x006e7f40 to clear it and expands the same body to set it.
class fn_006e7f40_ref
{
public:
	void fn_006e7f40( WONAPI::BlockingSocket* socket );
	void set( WONAPI::BlockingSocket* socket )
	{
		if( mPtr != socket )
		{
			if( mPtr )
				reinterpret_cast< fn_0046de63_Object* >( mPtr )->fn_0046de63();
			mPtr = socket ? ( ::InterlockedIncrement( &socket->m04 ), socket ) : 0;
		}
	}

	WONAPI::BlockingSocket* mPtr;
};

#endif	// fn_006e7f40_ref_h
