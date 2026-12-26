// Unit:      unsorted/fn_00680270.cpp
// Functions: 0x00680270 to 0x00680650, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: a variable's storage: its kind at +0x28, its value at +0x2c, or at +0x30 for
// kind 7.
struct fn_00680420_value
{
	char	pad_00[ 0x28 ];
	int	field_28;
	int	field_2c;
	int	field_30;
};

// HYPOTHESIS: a 0x30-byte entry, its kind at +0x28; +0x2c keeps what 0x00680270 found for it.
struct fn_00680420_entry
{
	char	pad_00[ 0x28 ];
	int	field_28;
	fn_00680420_value	*field_2c;
};

// HYPOTHESIS: what holds the entries, counted from 1.
struct fn_00680420_table
{
	char	pad_0[ 4 ];
	fn_00680420_entry	*field_4;
};

// HYPOTHESIS: the object that runs a machine's code: the bytes at +8, the table at +0xc, the
// position in the bytes at +0xfe4.
class fn_00680420_owner
{
public:
	fn_00680420_value *fn_00680420( short index );
	int *fn_00680460( short index );
	int fn_00680480();

	char	pad_000[ 8 ];
	unsigned char	*field_008;
	fn_00680420_table	*field_00c;
	char	pad_010[ 0xfe4 - 0x10 ];
	int	field_fe4;
};

fn_00680420_value *fn_00680270( fn_00680420_entry *entry, int kind );

// FUNCTION: STARFLEETOP 0x00680420
fn_00680420_value *fn_00680420_owner::fn_00680420( short index )
{
	fn_00680420_entry *entry = &field_00c->field_4[ index - 1 ];
	if ( !entry->field_2c )
		entry->field_2c = fn_00680270( entry, entry->field_28 );
	return entry->field_2c;
}

// FUNCTION: STARFLEETOP 0x00680460
int *fn_00680420_owner::fn_00680460( short index )
{
	fn_00680420_value *value = fn_00680420( index );
	if ( value->field_28 == 7 )
		return &value->field_30;
	return &value->field_2c;
}

// FUNCTION: STARFLEETOP 0x00680480
int fn_00680420_owner::fn_00680480()
{
	return field_008[ field_fe4++ ];
}
