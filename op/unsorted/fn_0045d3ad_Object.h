//	fn_0045d3ad_Object.h: the class of the game speed object at 0x0090bed8.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0045d3ad_Object_h
#define fn_0045d3ad_Object_h 1

#ifdef FN_0045D3AD_OBJECT_DESTRUCTOR
void fn_005d80e0( void * );
#endif

// HYPOTHESIS: the symbol table gives these member functions no class; only the members used here
// are declared, and their types are read from the accesses.
class fn_0045d3ad_Object {
public:
	fn_0045d3ad_Object();
#ifdef FN_0045D3AD_OBJECT_DESTRUCTOR
	// MATCH-ONLY: only the unit of the global object declares it. It jumps to the empty function
	// at 0x005d80e0, which takes its object in ecx.
	~fn_0045d3ad_Object()
	{
		typedef void (__fastcall *fn_005d80e0_Call)( void * );
		((fn_005d80e0_Call)fn_005d80e0)( this );
	}
#endif
	void fn_0045d34b(float value);
	void fn_0045d3ad();
	void fn_0045d3d9();
	void fn_0045d3fd(float value);
	void fn_0045d432(long index);
	void fn_0045d476(float value);
	void fn_0045d4bb(float value);

	float m00;
	float m04;
	float m08;
	float m0c;
	float m10;
	double m18;
	double m20;
	char m28[8];
	long m30;
	float m34;
	float m38;
	long m3c;
};

// MATCH-ONLY: reads the member at +0x34 for 0x004baf7a and 0x00432316. Read without an inline
// function, the load comes after the compare in the first, and the float is copied through an
// integer register in the second.
inline float fn_0045d3ad_Object_m34(fn_0045d3ad_Object *object)
{
	return object->m34;
}

#endif // fn_0045d3ad_Object_h
