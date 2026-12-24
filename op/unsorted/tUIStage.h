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
	// HYPOTHESIS: these only hold their places. The names count from one, as the analysis does, so
	// vfunctionN is at offset 4 * (N - 1) and there is no vfunction1. 0x004d3c62 shows the calls
	// to 30, 42 and 44, and the one argument of 44. Return types and other parameters are not known.
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4();
	virtual void vfunction5();
	virtual void vfunction6();
	virtual void vfunction7();
	virtual void vfunction8();
	virtual void vfunction9();
	virtual void vfunction10();
	virtual void vfunction11();
	virtual void vfunction12();
	virtual void vfunction13();
	virtual void vfunction14();
	virtual void vfunction15();
	virtual void vfunction16();
	virtual void vfunction17();
	virtual void vfunction18();
	virtual void vfunction19();
	virtual void vfunction20();
	virtual void vfunction21();
	virtual void vfunction22();
	virtual void vfunction23();
	virtual void vfunction24();
	virtual void vfunction25();
	virtual void vfunction26();
	virtual void vfunction27();
	virtual void vfunction28();
	virtual void vfunction29();
	virtual void vfunction30();
	virtual void vfunction31();
	virtual void vfunction32();
	virtual void vfunction33();
	virtual void vfunction34();
	virtual void vfunction35();
	virtual void vfunction36();
	virtual void vfunction37();
	virtual void vfunction38();
	virtual void vfunction39();
	virtual void vfunction40();
	virtual void vfunction41();
	virtual void vfunction42();
	virtual void vfunction43();
	virtual void vfunction44( long arg1 );
	virtual void vfunction45();
	virtual void vfunction46();
	virtual void vfunction47();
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
	// MATCH-ONLY: the scalar deleting destructor, written out as a member.
	tUIStage* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: the destructor, by the name the table gives it (0x004d3d50).
	void fn_004d3d50();
	// HYPOTHESIS: 0x004d3ef7 passes it the result of 0x004d4687 and returns with its result in
	// place; the symbol table has no signature for it.
	fn_004d3ef7_object* fn_004d3f0f( tVisObject* arg1 );
	// HYPOTHESIS: 0x004d459c, 0x004d45e6 and 0x004d4630 pass them the result of 0x004d4687; the
	// symbol table has no signature for them.
	void fn_004d45b4( tVisObject* arg1 );
	void fn_004d45fe( tVisObject* arg1 );
	void fn_004d4648( tVisObject* arg1 );
};

#endif	// tUIStage_h
