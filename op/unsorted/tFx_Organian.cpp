// HYPOTHESIS: the base tFx_Base has no header, so it is left out here.
class tFx_Organian
{
public:
	virtual float vfunction14();
};

// HYPOTHESIS: a float global at this address, not a literal.
extern float g_007aa800;

// FUNCTION: STARFLEETOP 0x004ffb3b
float tFx_Organian::vfunction14()
{
	return g_007aa800;
}
