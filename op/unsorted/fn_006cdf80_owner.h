//	fn_006cdf80_owner.h: the socket object 0x006cdf80 is claimed on.
//	Include <winsock2.h> first.

#ifndef fn_006cdf80_owner_h
#define fn_006cdf80_owner_h 1

// HYPOTHESIS: a socket address; only its size and the member 0x00727a30 called on it are known.
struct fn_006ce330_address
{
	int	m_00[5];
};

// HYPOTHESIS: the owner is unknown; the member at 0x20 is a socket, the one at 0x24 its kind
// (0 a stream, 1 datagrams), the one at 0x28 the address it is connected to.
class fn_006cdf80_owner
{
public:
	virtual void fn_vfunction0();
	virtual void fn_vfunction1();

	bool fn_006cdf80();
	unsigned short fn_006cdf90();
	int fn_006ce030();
	int fn_006ce1e0(unsigned short port, bool reuseAddress);
	int fn_006ce330(const fn_006ce330_address& address);
	int fn_006ce420(int backlog);
	int fn_006ce4c0(unsigned int timeout);
	void fn_006ce5f0(unsigned int timeout);
	void fn_006ce6a0(unsigned int timeout);
	int fn_006ce750(const char* data, int length, int* sent);
#ifdef FN_006CE800_NOTHROW	// MATCH-ONLY: for unsorted/fn_006D2000.cpp, where the lock's count is not stored before the call
	int fn_006ce800(char* data, int length, int* received) throw();
#else
	int fn_006ce800(char* data, int length, int* received);
#endif
	void fn_006ce8c0();

	char	pad04[4];
	CRITICAL_SECTION	m_08;
	SOCKET	m_20;
	int	m_24;
	fn_006ce330_address	m_28;
	char	m_3c;
	bool	m_3d;
};

#endif	// fn_006cdf80_owner_h
