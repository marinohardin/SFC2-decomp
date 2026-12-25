//	fn_00426141_Class.h: the class whose constructor is at 0x00426141, and the types it uses.
// Evidence:  calls (original name and file unknown); tEntityShip keeps one at 0x1bc.

#ifndef fn_00426141_Class_h
#define fn_00426141_Class_h 1

#include "Tiger/tvectormath.h"

class tView3D;

// HYPOTHESIS: the game object handed to the constructor of the class at 0x00426141; only its
// virtual at slot 13 (returns a float) and the int at +0x86c are used here.
class fn_00426141_Game
{
public:
	virtual void vfunction0();
	virtual void vfunction1();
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
	virtual float vfunction13();
	char pad0004[0x30];
	tPoint3 m34;
	char pad0040[0x82c];
	int m86c;
};

// HYPOTHESIS: a 36-byte element of the 17 x 33 grid.
class fn_00426141_Cell
{
public:
	float m00[9];
	fn_00426141_Cell& fn_0042642c(const fn_00426141_Cell& other);
};

// HYPOTHESIS: three floats set together.
class fn_00426141_Color
{
public:
	float r;
	float g;
	float b;
	void Set(float nr, float ng, float nb);
	// MATCH-ONLY: the original copies the three floats as dwords
	fn_00426141_Color& operator=(const tPoint3& p)
	{
		*(int*)&r = *(const int*)&p.x;
		*(int*)&g = *(const int*)&p.y;
		*(int*)&b = *(const int*)&p.z;
		return *this;
	}
};

inline void fn_00426141_Color::Set(float nr, float ng, float nb)
{
	r = nr;
	g = ng;
	b = nb;
}

// HYPOTHESIS: a vertex: position, normal, then four colour bytes at +0x20 (layout from the accesses
// in 0x00426469 only).
#pragma pack(push)
#pragma pack(1)
struct fn_00426469_Vertex
{
	tPoint3 pos;
	tPoint3 normal;
	char pad18[8];
	unsigned char b;
	unsigned char g;
	unsigned char r;
	unsigned char a;
};
#pragma pack(pop)

// HYPOTHESIS: the class whose constructor is at 0x00426141 (name and size unknown).
class fn_00426141_Class
{
public:
	fn_00426141_Class(fn_00426141_Game* game);
	fn_00426141_Cell* fn_0042636b(fn_00426141_Cell* out, int i, int j);
	void fn_0042630b();
	void fn_00426469(int index, tPoint3* p, fn_00426469_Vertex* v);
	void fn_00426563(tView3D* view);
	void fn_00426886(unsigned int mask);

	fn_00426141_Game* m00;
	float m04[6];
	double m20[6];
	fn_00426141_Color m50[6];
	char m98[8];
	float ma0;
	fn_00426141_Color ma4;
	fn_00426141_Cell mb0[17][33];
};

#endif	// fn_00426141_Class_h
