// Unit:      unsorted/fn_0045E000.cpp
// Functions: 0x0045e01d to 0x0045e38f, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>

// HYPOTHESIS: the 4-byte element held in blocks of 1024; its type is not known.
struct fn_0045e01d_value;

// HYPOTHESIS: a queue laid out like the one whose map 0x005f7dea grows; the owner is not known.
class fn_0045e01d_object
{
public:
	void fn_0045e01d( unsigned int count ); // HYPOTHESIS: grows the block map
	// HYPOTHESIS: reports a length error (the analysis names it for length_error)
	void fn_0045e12d();

	char field_00[0x04];
	fn_0045e01d_value** field_04; // HYPOTHESIS: the map of blocks
	unsigned int field_08; // HYPOTHESIS: the map size
	unsigned int field_0c; // HYPOTHESIS: the index of the first value
};

// MATCH-ONLY: the library's uninitialized copy and fill, which the original inlined.
inline fn_0045e01d_value** fn_0045e01d_copy( fn_0045e01d_value** first, fn_0045e01d_value** last, fn_0045e01d_value** dest )
{
	for ( ; first != last; ++dest, ++first ) {
		*dest = *first;
	}
	return dest;
}

// MATCH-ONLY: as fn_0045e01d_copy.
inline void fn_0045e01d_fill( fn_0045e01d_value** dest, unsigned int n, fn_0045e01d_value* value )
{
	for ( ; 0 < n; --n, ++dest ) {
		*dest = value;
	}
}

// FUNCTION: STARFLEETOP 0x0045e01d
void fn_0045e01d_object::fn_0045e01d( unsigned int count )
{
	if ( 0xfffff - field_08 < count ) {
		fn_0045e12d();
	}
	unsigned int inc = field_08 / 2;
	if ( inc < 8 ) {
		inc = 8;
	}
	if ( count < inc && field_08 <= 0xfffff - inc ) {
		count = inc;
	}
	unsigned int boff = field_0c / 1024;
	int bytes = ( field_08 + count ) * sizeof( fn_0045e01d_value* );
	if ( bytes < 0 ) {
		bytes = 0;
	}
	fn_0045e01d_value** newmap = (fn_0045e01d_value**) operator new( bytes );
	fn_0045e01d_value** p = fn_0045e01d_copy( field_04 + boff, field_04 + field_08, newmap + boff );
	if ( boff <= count ) {
		p = fn_0045e01d_copy( field_04, field_04 + boff, p );
		fn_0045e01d_fill( p, count - boff, 0 );
		fn_0045e01d_fill( newmap, boff, 0 );
	} else {
		fn_0045e01d_copy( field_04, field_04 + count, p );
		p = fn_0045e01d_copy( field_04 + count, field_04 + boff, newmap );
		fn_0045e01d_fill( p, count, 0 );
	}
	operator delete( field_04 );
	field_04 = newmap;
	field_08 += count;
}
