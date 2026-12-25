// Unit:      unsorted/fn_006C7000.cpp
// Functions: 0x006c7260 to 0x006c7260, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <string.h>

extern "C" unsigned long __stdcall GetTickCount(void);

// Unit-local stand-ins; the names are not known.
struct fn_006c7260_node
{
	int field_00;
	unsigned long field_04;
	char *field_08;
	char *field_0c;
	char field_10[0x14];
	fn_006c7260_node *field_24;
};

struct fn_006c7260_key
{
	int field_00;
	char *field_04;
	char *field_08;
};

struct fn_006c7260_list
{
	char field_00[0x384];
	fn_006c7260_node *field_384;
};

// FUNCTION: STARFLEETOP 0x006c7260
fn_006c7260_node *fn_006c7260( fn_006c7260_list *list, int count, fn_006c7260_key *keys )
{
	for( fn_006c7260_node *node = list->field_384; node; node = node->field_24 )
	{
		for( int i = 0; i < count; i++ )
		{
			if( node->field_00 != keys[i].field_00 )
				continue;
			char *first = keys[i].field_04;
			char *second = keys[i].field_08;
			if( ( ( !first && !node->field_08 ) || ( first && node->field_08 && !stricmp( first, node->field_08 ) ) )
				&& ( ( !second && !node->field_0c ) || ( second && node->field_0c && !stricmp( second, node->field_0c ) ) ) )
			{
				node->field_04 = GetTickCount() + 30000;
				return node;
			}
		}
	}
	return 0;
}
