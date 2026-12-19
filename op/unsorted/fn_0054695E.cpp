// Unit:      unsorted/fn_0054695E.cpp
// Functions: 0x0054695e to 0x00546986, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the class is unknown; its two words at +0xc and +0x10 form a sort key (0x0054695e
// orders by them, 0x00546986 compares them).
class fn_0054695e_owner
{
public:
	bool fn_0054695e( const fn_0054695e_owner* other ) const;
	int fn_00546986( const fn_0054695e_owner* other ) const;

	int field_0;
	int field_4;
	int field_8;
	int field_c;
	unsigned int field_10;
};

// FUNCTION: STARFLEETOP 0x0054695e
bool fn_0054695e_owner::fn_0054695e( const fn_0054695e_owner* other ) const
{
	if( field_c == other->field_c )
	{
		return field_10 < other->field_10;
	}
	return field_c < other->field_c;
}

// FUNCTION: STARFLEETOP 0x00546986
int fn_0054695e_owner::fn_00546986( const fn_0054695e_owner* other ) const
{
	if( field_c == other->field_c && field_10 == other->field_10 )
	{
		return 1;
	}
	return 0;
}
