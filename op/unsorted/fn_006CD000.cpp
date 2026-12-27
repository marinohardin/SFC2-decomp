// Unit:      unsorted/fn_006CD000.cpp
// Functions: 0x006cd070 to 0x006cdfe0, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <winsock2.h>
#include <stdio.h>
#include <string.h>
#include <list>

// HYPOTHESIS: the digit of a base-64 value, 0 for a value out of range.
// FUNCTION: STARFLEETOP 0x006cd070
char fn_006cd070(unsigned char value)
{
	if (value < 26) {
		return value + 'A';
	}
	if (value < 52) {
		return value + 'a' - 26;
	}
	if (value < 62) {
		return value + '0' - 52;
	}
	if (value == 62) {
		return '+';
	}
	if (value == 63) {
		return '/';
	}
	return 0;
}

void fn_006cd210(char* first, char* second);

// HYPOTHESIS: encrypts the data in place with a stream cipher keyed by the first argument.
// FUNCTION: STARFLEETOP 0x006cd0a0
void fn_006cd0a0(unsigned char *key, int keyLength, unsigned char *data, int length)
{
	unsigned char state[256];
	unsigned char x;
	unsigned char y;
	unsigned char index;
	short i;

	for (i = 0; i < 256; i++)
		state[i] = (unsigned char)i;
	x = 0;
	y = 0;
	for (i = 0; i < 256; i++)
	{
		y = (key[x] + state[i] + y) % 256;
		x = (x + 1) % keyLength;
		fn_006cd210((char *)&state[i], (char *)&state[y]);
	}
	x = 0;
	y = 0;
	for (i = 0; i < length; i++)
	{
		x = (x + data[i] + 1) % 256;
		y = (state[x] + y) % 256;
		fn_006cd210((char *)&state[x], (char *)&state[y]);
		index = (state[x] + state[y]) % 256;
		data[i] ^= state[index];
	}
}

// HYPOTHESIS: the parameter types; only the byte accesses are known.
// FUNCTION: STARFLEETOP 0x006cd210
void fn_006cd210(char* first, char* second)
{
	char temp = *first;
	*first = *second;
	*second = temp;
}

// HYPOTHESIS: four callbacks that fill a text buffer, and the value passed back to them;
// the member types are taken from the calls alone.
struct fn_006cd630_owner
{
	char	pad00[0xc8];
	void	(*m_c8)(char* buffer, int size, void* data);
	void	(*m_cc)(char* buffer, int size, void* data);
	void	(*m_d0)(char* buffer, int size, void* data);
	void	(*m_d4)(char* buffer, int size, void* data);
	char	pad_d8[0xec - 0xd8];
	void*	m_ec;
};

// HYPOTHESIS: the types of the second and third parameters: an address and the reply's text.
void fn_006cd6a0(fn_006cd630_owner* owner, void* a2, void* a3, char* buffer);

#include "unsorted/fn_006ccb20_record.h"

void fn_006ccfc0(unsigned char *data, int length, char *text);
void fn_006cd630(fn_006cd630_owner* owner, void* a2, void* a3);
void fn_006cd7e0(fn_006cd630_owner* owner, void* a2, void* a3);
void fn_006cd850(fn_006cd630_owner* owner, void* a2, void* a3);
void fn_006cd8c0(fn_006cd630_owner* owner, void* a2, void* a3);
void fn_006cd930(fn_006cd630_owner* owner, void* a2, void* a3, char* text);

char *fn_006cd490(char *text, char *key);
void fn_006cd590(fn_006ccb20_record *record, sockaddr_in *to, char *buffer);
// HYPOTHESIS: the parameter types; the call passes the text built so far and the value of the
// last key.
void fn_006cd990(fn_006ccb20_record *record, sockaddr_in *to, char *buffer, char *value);

// HYPOTHESIS: the names of the eight queries, and a ninth entry the loop does not reach.
extern char *g_00888724[9];
extern int g_00c7eb68;
extern char g_00c7eb6c[2][256];

// HYPOTHESIS: answers a datagram: each query name found in it adds its part of the reply.
// fn_006cd630_owner is the same record with its four callbacks typed.
// FUNCTION: STARFLEETOP 0x006cd230
void fn_006cd230(fn_006ccb20_record *record, char *buffer, sockaddr_in *from)
{
	char reply[1400] = "";
	char value[256] = "";
	char *found;
	int i;

	record->field_dc++;
	record->field_e0 = 0;
	if (record->field_e8 > 0)
		record->field_e8 = 0;
	for (i = 1; i <= 8; i++)
	{
		found = fn_006cd490(buffer, g_00888724[i - 1]);
		if (found == 0)
			continue;
		switch (i - 1)
		{
		case 0:
			fn_006cd630((fn_006cd630_owner *)record, from, reply);
			break;
		case 1:
			fn_006cd7e0((fn_006cd630_owner *)record, from, reply);
			break;
		case 2:
			fn_006cd850((fn_006cd630_owner *)record, from, reply);
			break;
		case 3:
			fn_006cd8c0((fn_006cd630_owner *)record, from, reply);
			break;
		case 4:
			fn_006cd630((fn_006cd630_owner *)record, from, reply);
			fn_006cd7e0((fn_006cd630_owner *)record, from, reply);
			fn_006cd850((fn_006cd630_owner *)record, from, reply);
			fn_006cd8c0((fn_006cd630_owner *)record, from, reply);
			break;
		case 5:
			fn_006cd630((fn_006cd630_owner *)record, from, reply);
			fn_006cd590(record, from, reply);
			fn_006cd7e0((fn_006cd630_owner *)record, from, reply);
			fn_006cd590(record, from, reply);
			fn_006cd850((fn_006cd630_owner *)record, from, reply);
			fn_006cd590(record, from, reply);
			fn_006cd8c0((fn_006cd630_owner *)record, from, reply);
			break;
		case 6:
			fn_006cd930((fn_006cd630_owner *)record, from, reply, found);
			break;
		case 7:
			strcpy(value, found);
			break;
		}
	}
	fn_006cd990(record, from, reply, value);
}

// HYPOTHESIS: the value that follows a key in a backslash-separated text, 0 when the key is
// missing. Two static buffers take turns, so two results can be used at once.
// FUNCTION: STARFLEETOP 0x006cd490
char *fn_006cd490(char *text, char *key)
{
	char name[256] = "\\";
	char *from;
	char *to;

	g_00c7eb68 ^= 1;
	strcat(name, key);
	strcat(name, "\\");
	from = strstr(text, name);
	if (from == 0)
		return 0;
	from += strlen(name);
	to = g_00c7eb6c[g_00c7eb68];
	while (*from && *from != '\\')
		*to++ = *from++;
	*to = 0;
	return g_00c7eb6c[g_00c7eb68];
}

// HYPOTHESIS: the original calls sendto through its import thunk, not the import pointer, so
// it saw a prototype without dllimport.
extern "C" int WINAPI sendto(SOCKET s, const char *buf, int len, int flags, const struct sockaddr *to, int tolen);

// HYPOTHESIS: sends the text built so far with its query number, and empties it.
// FUNCTION: STARFLEETOP 0x006cd590
void fn_006cd590(fn_006ccb20_record *record, sockaddr_in *to, char *buffer)
{
	char id[80];

	if (strlen(buffer) == 0)
		return;
	sprintf(id, "\\queryid\\%d.%d", record->field_dc, ++record->field_e0);
	strcat(buffer, id);
	sendto(record->field_00, buffer, strlen(buffer), 0, (sockaddr *)to, sizeof(sockaddr_in));
	buffer[0] = 0;
}

// FUNCTION: STARFLEETOP 0x006cd630
void fn_006cd630(fn_006cd630_owner* owner, void* a2, void* a3)
{
	char buffer[1400] = "";
	owner->m_c8(buffer, sizeof(buffer), owner->m_ec);
	fn_006cd6a0(owner, a2, a3, buffer);
}

// HYPOTHESIS: adds a text to the reply. When the two do not fit in one packet, the reply is sent
// first; a text too long for any packet is split in front of its last key that fits.
// FUNCTION: STARFLEETOP 0x006cd6a0
void fn_006cd6a0(fn_006cd630_owner* owner, void* a2, void* a3, char* buffer)
{
	char *at;
	char *lastKey;
	int count = 0;

	if (strlen((char *)a3) + strlen(buffer) < 1350)
	{
		strcat((char *)a3, buffer);
		return;
	}
	if (strlen(buffer) > 1350)
	{
		lastKey = at = buffer;
		for (; at - buffer < 1350; at++)
		{
			if (*at == '\\')
			{
				if (count % 2 == 0)
					lastKey = at;
				count++;
			}
		}
		if (lastKey == buffer)
			return;
		*lastKey = 0;
		fn_006cd6a0(owner, a2, a3, buffer);
		*lastKey = '\\';
		fn_006cd6a0(owner, a2, a3, lastKey);
	}
	else
	{
		fn_006cd590((fn_006ccb20_record *)owner, (sockaddr_in *)a2, (char *)a3);
		strcpy((char *)a3, buffer);
	}
}

// FUNCTION: STARFLEETOP 0x006cd7e0
void fn_006cd7e0(fn_006cd630_owner* owner, void* a2, void* a3)
{
	char buffer[1400] = "";
	owner->m_cc(buffer, sizeof(buffer), owner->m_ec);
	fn_006cd6a0(owner, a2, a3, buffer);
}

// FUNCTION: STARFLEETOP 0x006cd850
void fn_006cd850(fn_006cd630_owner* owner, void* a2, void* a3)
{
	char buffer[1400] = "";
	owner->m_d0(buffer, sizeof(buffer), owner->m_ec);
	fn_006cd6a0(owner, a2, a3, buffer);
}

// FUNCTION: STARFLEETOP 0x006cd8c0
void fn_006cd8c0(fn_006cd630_owner* owner, void* a2, void* a3)
{
	char buffer[1400] = "";
	owner->m_d4(buffer, sizeof(buffer), owner->m_ec);
	fn_006cd6a0(owner, a2, a3, buffer);
}

// HYPOTHESIS: sends the text back behind an echo key, when it fits.
// FUNCTION: STARFLEETOP 0x006cd930
void fn_006cd930(fn_006cd630_owner* owner, void* a2, void* a3, char* text)
{
	if (strlen(text) <= 1350) {
		char buffer[1400];
		sprintf(buffer, "\\echo\\%s", text);
		fn_006cd6a0(owner, a2, a3, buffer);
	}
}

// HYPOTHESIS: ends the reply: the answer to a challenge, when one came, then the final key.
// HYPOTHESIS: not exact: when there is no challenge the original loads buffer into esi before to
// into edi; this build loads the same two registers in the other order.
// FUNCTION: STARFLEETOP 0x006cd990
void fn_006cd990(fn_006ccb20_record *record, sockaddr_in *to, char *buffer, char *value)
{
	int length;
	char data[128];
	char encoded[200];
	char text[256];

	if (*value != 0)
	{
		if ((length = strlen(value)) > 128)
			return;
		strcpy(data, value);
		fn_006cd0a0((unsigned char *)record->field_48, strlen(record->field_48), (unsigned char *)data, length);
		fn_006ccfc0((unsigned char *)data, length, encoded);
		// MATCH-ONLY: the cast hides the "..." of sprintf. Before a variadic call the compiler pops
		// the arguments of the calls above at once; the original pops them later, as fn_006cb740 does.
		((int (*)(char *, const char *, const char *))sprintf)(text, "\\validate\\%s", encoded);
		fn_006cd6a0((fn_006cd630_owner *)record, to, buffer, text);
	}
	sprintf(text, "\\final\\");
	fn_006cd6a0((fn_006cd630_owner *)record, to, buffer, text);
	fn_006cd590(record, to, buffer);
}

// HYPOTHESIS: the original calls GetTickCount through its import thunk, not the import
// pointer, so it saw a prototype without dllimport.
extern "C" DWORD WINAPI GetTickCount(void);

extern sockaddr_in g_00c7ed70;

// HYPOTHESIS: sends the heartbeat to the master server and records when.
// FUNCTION: STARFLEETOP 0x006cdaa0
void fn_006cdaa0(fn_006ccb20_record *record, int param_2)
{
	char buffer[256];

	sprintf(buffer, "\\heartbeat\\%d\\gamename\\%s", record->field_e4, record->field_08);
	if (param_2 != 0)
		strcat(buffer, "\\statechanged\\");
	sendto(record->field_04, buffer, strlen(buffer), 0, (sockaddr *)&g_00c7ed70, sizeof(sockaddr_in));
	record->field_d8 = GetTickCount();
}

#include "unsorted/fn_006cdd20_owner.h"









// FUNCTION: STARFLEETOP 0x006cdd20
void fn_006cdd20_owner::fn_006cdd20(char a1)
{
	m_3c = a1;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006cdd30_owner
{
public:
	char fn_006cdd30();

	char	pad00[0x3c];
	char	m_3c;
};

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
int fn_006cdf80_owner::fn_006cdf80()
{
	return m_20 != INVALID_SOCKET;
}

// HYPOTHESIS: the requested Winsock version is 1.1; the original ends in a jump to
// fn_006cdf60 where this build calls it and returns.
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
// compiled in this file: the original gives the lock's stack room to other locals, which this
// compiler does only when it has seen the body of fn_006cdf60.

// HYPOTHESIS: opens a socket of the object's kind and makes it non-blocking.
// MATCH-ONLY: the first call is fn_vfunction1(), written as a read of slot 1 so that ecx is not
// loaded. In the original ecx still holds this there, since 0x006cdf80 writes only eax and edx;
// this compiler loads it again for the plain call, however 0x006cdf80 is declared.
// FUNCTION: STARFLEETOP 0x006ce030
int fn_006cdf80_owner::fn_006ce030()
{
	fn_006cdde0_owner lock(&m_08);

	if ((char)fn_006cdf80())
		(*reinterpret_cast<void (***)()>(this))[1]();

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
// MATCH-ONLY: the union calls fn_006ce030 without loading ecx. In the original ecx still holds this
// there, since fn_006cdf80 leaves it alone; this compiler loads it again for the plain call.
// HYPOTHESIS: not exact: the same instructions, but the original keeps this in edi, the results in
// ebx and the lock's count in ebp; here they are in ebp, edi and ebx, as this has one use fewer.
// FUNCTION: STARFLEETOP 0x006ce1e0
int fn_006cdf80_owner::fn_006ce1e0(unsigned short port, bool reuseAddress)
{
	fn_006cdde0_owner lock(&m_08);

	if (!(char)fn_006cdf80())
	{
		union
		{
			int (fn_006cdf80_owner::*member)();
			int (*function)();
		} open;
		open.member = &fn_006cdf80_owner::fn_006ce030;
		int error = open.function();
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

	if (!(char)fn_006cdf80())
		return 100011;
	if (m_24 == 1)
		return 100014;
	if (::listen(m_20, backlog) != 0)
		return fn_006cdf60();
	return 0;
}

// HYPOTHESIS: waits at most timeout milliseconds for a connection to be made or to fail.
// HYPOTHESIS: not exact: the original takes timeout / 1000 and timeout % 1000 from one div; this
// compiler multiplies for the quotient and divides for the rest, however the two are written.
// FUNCTION: STARFLEETOP 0x006ce4c0
int fn_006cdf80_owner::fn_006ce4c0(unsigned int timeout)
{
	fn_006cdde0_owner lock(&m_08);

	if (!(char)fn_006cdf80())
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
// HYPOTHESIS: not exact: one div gives the quotient and the rest in the original, as in 0x006ce4c0
// (and 0x006ce6a0, the same wait for reading). About 60 ways to write the pair were compiled
// (locals, references, inline helpers, a variable or late constant divisor, signed, 64-bit, ldiv,
// a loop): this compiler never takes both from one div, not even for a divisor it does not know.
// The longer code makes the first jump a near one, which moves all that follows: hence the score.
// FUNCTION: STARFLEETOP 0x006ce5f0
void fn_006cdf80_owner::fn_006ce5f0(unsigned int timeout)
{
	if (timeout == 0)
		return;

	fn_006cdde0_owner lock(&m_08);

	if (!(char)fn_006cdf80())
		return;

	fd_set writeSet;
	FD_ZERO(&writeSet);
	FD_SET(m_20, &writeSet);

	timeval wait;
	wait.tv_sec = timeout / 1000;
	wait.tv_usec = (timeout % 1000) * 1000;
	lock.fn_unlock();
	::select(FD_SETSIZE, 0, &writeSet, 0, &wait);
}

// HYPOTHESIS: sends the data and gives the number of bytes that went out. 100001 is also the
// answer when only a part was sent.
// FUNCTION: STARFLEETOP 0x006ce750
int fn_006cdf80_owner::fn_006ce750(const char* data, int length, int* sent)
{
	fn_006cdde0_owner lock(&m_08);

	if (!(char)fn_006cdf80())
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

	if (!(char)fn_006cdf80())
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
