#include "startup/base_startup.h"

#include "base/at_exit.h"
#include "base/lazy_instance.h"
#include "base/atomicops.h"
#include "base/atomic_ref_count.h"
#include "base/synchronization/lock.h"
#include "threading/base_thread_runner.h"

static base::subtle::Atomic32 g_start_up_cnt = 0;

static base::LazyInstance<base::AtExitManager>::Leaky 
	g_exit_manager = LAZY_INSTANCE_INITIALIZER;

namespace base {

// static
int32 StartUpMain::StartupChromeLib() {
	base::AtomicRefCountInc(&g_start_up_cnt);
	g_exit_manager.Get();
	return g_start_up_cnt;
}

// static
void StartUpMain::ShutdownChromeLib() {
	if (!base::AtomicRefCountDec(&g_start_up_cnt)) {
		base::ChromeThreadRunner::ShutDownAllThreads();
		g_exit_manager.Get().~AtExitManager();
	}
}

} // namespace base