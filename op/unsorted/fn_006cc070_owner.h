// The record unsorted/fn_006CC000.cpp and unsorted/fn_006CB000.cpp share.

#ifndef fn_006cc070_owner_h
#define fn_006cc070_owner_h 1

struct fn_006c1510_pool;
struct fn_006cc0f0_slot;
struct fn_006cc0f0_server;
struct fn_006bf5f0_table;
struct fn_006cc070_owner;
typedef void (*fn_006cc0f0_callback)(fn_006cc070_owner *owner, int what, unsigned long param, fn_006cc0f0_server *server, int percent);

// HYPOTHESIS: the owner keeps a pool of created items at +0x04 and passes its +0x94 to each new one;
// fn_006cc0f0 uses the pool as a list of servers queried through the slots at +0x08.
struct fn_006cc070_owner
{
	unsigned long field_00;
	fn_006c1510_pool *field_04;
	fn_006cc0f0_slot *field_08;
	char field_0c[0x20];				// HYPOTHESIS: three texts, one block of 0x20 each
	char field_2c[0x20];
	char field_4c[0x20];
	int field_6c;
	int field_70;
	int field_74;
	fn_006cc0f0_callback field_78;
	unsigned long field_7c;
	const char *field_80;
	unsigned char pad_84[0x88 - 0x84];
	unsigned int field_88;				// HYPOTHESIS: the broadcast socket
	unsigned long field_8c;				// HYPOTHESIS: the tick count when the broadcast was sent
	int field_90;						// HYPOTHESIS: the kind of list asked for
	fn_006bf5f0_table *field_94;
	int field_98;
	int field_9c;
};

#endif
