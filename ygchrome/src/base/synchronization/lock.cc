// Copyright (c) 2011 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// This file is used for debugging assertion support.  The Lock class
// is functionally a wrapper around the LockImpl class, so the only
// real intelligence in the class is in the debugging logic.

#if !defined(NDEBUG)

#include "base/synchronization/lock.h"
//#include "base/logging.h"

namespace base {

Lock::Lock() : lock_() {
  owned_by_thread_ = false;
  owning_thread_id_ = static_cast<PlatformThreadId>(0);
}

Lock::~Lock() {}

void Lock::Acquire() {
	lock_.Lock();
	CheckUnheldAndMark();
}

void Lock::Release() {
	CheckHeldAndUnmark();
	lock_.Unlock();
}

bool Lock::Try() {
	bool rv = lock_.Try();
	if (rv) {
		CheckUnheldAndMark();
	}
	return rv;
}

void Lock::AssertAcquired() const {
  //DCHECK(owned_by_thread_);
  //DCHECK_EQ(owning_thread_id_, PlatformThread::CurrentId());
}

void Lock::CheckHeldAndUnmark() {
  //DCHECK(owned_by_thread_);
  //DCHECK_EQ(owning_thread_id_, PlatformThread::CurrentId());
  owned_by_thread_ = false;
  owning_thread_id_ = static_cast<PlatformThreadId>(0);
}

void Lock::CheckUnheldAndMark() {
  //DCHECK(!owned_by_thread_);
  owned_by_thread_ = true;
  owning_thread_id_ = PlatformThread::CurrentId();
}

}  // namespace base

#else

#include "base/synchronization/lock.h"

namespace base
{
	Lock::Lock() : lock_() {}
	Lock::~Lock() {}
	void Lock::Acquire() { lock_.Lock(); }
	void Lock::Release() { lock_.Unlock(); }

	bool Lock::Try() { return lock_.Try(); }
	void Lock::AssertAcquired() const {}
}

#endif  // NDEBUG
