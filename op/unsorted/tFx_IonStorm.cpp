// HYPOTHESIS: the base tFx_Base has no header, so it is left out here and the padding stands for
// whatever lies before +0x94; member names are offsets.
class tFx_IonStorm
{
public:
	virtual float vfunction14();

	unsigned char m_pad04[0x90];
	float m_94;
};

// FUNCTION: STARFLEETOP 0x004fc7ff
float tFx_IonStorm::vfunction14()
{
	return m_94;
}
