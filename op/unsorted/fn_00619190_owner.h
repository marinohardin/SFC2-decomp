//	fn_00619190_owner.h: the address of a connection, whose list 0x00619190 returns.

#ifndef fn_00619190_owner_h
#define fn_00619190_owner_h 1

class fn_0060f640_str;

// HYPOTHESIS: the owner is unknown; the shape and 0x00611f90's calls are the only evidence.
class fn_00619190_owner
{
public:
	int * fn_00619190();
	// HYPOTHESIS: the callees of 0x00611f90, which fills in the address for each kind of
	// connection; the types are from its pushes only.
	void fn_00618990( const char* address, int port );
	void fn_00618b40();
	void fn_00618df0( const fn_0060f640_str& modem, const fn_0060f640_str& phone );
	void fn_006191a0( const void* port, int baudRate, int stopBits, int parity, int flowControl );

	char	pad00[0x70];
	int	m_70;
};

#endif	// fn_00619190_owner_h
