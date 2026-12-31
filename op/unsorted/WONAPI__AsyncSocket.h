//	WONAPI__AsyncSocket.h: the library's socket. Name from the exe's RTTI.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__AsyncSocket_h
#define WONAPI__AsyncSocket_h 1

class tRef_006e15b0;
class fn_006cf290_object;

// HYPOTHESIS: 0x006cde10 is its member (it stands among the class's functions and is called on an
// operation's socket), and so are the three that 0x006d1ad0 calls; the parameters' and the results'
// types; the member at +0x20 is the system's socket. 0x006cf830 passes its long to the constructor.
namespace WONAPI { class AsyncSocket
	{
	public:
		AsyncSocket( long flag );	// 0x006cdb50
		virtual ~AsyncSocket();
		int fn_006cde10( tRef_006e15b0& message );
		long fn_006cdf90();
		int fn_006ce1e0( int a1, int a2 );
		int fn_006ce330( const fn_006cf290_object& address );

		long m04;
		long m08;
		char field_0c[ 0x20 - 0x0c ];
		unsigned int field_20;
		long field_24;
		char field_28[ 0x4c - 0x28 ];
	};
}

#endif
