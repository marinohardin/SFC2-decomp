//	tSafeArray_tClassTrackingInfo.h: the destructor of tSafeArray<tClassTrackingInfo>, for the two
//	units that expand it (unsorted/fn_00436000.cpp and unsorted/tAudioPriorityManagerPart.cpp).
//	Include it after Tiger/taudiopriority.h.

#ifndef tSafeArray_tClassTrackingInfo_h
#define tSafeArray_tClassTrackingInfo_h 1

// HYPOTHESIS: the generic destructor is defined only inside op/Tiger/tAudioFile.cpp, so the game's
// instance is written as a specialisation of the same body. The original tail-jumps to an
// out-of-line copy of mDeleteAll placed after this function.
// FUNCTION: STARFLEETOP 0x004363b3
// FUNCTION: STARFLEETOP 0x004363a8
template <> inline
tSafeArray<tClassTrackingInfo>::~tSafeArray()
{
	mDeleteAll();
}

#endif	// tSafeArray_tClassTrackingInfo_h
