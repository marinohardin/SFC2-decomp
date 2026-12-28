// unsorted/fn_0049674e_object.h

#if !defined( fn_0049674e_object_h )
#define fn_0049674e_object_h

// HYPOTHESIS: a record with a byte at +0x00, a float at +0x04 and two draws of frand;
// m08 is moved away from zero by 0.35.
class fn_0049674e_object
{
public:
	fn_0049674e_object();
	void fn_004967a5();

	unsigned char m00;
	float m04;
	float m08;
	float m0c;
};

#endif // !defined( fn_0049674e_object_h )
