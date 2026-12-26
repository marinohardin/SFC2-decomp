// Unit:      unsorted/fn_006C2000.cpp
// Functions: 0x006c20e0 to 0x006c2fe0, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string.h>

extern char g_00c7cbc0[8];

// FUNCTION: STARFLEETOP 0x006c20e0
void fn_006c20e0(char *buffer, int length)
{
	char *key = g_00c7cbc0;
	for (int i = 0; i < length; i++) {
		buffer[i] ^= *key++;
		if (!*key)
			key = g_00c7cbc0;
	}
}

#include <winsock.h>

// FUNCTION: STARFLEETOP 0x006c2120
int fn_006c2120(char *host, unsigned short port, struct sockaddr_in *saddr, struct hostent **hp)
{
	struct hostent *entry;
	memset(saddr, 0, sizeof(*saddr));
	saddr->sin_family = AF_INET;
	saddr->sin_port = htons(port);
	if (!host)
		saddr->sin_addr.s_addr = INADDR_ANY;
	else
		saddr->sin_addr.s_addr = inet_addr(host);
	if (saddr->sin_addr.s_addr == INADDR_NONE && strcmp(host, "255.255.255.255")) {
		entry = gethostbyname(host);
		if (!entry)
			return 0;
		saddr->sin_addr = *(in_addr *)entry->h_addr;
	}
	else
		entry = (hostent *)saddr;
	if (hp)
		*hp = entry;
	return 1;
}

// HYPOTHESIS: unlinks a node (+4 next, +8 previous) from a list whose head word sits at +4;
// a null node means the head. Returns the node.
// FUNCTION: STARFLEETOP 0x006c21d0
int *fn_006c21d0(int *node, int *list)
{
	if (node == 0 && (node = (int *)list[1]) == 0)
		return 0;
	((int *)node[2])[1] = node[1];
	if (node[1] != 0)
		((int *)node[1])[2] = node[2];
	return node;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
int fn_006c25e0(int, int);

// FUNCTION: STARFLEETOP 0x006c2840
int fn_006c2840(int a1)
{
	return fn_006c25e0(a1, 0);
}

// HYPOTHESIS: frees the block the first member points to.
// FUNCTION: STARFLEETOP 0x006c2b60
void fn_006c2b60(char **block)
{
	delete *block;
}

void fn_006c2d50(int *object);
void fn_006c2f60(int *object);

// HYPOTHESIS: the second word is a state; 2 means there is nothing left to do.
// FUNCTION: STARFLEETOP 0x006c2d30
void fn_006c2d30(int *object)
{
	if (object[1] != 2)
	{
		fn_006c2d50(object);
		fn_006c2f60(object);
	}
}

// HYPOTHESIS: the two words are a character buffer and its length; removes count characters
// from the front.
// FUNCTION: STARFLEETOP 0x006c2dd0
void fn_006c2dd0(int *buffer, int count)
{
	buffer[1] -= count;
	memmove((char *)buffer[0], (char *)buffer[0] + count, buffer[1]);
	((char *)buffer[0])[buffer[1]] = 0;
}
