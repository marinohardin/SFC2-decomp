//	fn_004b2fe6_Binding.h: the table of key bindings that 0x004b2fe6 writes to the bindings file
//	and 0x004b3055 reads back from it.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004b2fe6_Binding_h
#define fn_004b2fe6_Binding_h 1

// HYPOTHESIS: a table of three longs per entry, ended by a negative first long: a binding id,
// the INI key it is written under, and a third long that neither function reads.
struct fn_004b2fe6_Binding
{
	long id;
	const char *key;
	long field_08;
};
extern fn_004b2fe6_Binding g_008524d8[];

#endif	// fn_004b2fe6_Binding_h
