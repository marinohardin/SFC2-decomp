// Unit:      unsorted/fn_006B9000.cpp
// Functions: 0x006b9290 to 0x006b9f20, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: only the destructor (0x006b9b40) and its deleting form are known.
class fn_006b9b20_object
{
public:
	void fn_006b9b40();
	fn_006b9b20_object* fn_006b9b20( unsigned int flags );
};

// MATCH-ONLY: stands in for the compiler-generated scalar deleting destructor.
// FUNCTION: STARFLEETOP 0x006b9b20
fn_006b9b20_object* fn_006b9b20_object::fn_006b9b20( unsigned int flags )
{
	fn_006b9b40();
	if ( flags & 1 )
		operator delete( this );
	return this;
}
