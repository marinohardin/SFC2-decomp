// Unit:      unsorted/fn_0046A000.cpp
// Functions: 0x0046ad61 to 0x0046ad85, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a list owner with its head pointer at +4 and an element count at +8; each node is
// next, previous. The function unlinks and frees the node before the head.
class fn_0046ad61_object
{
public:
	void fn_0046ad61();

	int pad00;
	int* m04;
	int m08;
};

// FUNCTION: STARFLEETOP 0x0046ad61
void fn_0046ad61_object::fn_0046ad61()
{
	int* node = (int*)m04[1];
	*(int*)node[1] = *node;
	*(int*)(*node + 4) = node[1];
	delete node;
	m08--;
}
