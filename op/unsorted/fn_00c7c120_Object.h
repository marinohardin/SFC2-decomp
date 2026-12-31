#ifndef UNSORTED_FN_00C7C120_OBJECT_H
#define UNSORTED_FN_00C7C120_OBJECT_H

// The frame timer (class and members from the SDK's symbols): the object at 0x00c7c120 is updated
// first each frame through mNewFrame (0x006a0bb0); mGetTick (0x006a0d50) returns a time.
// Size 0x70: the next global, 0x00c7c190, follows the object. The times are microseconds, from
// aClockPart->mGetMicroseconds().
class tFrameTimer {
public:
// MATCH-ONLY: the constructor is seen only by the unit that defines the global, unsorted/fn_006A0000.cpp.
#ifdef tFrameTimer_CONSTRUCTOR
	// HYPOTHESIS: inline; the original's code is only the global's initializer, 0x006a0950.
	tFrameTimer()
	{
		field_00 = 0;
		field_08 = 0.0;
		field_10 = 0.0;
		field_18 = 0.0;
		field_20 = 0;
		field_28 = 0.0;
		field_30 = 0.0;
		field_38 = 20.0f;
		field_3c = 0.05f;
		for ( int i = 0; i < 10; i++ )
			field_40[i] = 0.005f;
		field_68 = 0;
	}
#endif
	// Pauses when the argument is set, else resumes; the calls nest.
	void mPause(unsigned char param_1);    // 0x006a09d0
	void mNewFrame();
	double mGetTick();
	// HYPOTHESIS: an inline reader of field_30; 0x0041b657 stores its result twice the way an
	// inline function's result is stored. The original name is not known.
	double fn_inline_30() const
	{
		return field_30;
	}

	// HYPOTHESIS: the same for field_28, as 0x0048b92a reads it. The original name is not known.
	double fn_inline_28() const
	{
		return field_28;
	}

	long field_00;    // the pause count
	double field_08;    // the time when it was paused, which mGetTick returns while it is
	double field_10;    // the clock at the last update, 0 before the first
	double field_18;    // the running time: the clock without the pauses
	long field_20;    // frames counted
	double field_28;    // the running time at this frame
	double field_30;    // the same in seconds
	float field_38;    // frames per second, 1 / field_3c
	float field_3c;    // the mean of field_40
	float field_40[10];    // a tenth of the last ten frames' seconds
	long field_68;    // the next entry of field_40
};

typedef char tFrameTimer_size_is_0x70[sizeof(tFrameTimer) == 0x70 ? 1 : -1];
typedef char tFrameTimer_field_68_is_0x68[(int)&((tFrameTimer *)0)->field_68 == 0x68 ? 1 : -1];

extern tFrameTimer g_00c7c120;

#endif
