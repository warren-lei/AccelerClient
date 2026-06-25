#pragma once

#include "base/threading/thread.h"
#include "base/message_loop.h"
#include "ThreadsManager.h"

class  ThreadImpl : public ThreadsManager, public base::Thread {
public:
	// Construct a ThreadImpl with the supplied identifier.  It is an error
	// to construct a ThreadImpl that already exists.
	explicit ThreadImpl(ThreadsManager::ID identifier);

	// Special constructor for the main (UI) thread and unittests. If a
	// |message_loop| is provied, we use a dummy thread here since the main
	// thread already exists.
	ThreadImpl(ThreadsManager::ID identifier,
		MessageLoop* message_loop);
	virtual ~ThreadImpl();

	static void ShutdownThreadPool();

protected:

	// Called just prior to starting the message loop
	virtual void Init();

	// Called to start the message loop
	virtual void Run(MessageLoop* message_loop);

	// Called just after the message loop ends
	virtual void CleanUp();

private:
	// We implement all the functionality of the public ThreadsManager
	// functions, but state is stored in the ThreadImpl to keep
	// the API cleaner. Therefore make ThreadsManager a friend class.
	friend class ThreadsManager;

	// The following are unique function names that makes it possible to tell
	// the thread id from the callstack alone in crash dumps.
	void UIThreadRun(MessageLoop* message_loop);
	void FileThreadRun(MessageLoop* message_loop);
	void IOThreadRun(MessageLoop* message_loop);

	static bool PostTaskHelper(
		ThreadsManager::ID identifier,
		const tracked_objects::Location& from_here,
		const base::Closure& task,
		base::TimeDelta delay,
		bool nestable);

	// Common initialization code for the constructors.
	void Initialize();

	static void FlushThreadPoolHelper();

	// The identifier of this thread.  Only one thread can exist with a given
	// identifier at a given time.
	ID identifier_;

};
