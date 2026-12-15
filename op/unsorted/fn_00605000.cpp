// Unit:      unsorted/fn_00605000.cpp
// Functions: 0x0060504a to 0x0060504a, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: an STL vector of 4-byte elements (the first pointer at +0x04, as the library lays it
// out); the owner and the element type are unknown.
struct fn_0060504a_elem
{
	char	m00[0x4];
};

struct fn_0060504a_vector
{
	char	m00;
	fn_0060504a_elem	*_First;
	fn_0060504a_elem	*_Last;
	fn_0060504a_elem	*_End;

	// HYPOTHESIS: insert(_P, _M, _X).
	void fn_005de471(fn_0060504a_elem *_P, unsigned int _M, const fn_0060504a_elem &_X);
	fn_0060504a_elem *fn_0060504a(fn_0060504a_elem *_P, const fn_0060504a_elem &_X);
};

// HYPOTHESIS: the STL vector's insert(_P, _X).
// FUNCTION: STARFLEETOP 0x0060504a
fn_0060504a_elem *fn_0060504a_vector::fn_0060504a(fn_0060504a_elem *_P, const fn_0060504a_elem &_X)
{
	fn_0060504a_elem *_F = _First;
	fn_005de471(_P, 1, _X);
	return (_First + (_P - _F));
}
