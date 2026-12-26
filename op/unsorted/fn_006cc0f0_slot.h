// The query slot unsorted/fn_006CC000.cpp and unsorted/fn_006CB000.cpp share; include <winsock.h> first.

#ifndef fn_006cc0f0_slot_h
#define fn_006cc0f0_slot_h 1

struct fn_006cc0f0_server;

// HYPOTHESIS: one query slot per socket: the server it waits on, when it was sent and where to.
struct fn_006cc0f0_slot
{
	SOCKET field_00;
	fn_006cc0f0_server *field_04;
	unsigned long field_08;
	sockaddr_in field_0c;
};

#endif
