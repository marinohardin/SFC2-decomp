// HYPOTHESIS: the base class and the earlier virtual slots are not declared yet;
// the return type and the type of the global at 0x0083cbb8 are guesses.
class tEntityControlShip_Creator
{
public:
	virtual char* vfunction3();
};

extern char g_0083cbb8[];

// FUNCTION: STARFLEETOP 0x004234ad
char* tEntityControlShip_Creator::vfunction3()
{
	return g_0083cbb8;
}
