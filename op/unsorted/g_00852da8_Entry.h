//	g_00852da8_Entry.h: the table of the panels' controls that 0x004b4482 makes and 0x004b422c
//	unmakes; unsorted/fn_004B3000.cpp defines it.
// Evidence:  calls (original name and file unknown)

#ifndef g_00852da8_Entry_h
#define g_00852da8_Entry_h 1

// HYPOTHESIS: a 0x14-byte entry: a control, the template it is made from (null ends the list) and
// up to three controls made under it from the same template.
struct g_00852da8_Entry
{
	const char	*name;
	const char	*form;
	const char	*child1;
	const char	*child2;
	const char	*child3;
};
extern g_00852da8_Entry g_00852da8[45];

#endif	// g_00852da8_Entry_h
