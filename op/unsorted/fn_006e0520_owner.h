//	fn_006e0520_owner.h: shared by fn_006E0000.cpp and fn_006DE000.cpp.
// Evidence:  calls (original name and file unknown)

#pragma once

#include <windows.h>

class fn_006e0520_owner;
namespace WONAPI { class TimeoutOp; }	// in unsorted/fn_006E0000.cpp

// HYPOTHESIS: a smart pointer that holds a reference on a fn_006e0520_owner.
class fn_006e0700_ref
{
public:
	fn_006e0700_ref& operator=(fn_006e0520_owner* object);
	// A TimeoutOp is built on WONAPI::AsyncOp, whose constructor it calls.
	fn_006e0700_ref& operator=(WONAPI::TimeoutOp* object);

	fn_006e0520_owner* mPtr;
};

// HYPOTHESIS: the owner is an interlocked reference-counted object (count at +4)
// that guards its state with the critical section at +8; the rest is unknown.
class fn_006e0520_owner
{
public:
	virtual ~fn_006e0520_owner();
	virtual void fn_vfunction1();
	virtual void fn_vfunction2();
	void fn_006e04e0(int a1);
	void fn_006e0500(DWORD a1);
	void fn_006e0520();
	void fn_006e0530(int);
	void fn_006e05d0();
	void fn_006e0700();
	bool fn_006dae50(int a1);
	fn_006e0520_owner* fn_addref();
	void fn_release();
	int fn_006e07f0(int, int);
	int fn_006e0900(int a1);
	DWORD fn_006e0920();
	int body_006e08f0(int a1);

	LONG mRefCount;
	CRITICAL_SECTION mSection;
	void* m20;
	DWORD m24;
	DWORD m28;
	int m2c;
	int m30;
	bool m34;
	fn_006e0700_ref m38;
};
