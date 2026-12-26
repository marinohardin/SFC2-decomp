// Unit:      unsorted/fn_006BF000.cpp
// Functions: 0x006bf490 to 0x006bfe60, 26 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>

// FUNCTION: STARFLEETOP 0x006bf550
void fn_006bf550(int milliseconds)
{
	Sleep(milliseconds);
}

// FUNCTION: STARFLEETOP 0x006bf560
void fn_006bf560()
{
	WSADATA data;
	WSAStartup(MAKEWORD(1, 1), &data);
}

// HYPOTHESIS: the caller's blocking flag is inverted for FIONBIO.
// FUNCTION: STARFLEETOP 0x006bf590
int fn_006bf590(SOCKET socket, unsigned long blocking)
{
	blocking = !blocking;
	return ioctlsocket(socket, FIONBIO, &blocking) == 0;
}

struct fn_006bf5f0_table;
fn_006bf5f0_table *fn_006bf5f0(int size, int buckets, int count, int (*hash)(const void *, int), int (*compare)(const void *, const void *), void (*release)(void *));

// FUNCTION: STARFLEETOP 0x006bf5c0
fn_006bf5f0_table *fn_006bf5c0(int size, int buckets, int (*hash)(const void *, int), int (*compare)(const void *, const void *), void (*release)(void *))
{
	return fn_006bf5f0(size, buckets, 4, hash, compare, release);
}
