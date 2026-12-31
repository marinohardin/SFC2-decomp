// Unit:      unsorted/fn_006CDB50.cpp
// Functions: 0x006cdb50 to 0x006cdfe0, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#include <winsock2.h>
#include <stdio.h>
#include <string.h>
#include <list>

#include "unsorted/fn_006cdd20_owner.h"
#define WONAPI_REFCOUNT_COUNT	// MATCH-ONLY: see unsorted/tWONMemberCallback.h
#include "unsorted/WONAPI__AsyncSocket.h"

// FUNCTION: STARFLEETOP 0x006cdb50
WONAPI::AsyncSocket::AsyncSocket( int type )
{
	field_24 = type;
	field_20 = INVALID_SOCKET;
	field_3c = 4;
	field_3d = false;
}

// MATCH-ONLY: not a function of the original. The constructor makes VC6 emit two destructors of the
// headers here; a function of this file after them puts the file's name back in the compiler's
// listing, by which the harness finds 0x006cdbe0.
void fn_emit_006cdbe0() {}

// FUNCTION: STARFLEETOP 0x006cdbe0
WONAPI::AsyncSocket* WONAPI::AsyncSocket::fn_006cdbe0()
{
	return new WONAPI::AsyncSocket( field_24 );
}

// FUNCTION: STARFLEETOP 0x006cdc40
// FUNCTION: STARFLEETOP 0x006cdc60
WONAPI::AsyncSocket::~AsyncSocket()
{
	fn_006ce960();
	for (std::list<tThread*>::iterator it = field_40.begin(); it != field_40.end(); ++it)
		delete reinterpret_cast<fn_006cdc60_entry*>(*it);
}

// FUNCTION: STARFLEETOP 0x006cdd20
void fn_006cdd20_owner::fn_006cdd20(char a1)
{
	m_3c = a1;
}

#include "unsorted/fn_006cdd30_owner.h"








// FUNCTION: STARFLEETOP 0x006cdd30
char fn_006cdd30_owner::fn_006cdd30()
{
	return m_3c;
}

#include "unsorted/fn_006cdde0_owner.h"




























// HYPOTHESIS: an entry of the list below; only the two slots its callers use are known.
class fn_006cdd40_entry
{
public:
	virtual void fn_vfunction0();
	virtual int fn_vfunction1(int a1);
	virtual int fn_vfunction2(int a1);
};

// MATCH-ONLY: the library's _Buynode without its null test of the next link: 0x006cdd40 stores
// that link untested, where the library's own body tests both.
template<> inline std::list<fn_006cdd40_entry*>::_Nodeptr std::list<fn_006cdd40_entry*>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
	_Acc::_Next( _S ) = _Narg;
	_Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
	return _S;
}

// HYPOTHESIS: the owner is unknown; the critical section at 0x08 guards the list at 0x40.
class fn_006cdd40_owner
{
public:
	void fn_006cdd40(fn_006cdd40_entry* entry);
	int fn_006cde10(int a1);
	int fn_006cdeb0(int a1);

	char	pad00[8];
	CRITICAL_SECTION	m_08;
	char	pad20[0x40 - 0x20];
	std::list<fn_006cdd40_entry*>	m_40;
};

// HYPOTHESIS: adds an entry at the end of the list.
// FUNCTION: STARFLEETOP 0x006cdd40
void fn_006cdd40_owner::fn_006cdd40(fn_006cdd40_entry* entry)
{
	fn_006cdde0_owner lock(&m_08);
	m_40.push_back(entry);
}

// FUNCTION: STARFLEETOP 0x006cdde0
void fn_006cdde0_owner::fn_006cdde0()
{
	while (mCount > 0) {
		::LeaveCriticalSection(mSection);
		--mCount;
	}
}

// HYPOTHESIS: asks the entries from the last to the first, until one answers.
// FUNCTION: STARFLEETOP 0x006cde10
int fn_006cdd40_owner::fn_006cde10(int a1)
{
	fn_006cdde0_owner lock(&m_08);
	std::list<fn_006cdd40_entry*>::iterator it = m_40.end();
	while (it != m_40.begin()) {
		--it;
		int result = (*it)->fn_vfunction2(a1);
		if (result != 0)
			return result;
	}
	return 0;
}

// HYPOTHESIS: asks the entries from the first to the last, until one answers.
// FUNCTION: STARFLEETOP 0x006cdeb0
int fn_006cdd40_owner::fn_006cdeb0(int a1)
{
	fn_006cdde0_owner lock(&m_08);
	std::list<fn_006cdd40_entry*>::iterator it;
	for (it = m_40.begin(); it != m_40.end(); ++it) {
		int result = (*it)->fn_vfunction1(a1);
		if (result != 0)
			return result;
	}
	return 0;
}

// HYPOTHESIS: what 100001 stands for; both pending-operation errors map to it.
// FUNCTION: STARFLEETOP 0x006cdf60
int fn_006cdf60()
{
	int error = ::WSAGetLastError();
	if (error == WSAEWOULDBLOCK || error == WSAEINPROGRESS) {
		error = 100001;
	}
	return error;
}

#include "unsorted/fn_006cdf80_owner.h"









// FUNCTION: STARFLEETOP 0x006cdf80
bool fn_006cdf80_owner::fn_006cdf80()
{
	return m_20 != INVALID_SOCKET;
}

// HYPOTHESIS: the port the socket is bound to, 0 when it is not open.
// FUNCTION: STARFLEETOP 0x006cdf90
unsigned short fn_006cdf80_owner::fn_006cdf90()
{
	if (!fn_006cdf80())
		return 0;

	sockaddr_in address;
	int length = sizeof(address);
	if (::getsockname(m_20, (sockaddr*)&address, &length) != 0)
		return 0;
	return ::ntohs(address.sin_port);
}

// FUNCTION: STARFLEETOP 0x006cdfe0
int fn_006cdfe0()
{
	WSADATA data;
	if (::WSAStartup(MAKEWORD(1, 1), &data) != 0) {
		return fn_006cdf60();
	}
	return 0;
}

#include "unsorted/fn_00727a30_owner.h"

// HYPOTHESIS: ends the use of Winsock. It lies in the page of unsorted/fn_006CE000.cpp.
// FUNCTION: STARFLEETOP 0x006ce010
int fn_006ce010()
{
	if (::WSACleanup() != 0) {
		return fn_006cdf60();
	}
	return 0;
}

// HYPOTHESIS: the functions below lie in the address page of unsorted/fn_006CE000.cpp but were
// compiled in this file: the original gives the lock's stack room to other locals, which the
// compiler does only when it has seen the body of fn_006cdf60.

// HYPOTHESIS: opens a socket of the object's kind and makes it non-blocking.
// FUNCTION: STARFLEETOP 0x006ce030
int fn_006cdf80_owner::fn_006ce030()
{
	fn_006cdde0_owner lock(&m_08);

	if (fn_006cdf80())
		fn_vfunction1();

	switch (m_24)
	{
	case 0:
		m_20 = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
		break;
	case 1:
		m_20 = ::socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
		break;
	}
	if (m_20 == INVALID_SOCKET)
		return fn_006cdf60();

	BOOL broadcast;
	if (m_24 == 0)
	{
		linger option;
		option.l_onoff = 0;
		if (::setsockopt(m_20, SOL_SOCKET, SO_LINGER, (char*)&option, sizeof(option)) == SOCKET_ERROR)
			return fn_006cdf60();
	}
	if (m_24 == 1)
	{
		broadcast = TRUE;
		if (::setsockopt(m_20, SOL_SOCKET, SO_BROADCAST, (char*)&broadcast, sizeof(broadcast)) == SOCKET_ERROR)
			return fn_006cdf60();
	}

	u_long nonBlocking = 1;
	if (::ioctlsocket(m_20, FIONBIO, &nonBlocking) == SOCKET_ERROR)
		return fn_006cdf60();
	return 0;
}

// HYPOTHESIS: binds the socket to a port of any local address, opening it first if need be.
// FUNCTION: STARFLEETOP 0x006ce1e0
int fn_006cdf80_owner::fn_006ce1e0(unsigned short port, bool reuseAddress)
{
	fn_006cdde0_owner lock(&m_08);

	if (!fn_006cdf80())
	{
		int error = fn_006ce030();
		if (error != 0)
			return error;
	}

	if (reuseAddress)
	{
		BOOL reuse = TRUE;
		if (::setsockopt(m_20, SOL_SOCKET, SO_REUSEADDR, (char*)&reuse, sizeof(reuse)) != 0)
			return fn_006cdf60();
	}

	sockaddr address;
	if (m_24 == 1 || m_24 == 0)
	{
		sockaddr_in internet;
		memset(&internet, 0, sizeof(internet));
		internet.sin_family = AF_INET;
		internet.sin_addr.s_addr = ::htonl(INADDR_ANY);
		internet.sin_port = ::htons(port);
		memcpy(&address, &internet, sizeof(internet));
	}
	if (::bind(m_20, &address, sizeof(address)) != 0)
		return fn_006cdf60();
	return 0;
}

// HYPOTHESIS: connects the socket to the address, opening it first if need be.
// FUNCTION: STARFLEETOP 0x006ce330
int fn_006cdf80_owner::fn_006ce330(const fn_006ce330_address& address)
{
	fn_006cdde0_owner lock(&m_08);

	if (m_24 == 0 && m_3d)
		fn_006ce8c0();
	if (m_20 == INVALID_SOCKET)
	{
		int error = fn_006ce030();
		if (error != 0)
			return error;
	}

	m_28 = address;
	m_3d = true;
	if (::connect(m_20, (sockaddr*)((fn_00727a30_owner*)&address)->fn_00727a30(), sizeof(sockaddr)) == SOCKET_ERROR)
		return fn_006cdf60();
	return 0;
}

// HYPOTHESIS: makes the socket listen. 100011 is the answer for a socket that is not open,
// 100014 the one for a datagram socket; their names are unknown.
// FUNCTION: STARFLEETOP 0x006ce420
int fn_006cdf80_owner::fn_006ce420(int backlog)
{
	fn_006cdde0_owner lock(&m_08);

	if (!fn_006cdf80())
		return 100011;
	if (m_24 == 1)
		return 100014;
	if (::listen(m_20, backlog) != 0)
		return fn_006cdf60();
	return 0;
}

// HYPOTHESIS: waits at most timeout milliseconds for a connection to be made or to fail.
// FUNCTION: STARFLEETOP 0x006ce4c0
int fn_006cdf80_owner::fn_006ce4c0(unsigned int timeout)
{
	fn_006cdde0_owner lock(&m_08);

	if (!fn_006cdf80())
		return 100011;
	SOCKET s = m_20;
	lock.fn_unlock();

	fd_set writeSet;
	fd_set exceptSet;
	FD_ZERO(&writeSet);
	FD_ZERO(&exceptSet);
	FD_SET(s, &writeSet);
	FD_SET(s, &exceptSet);

	timeval wait;
	wait.tv_sec = timeout / 1000;
	wait.tv_usec = (timeout % 1000) * 1000;
	int ready = ::select(FD_SETSIZE, 0, &writeSet, &exceptSet, &wait);

	int error = 0;
	int length = sizeof(error);
	::getsockopt(m_20, SOL_SOCKET, SO_ERROR, (char*)&error, &length);
	if (error != 0)
		return error;
	if (FD_ISSET(s, &exceptSet))
	{
		if (error == 0)
			return 100016;
		return error;
	}
	if (ready != 1)
		return 100001;
	return 0;
}

// HYPOTHESIS: waits at most timeout milliseconds until the socket can be written to.
// FUNCTION: STARFLEETOP 0x006ce5f0
void fn_006cdf80_owner::fn_006ce5f0(unsigned int timeout)
{
	if (timeout == 0)
		return;

	fn_006cdde0_owner lock(&m_08);

	if (!fn_006cdf80())
		return;

	timeval wait;
	wait.tv_sec = timeout / 1000;
	wait.tv_usec = (timeout % 1000) * 1000;

	fd_set writeSet;
	FD_ZERO(&writeSet);
	FD_SET(m_20, &writeSet);
	lock.fn_unlock();
	::select(FD_SETSIZE, 0, &writeSet, 0, &wait);
}

// HYPOTHESIS: waits at most timeout milliseconds until the socket has something to read.
// HYPOTHESIS: not exact in one store, as 0x006ce5f0: the original writes the set's count as the
// constant 1. It is exact when fn_006cdf80 returns bool.
// FUNCTION: STARFLEETOP 0x006ce6a0
void fn_006cdf80_owner::fn_006ce6a0(unsigned int timeout)
{
	if (timeout == 0)
		return;

	fn_006cdde0_owner lock(&m_08);

	if (!(char)fn_006cdf80())
		return;

	timeval wait;
	wait.tv_sec = timeout / 1000;
	wait.tv_usec = (timeout % 1000) * 1000;

	fd_set readSet;
	FD_ZERO(&readSet);
	FD_SET(m_20, &readSet);
	lock.fn_unlock();
	::select(FD_SETSIZE, &readSet, 0, 0, &wait);
}

// HYPOTHESIS: sends the data and gives the number of bytes that went out. 100001 is also the
// answer when only a part was sent.
// FUNCTION: STARFLEETOP 0x006ce750
int fn_006cdf80_owner::fn_006ce750(const char* data, int length, int* sent)
{
	fn_006cdde0_owner lock(&m_08);

	if (!fn_006cdf80())
		return 100011;
	int count = ::send(m_20, data, length, 0);
	if (count < 0)
		return fn_006cdf60();
	if (sent != 0)
		*sent = count;
	if (count < length)
		return 100001;
	return 0;
}

// HYPOTHESIS: receives data and gives the number of bytes that came in. 100015 is the answer
// when nothing came because the other side closed, 100001 when the count is not length.
// FUNCTION: STARFLEETOP 0x006ce800
int fn_006cdf80_owner::fn_006ce800(char* data, int length, int* received)
{
	fn_006cdde0_owner lock(&m_08);

	if (!fn_006cdf80())
		return 100011;
	int count = ::recv(m_20, data, length, 0);
	if (count < 0)
		return fn_006cdf60();
	if (count == 0)
		return 100015;
	if (received != 0)
		*received = count;
	if (count != length)
		return 100001;
	return 0;
}
