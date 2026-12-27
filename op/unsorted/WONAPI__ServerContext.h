//	WONAPI__ServerContext.h: the servers an operation of the lobby service may use.
// Evidence:  class (RTTI, vftable 0x007b4a6c; original file unknown)

#ifndef WONAPI__ServerContext_h
#define WONAPI__ServerContext_h 1

class fn_006cf290_object;

// 0x005d4ee3 allocates 0x44 bytes.
namespace WONAPI { class ServerContext
	{
	public:
		ServerContext();	// 0x005d5377
		virtual ~ServerContext();	// 0x005d5439
		// HYPOTHESIS: adds one server's address; returns nothing.
		void fn_006de3a0( const fn_006cf290_object& address );

	private:
		char field_04[ 0x44 - 0x04 ];
	};
}

#endif	// WONAPI__ServerContext_h
