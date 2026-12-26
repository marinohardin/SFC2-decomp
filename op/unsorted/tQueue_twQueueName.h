//	tQueue_twQueueName.h: the destructor of the request queue names' tQueue, as the game's units
//	have it. Tiger/twfsys.cpp is built from the library's side and keeps the template's.

#ifndef tQueue_twQueueName_h
#define tQueue_twQueueName_h 1

#include "unsorted/tList_00436293.h"
#include "unsorted/tQueue.h"

class twQueueName;

// HYPOTHESIS: tQueue<twQueueName>::pop is the function claimed as tList_00436293::FUN_00436293,
// so the destructor is specialised here to call it under that name.
// FUNCTION: STARFLEETOP 0x00435c4c
template<>
inline tQueue<twQueueName>::~tQueue()
{
	while (f_04)
		((tList_00436293 *)this)->FUN_00436293();
}

#endif	// tQueue_twQueueName_h
