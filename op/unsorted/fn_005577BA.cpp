// HYPOTHESIS: element type and container are unnamed in the exe; layout from the bytes.
class fn_005578b0_Element
{
public:
	virtual ~fn_005578b0_Element();
	int m04[8];
};

class fn_005578b0_Vector
{
public:
	void fn_005578b0();
	int m00;
	fn_005578b0_Element* m04;
	fn_005578b0_Element* m08;
	fn_005578b0_Element* m0c;
};

// FUNCTION: STARFLEETOP 0x005578b0
void fn_005578b0_Vector::fn_005578b0()
{
	fn_005578b0_Element* end = m08;
	for (fn_005578b0_Element* p = m04; p != end; p++)
		p->~fn_005578b0_Element();
	operator delete(m04);
	m04 = 0;
	m08 = 0;
	m0c = 0;
}

#include <new>

// HYPOTHESIS: tMetaSpecLoader and its nested tCreateShipParams are declared here only as far as this construct() needs.
class tMetaSpecLoader
{
public:
	class tCreateShipParams
	{
	public:
		tCreateShipParams(int param_1);
	};
};

// HYPOTHESIS: the library allocator's construct() instantiation for tCreateShipParams.
// FUNCTION: STARFLEETOP 0x005578e5
void fn_005578e5(tMetaSpecLoader::tCreateShipParams* _P, int _V)
{
	new ((void*)_P) tMetaSpecLoader::tCreateShipParams(_V);
}
