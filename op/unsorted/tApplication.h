//	tApplication.h: tApplication, and the settings object at 0x008cc580.
// Evidence:  class (original file unknown)

#ifndef tApplication_h
#define tApplication_h 1

// HYPOTHESIS: the application object; tApp3dBase::vfunction11 and tSfcApp3d::vfunction21 take
// it as their argument. fn_0069a880 sets the display size (width, height).
class tApplication {
public:
	virtual ~tApplication();
	// HYPOTHESIS: takes a one-byte out flag that it clears; the type is a guess from the store width.
	void vfunction5(char *param_1);
	int vfunction7();
	int vfunction8();
	// HYPOTHESIS: one unused four-byte argument (ret 4); its type is unknown.
	bool vfunction19(int);
	// HYPOTHESIS: a vtable slot that answers true.
	bool fn_004350bb();
	// HYPOTHESIS: answers false; the body is shared by other vftables.
	bool fn_0046c44f();
	// 0x00637810: answers true; the body is shared by several vftables.
	bool fn_00637810();

	unsigned char fn_0069a880(int width, int height);
	// HYPOTHESIS: sets the window title; tMyApp::vfunction2 passes "Starfleet Command".
	unsigned char fn_0069a9a0(const char *);
	// HYPOTHESIS: answers false; a vftable slot with one unused argument.
	bool fn_0069a9e0(int);
	// HYPOTHESIS: answers false; a vftable slot with four unused four-byte arguments.
	bool fn_0069a9f0(int, int, int, int);
	int fn_0069a940();
	int fn_0069a970();
	int fn_0069aa00();
#ifndef TAPPLICATION_WITHOUT_FN_0069FDD0	// MATCH-ONLY: the declaration changes the load order in 0x004752a9; its unit leaves it out
	// HYPOTHESIS: answers 1; the body is shared by other vftables.
	int fn_0069fdd0();
#endif
	int fn_006fe8a0();
	void fn_0069a9ad(void *);
};

#ifdef tApplication_INLINE_DESTRUCTOR
// MATCH-ONLY: ~tMyApp (0x0040c37a) has this empty destructor expanded in it; only its unit and
// unsorted/tApplication.cpp, which emits the copy, set the switch. Every other unit calls that copy.
// FUNCTION: STARFLEETOP 0x0040c30f
// FUNCTION: STARFLEETOP 0x0040c2ed
inline tApplication::~tApplication()
{
}
#endif

// HYPOTHESIS: the settings object at 0x008cc580. +0x04 opens the named settings file, +0x08
// shuts the object down, +0x10 reads a named integer setting (section, key, default), +0x14
// stores one (section, key, value) and +0x20 reads a named string setting (section, key,
// default, buffer, size). It is kept here, beside the application that reads it, until it has a
// header of its own.
class fn_008cc580_Settings {
public:
	virtual void vfunction1();
	virtual void vfunction2(const char *);    // +0x04
	virtual void vfunction3();    // +0x08
	virtual void vfunction4();
	virtual int vfunction5(const char *, const char *, int);    // +0x10
	virtual void vfunction6(const char *, const char *, int);    // +0x14
	// HYPOTHESIS: reads a named setting (section, key, default) like +0x10.
	virtual int vfunction7(const char *, const char *, int);    // +0x18
	virtual void vfunction8();
	// HYPOTHESIS: returns the setting's length; tSFCPlayer and 0x00523198 size a buffer by it.
	virtual int vfunction9(const char *, const char *, const char *, char *, int);    // +0x20
	// HYPOTHESIS: stores a named string setting (section, key, value) like +0x14.
	virtual void vfunction10(const char *, const char *, const char *);    // +0x24
};

extern fn_008cc580_Settings *g_p008cc580;

#endif	// tApplication_h
