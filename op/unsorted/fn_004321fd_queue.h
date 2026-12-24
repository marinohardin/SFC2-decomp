//	fn_004321fd_queue.h: a player's packet queue, an entry of the array at 0x008f5b40.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004321fd_queue_h
#define fn_004321fd_queue_h 1

class tMetaClientMapQueue;

// HYPOTHESIS: the queue of a player: the first packet and one more member.
struct fn_004321fd_queue
{
	tMetaClientMapQueue *	m_0;
	int	m_4;
};

#endif	// fn_004321fd_queue_h
