//	tUIStage.h: tUIStage and its base, tMainStage.
// Evidence:  RTTI (tUIStage), vtables, calls

#ifndef tUIStage_h
#define tUIStage_h 1

class fn_004d3ef7_object;
class tVisObject;

// HYPOTHESIS: tMainStage's layout is not recovered; only its constructor (0x004d3b9f) and
// polymorphism are known from the derived constructor.
// HYPOTHESIS: 0x006749a0 and 0x00673a20 are called on the tUIStage object by 0x004d3e75; that
// they belong to this base and not to a further one is not known.
class tMainStage
{
public:
	tMainStage();
	virtual void vfunction0();
	void fn_006749a0( long arg1 );
	void fn_00673a20();
};

// HYPOTHESIS: tUIStage's members up to 0x53c are not recovered. The global at 0x0092e4a0 is
// one (its initializer calls the constructor 0x004d3b74); the methods' names are not recovered.
class tUIStage : public tMainStage
{
public:
	tUIStage();
	virtual void vfunction0();
	long fn_004d482a( long arg1, long arg2, long arg3, long arg4 );
	fn_004d3ef7_object* fn_004d3ef7( long arg1 );
	fn_004d3ef7_object* fn_004d4a02( long arg1, long arg2, long arg3, long arg4 );
	fn_004d3ef7_object* fn_004d42e6( long arg1, long arg2, long arg3, long arg4 );
	fn_004d3ef7_object* fn_004d40b1( long arg1, long arg2, long arg3, long arg4, long arg5, long arg6 );
	fn_004d3ef7_object* fn_004d4728( long arg1, long arg2 );
	long fn_004d4877( long arg1, long arg2 );
	void fn_004d48e1( long arg1, long arg2, long arg3 );
	void fn_004d4a9e( long arg1 );
	void fn_004d3f45( long arg1, long arg2, long arg3 );
	void fn_004d459c( long arg1 );
	void fn_004d45e6( long arg1 );
	void fn_004d4630( long arg1 );
	tVisObject* fn_004d4687( long arg1 );
	void fn_004d46e3( long arg1 );
	void fn_004d4712( long arg1 );
	void fn_004d4996( long arg1, long arg2, long arg3 );
	void fn_004d449a( long arg1, long arg2 );
	// HYPOTHESIS: the class of 0x004d3e75 is not in the symbol table; it takes `this`, and the
	// 10-byte 0x004d3e88 right after it fits a tail call to it on the global tUIStage.
	void fn_004d3e75();
	char pad_04[0x53c - 4];
	long m53c;
};

#endif	// tUIStage_h
