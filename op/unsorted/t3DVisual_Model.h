//	t3DVisual_Model.h: t3DVisual_Model and the records it owns.

#ifndef t3DVisual_Model_h
#define t3DVisual_Model_h 1

#include "unsorted/t3DVisual.h"
#include "Tiger/tvectormath.h"
#include "unsorted/tViewer_0042fd3f.h"
#include "unsorted/tNode_0042f467.h"

class tStream_BasicFile;

// HYPOTHESIS: one 0x24-byte entry of the array at +0x158.
struct tEntry_0042f918
{
	// HYPOTHESIS: an empty constructor; 0x004301e9's new[] keeps the count of its elided loop.
	tEntry_0042f918() {}

	unsigned char mFlags;
	char m01[3];
	// HYPOTHESIS: a colour's four bytes; 0x0042f51a sets each to 0xff when a texture loads.
	unsigned char m04;
	unsigned char m05;
	unsigned char m06;
	unsigned char m07;
	char m08[0xc];
	int m14;
	int m18;
	int m1c;
	int m20;
};

// HYPOTHESIS: one 0x10-byte entry of the array at +0x17c: a point and the offset of its
// name in the string block at +0x154.
struct tEntry_0042fa82
{
	tPoint3 mPoint;
	int mName;
};

// HYPOTHESIS: the polymorphic objects owned at +0x160.
class tPart_0042f918
{
public:
	virtual ~tPart_0042f918();
	virtual void vfunction1();
	// HYPOTHESIS: slot 2 takes the object, the entry array at +0x158 and the two values
	// 0x0042fd3f passes on.
	virtual int vfunction2(tViewer_0042fd3f *param_1, tEntry_0042f918 *param_2, float param_3, int param_4);
	// HYPOTHESIS: slot 3 takes the object, the entry array at +0x158 and the three values
	// 0x0042fddb passes on.
	virtual int vfunction3(tViewer_0042fd3f *param_1, tEntry_0042f918 *param_2, float param_3, float param_4, int param_5);
	// HYPOTHESIS: slot 4 takes the object, the entry array at +0x158 and the two values
	// 0x0042fe7e passes on.
	virtual void vfunction4(tViewer_0042fd3f *param_1, tEntry_0042f918 *param_2, int param_3, int param_4);
	// HYPOTHESIS: slot 5 takes the scale 0x0042fbd4 passes on.
	virtual void vfunction5(float scale);
	// HYPOTHESIS: slot 6 returns a value 0x0042fc61 passes on.
	virtual int vfunction6();
	// HYPOTHESIS: slot 7 takes two values and returns a bool, as 0x0042fc73 passes it on.
	virtual bool vfunction7(int param_1, int param_2);
	virtual void vfunction8();
	virtual void vfunction9();
	// HYPOTHESIS: slot 10 takes four values and returns a bool, as 0x0042febe passes it on.
	virtual bool vfunction10(int param_1, int param_2, int param_3, int param_4);
	// HYPOTHESIS: slot 11 takes the one value 0x00430476 passes on.
	virtual void vfunction11(int param_1);
	// HYPOTHESIS: slot 12 returns a value 0x004304ac passes on.
	virtual int vfunction12();
	// HYPOTHESIS: slot 13 returns the float 0x004304ef passes on.
	virtual float vfunction13();
	// HYPOTHESIS: slot 14 returns the float 0x00430505 passes on.
	virtual float vfunction14();
};

class t3DVisual_Model : public t3DVisual
{
public:
	t3DVisual_Model();
	virtual ~t3DVisual_Model();
	virtual int vfunction7(tViewer_0042fd3f *param_1, float param_2, int param_3);
	int vfunction8(tViewer_0042fd3f *param_1, float param_2, float param_3, int param_4);
	void vfunction9(tViewer_0042fd3f *param_1, int param_2, int param_3);
	// Slots +0x24 to +0x48 override t3DVisual's; the later slots are declared non-virtual so far.
	virtual float vfunction10();
	virtual bool vfunction11(tPoint3 *out, const char *name);
	virtual int vfunction12();
	virtual bool vfunction13(tPoint3 *out, const char *name, unsigned int index);
	virtual unsigned int vfunction14(const char *name);
	virtual void vfunction15(float scale);
	virtual float vfunction16();
	virtual int vfunction17(int index);
	virtual void vfunction18();
	virtual int vfunction19();
	int vfunction20();
	int vfunction21();
	bool vfunction22(int param_1, int param_2);
	int vfunction23(float time);
	void fn_0042fea4(unsigned int param_1);
	void fn_0042feb6();
	bool fn_0042febe(int param_1, int param_2, int param_3, int param_4, tEntry_0042f918 **param_5);
	bool fn_0042fef9(const char *name);
	// HYPOTHESIS: chunk readers 0x0042fef9 calls with the chunk size and the stream.
	tPart_0042f918 *fn_0042f121(unsigned long end, tStream_BasicFile *stream, tEntry_0042f918 *entries, char *strings);
	void fn_004301bd(unsigned long size, tStream_BasicFile *stream);
	void fn_004301e9(unsigned long size, tStream_BasicFile *stream);
	void fn_004302e8(unsigned long size, tStream_BasicFile *stream);
	void fn_00430367();
	void vfunction28(int param_1);
	int vfunction29(int param_1);
	float vfunction26();
	float vfunction27();

	int m08;
	t3DVisual_Model *mNext;
	t3DVisual_Model *mPrev;
	// HYPOTHESIS: the name the model was loaded from (0x0042fef9 copies it here).
	char m14[0x118 - 0x14];
	float m118;
	int m11c;
	int m120;
	int m124;
	float m128;
	float m12c[5];
	float m140[5];
	char *m154;
	tEntry_0042f918 *m158;
	int m15c;
	tPart_0042f918 *m160[5];
	int m174;
	float m178;
	tEntry_0042fa82 *m17c;
	int m180;
	tNode_0042f467 *m184;
};

#endif // t3DVisual_Model_h
