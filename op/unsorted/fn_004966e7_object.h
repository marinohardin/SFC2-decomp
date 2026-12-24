// unsorted/fn_004966e7_object.h

#if !defined( fn_004966e7_object_h )
#define fn_004966e7_object_h

// HYPOTHESIS: a record initialised from two draws of frand; 0x0049670b keeps the
// fractional part of m00 + m04 * (0x0092f61c - 0x0091a22c) in m08 (a phase).
class fn_004966e7_object
{
public:
	fn_004966e7_object();
	void fn_0049670b();

	float m00;
	float m04;
	float m08;
};

#endif // !defined( fn_004966e7_object_h )
