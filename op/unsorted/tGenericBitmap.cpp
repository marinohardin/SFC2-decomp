// Unit:      unsorted/tGenericBitmap.cpp
// Functions: 0x006877b0 to 0x006877b0, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: fn_006877d0 is tGenericBitmap's destructor; the class is declared nowhere else.
class tGenericBitmap
{
public:
	void fn_006877d0();
	tGenericBitmap *scalar_deleting_destructor( unsigned char flags );
};

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x006877b0
tGenericBitmap *tGenericBitmap::scalar_deleting_destructor( unsigned char flags )
{
	fn_006877d0();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
