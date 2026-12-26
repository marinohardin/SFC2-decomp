// Unit:      unsorted/fn_006CF000.cpp
// Functions: 0x006cf0e0 to 0x006cff90, 31 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string.h>
#include <stdlib.h>
#include <winsock2.h>

#define XSTRING_OUT_OF_LINE_GROW	// the original calls the game's copy, 0x00403dae
#include <string>

// MATCH-ONLY: the original calls the game's copy of substr (0x004029e8); without its body here the
// compiler neither expands it nor writes another.
template<> std::string std::string::substr(size_type _P, size_type _M) const;

// MATCH-ONLY: the original holds npos as the constant -1; the compiler folds it once it is defined,
// and selectany lets the copies of other units link beside it.
template<> __declspec(selectany) const std::string::size_type std::string::npos = -1;

// HYPOTHESIS: a value ordered by the six bytes at offset 2; the class is not known.
class fn_006cf780_object
{
public:
	bool fn_006cf780(const fn_006cf780_object &other) const;

	unsigned char	m_00[2];
	unsigned char	m_02[6];
};

#define FN_006CF290_TEXT_MEMBERS
#define FN_006CF2D0_TEXT_MEMBERS
#include "unsorted/fn_006cf2d0_object.h"
#include "unsorted/fn_00403d05_String.h"
// The class is in the header above; empty lines keep the line numbers.















// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006cf770_owner
{
public:
	char fn_006cf770();

	char	pad00[0x10];
	char	m_10;
};

// FUNCTION: STARFLEETOP 0x006cf290
fn_006cf290_object::fn_006cf290_object()
{
	m_00[0] = 0;
	m_00[1] = 0;
	m_00[2] = 0;
	m_00[3] = 0;
	m_10 = 0;
}

// FUNCTION: STARFLEETOP 0x006cf2b0
fn_006cf290_object::fn_006cf290_object(const void *data)
{
	fn_006cf5d0(data);
}

// FUNCTION: STARFLEETOP 0x006cf2f0
fn_006cf290_object::fn_006cf290_object(const std::string &text)
{
	fn_006cf490(text);
}

// The address of this machine, or an empty one when its name is not known.
// HYPOTHESIS: not exact: the original keeps 0 in ebx from the start and has one epilogue, VC6 here
// writes the epilogue three times; the string's count byte is read into cl there, into al here.
// The same with the branches the other way round and with the string as a temporary.
// FUNCTION: STARFLEETOP 0x006cf310
fn_006cf2d0_object fn_006cf2d0_object::FUN_006cf310()
{
	char name[1024];
	if (gethostname(name, sizeof(name)) == 0)
	{
		std::string host(name);
		return fn_006cf2d0_object(host, 0);
	}
	else
		return fn_006cf2d0_object();
}

// Takes the host as a dotted address or a name; false when the name is not known.
// HYPOTHESIS: not exact: the original clears eax before it copies this to esi and stores the first
// zero before it saves edi; VC6 here copies this first.
// FUNCTION: STARFLEETOP 0x006cf410
bool fn_006cf290_object::fn_006cf410(const std::string &text, long value) throw()
{
	memset(m_00, 0, sizeof(m_00));
	sockaddr_in *in = (sockaddr_in *)m_00;
	m_10 = 0;
	unsigned long address = inet_addr(text.c_str());
	if (address == INADDR_NONE)
	{
		hostent *host = gethostbyname(text.c_str());
		if (host == 0)
			return false;
		address = *(unsigned long *)host->h_addr_list[0];
	}
	in->sin_family = AF_INET;
	in->sin_addr.s_addr = address;
	in->sin_port = htons((u_short)value);
	m_10 = 1;
	return true;
}

// Reads a text of the form "host:port".
// HYPOTHESIS: not exact: the original pushes the find's 1 before it copies this to ebx, here after,
// as at 0x006cf2f0; and the strings' count bytes are read into cl there, into al here.
// FUNCTION: STARFLEETOP 0x006cf490
bool fn_006cf290_object::fn_006cf490(const std::string &text)
{
	// HYPOTHESIS: std::string::find( ':' ), whose body is claimed on the stand-in class.
	// MATCH-ONLY: a long holds the character, as in 0x006cf600.
	long mark;
	*(char *)&mark = ':';
	std::string::size_type pos = ((const fn_00403d05_String *)&text)->fn_00403d05((const char *)&mark, 0, 1);
	if (pos == std::string::npos)
	{
		m_10 = 0;
		return false;
	}
	return fn_006cf410(text.substr(0, pos), atoi(text.substr(pos + 1).c_str()));
}

// The six bytes are the port and the address, as they stand in the socket address.
// FUNCTION: STARFLEETOP 0x006cf5a0
void fn_006cf290_object::fn_006cf5a0(const void *data)
{
	memset(m_00, 0, sizeof(m_00));
	sockaddr *address = (sockaddr *)m_00;
	address->sa_family = AF_INET;
	memcpy(address->sa_data, data, 6);
	m_10 = 1;
}

// FUNCTION: STARFLEETOP 0x006cf5d0
void fn_006cf290_object::fn_006cf5d0(const void *data)
{
	memcpy(m_00, data, sizeof(m_00));
	m_10 = 1;
}

// Reads a host whose port may follow a colon; value is the port when none does.
// FUNCTION: STARFLEETOP 0x006cf600
bool fn_006cf290_object::fn_006cf600(const std::string &text, long value)
{
	// MATCH-ONLY: text.find( ':' ); the original keeps the character in the first byte of its stack
	// slot, where VC6 puts a char in the last one.
	long mark;
	*(char *)&mark = ':';
	if (text.find((const char *)&mark, 0, 1) == std::string::npos)
		return fn_006cf410(text, value);
	return fn_006cf490(text);
}

// FUNCTION: STARFLEETOP 0x006cf770
char fn_006cf770_owner::fn_006cf770()
{
	return m_10;
}

// FUNCTION: STARFLEETOP 0x006cf780
bool fn_006cf780_object::fn_006cf780(const fn_006cf780_object &other) const
{
	return memcmp(m_02, other.m_02, sizeof(m_02)) < 0;
}

#define WONAPI__SocketOp_LIBRARY_CONSTRUCTORS	// MATCH-ONLY: see WONAPI__SocketOp.h
#include "unsorted/fn_006cee90_ref.h"
#include "unsorted/fn_006cdde0_owner.h"
#include "unsorted/WONAPI__QueueSocket.h"

// HYPOTHESIS: the socket's critical section is at +0x08, in what the header keeps as the base's
// members.
// FUNCTION: STARFLEETOP 0x006cfaa0
void WONAPI::QueueSocket::fn_006cfaa0( fn_0046de63_object* completion )
{
	fn_006cdde0_owner lock(reinterpret_cast<CRITICAL_SECTION*>(&m08));
	reinterpret_cast<fn_006cee90_ref&>(field_54) = reinterpret_cast<fn_0046de63_Object*>(completion);
}

// FUNCTION: STARFLEETOP 0x006cfb50
void WONAPI::QueueSocket::fn_006cfb50( fn_0046de63_object* completion )
{
	fn_006cdde0_owner lock(reinterpret_cast<CRITICAL_SECTION*>(&m08));
	reinterpret_cast<fn_006cee90_ref&>(field_58) = reinterpret_cast<fn_0046de63_Object*>(completion);
}

// Sets the operation that receives and starts it.
// FUNCTION: STARFLEETOP 0x006cfee0
void WONAPI::QueueSocket::fn_006cfee0( SocketOp* op )
{
	fn_006cdde0_owner lock(reinterpret_cast<CRITICAL_SECTION*>(&m08));
	reinterpret_cast<fn_006cee90_ref&>(field_5c) = reinterpret_cast<fn_0046de63_Object*>(op);
	fn_006cff90();
}
