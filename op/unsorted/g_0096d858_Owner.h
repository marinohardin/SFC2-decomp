// The matrix object that four AI weapon officer units define, each its own.

#ifndef UNSORTED_G_0096D858_OWNER_H
#define UNSORTED_G_0096D858_OWNER_H

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a stand-in class. The bytes show a tMatrix that starts as identity and an empty
// destructor registered for exit; the original class and its name are not known.
class g_0096d858_Owner
{
public:
	~g_0096d858_Owner() {}

	tMatrix fMatrix;
};

#endif
