#ifndef FN_006BBDA0_CALLBACK_H
#define FN_006BBDA0_CALLBACK_H

// HYPOTHESIS: the request's callback and its parameter are copied as one record: in every branch
// both words are read before the test, and they share the stack slots of the search record.
struct fn_006bbda0_callback
{
	void *function;
	void *param;
};

#endif
