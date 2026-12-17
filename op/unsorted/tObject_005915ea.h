//	tObject_005915ea.h: the objects of the table at 0x008e1090, shared with the unit of 0x005915ea.

#if !defined( tObject_005915ea_h )
#define tObject_005915ea_h

class tAIData;

// HYPOTHESIS: the objects in the table at 0x008e1090 (likely entities): 0x005915ea returns
// their AI data, 0x00410239 hands them a new one.
class tObject_005915ea
{
public:
	tAIData *fn_005915ea();
	void fn_00410239(tAIData *pData);
};

#endif // tObject_005915ea_h
