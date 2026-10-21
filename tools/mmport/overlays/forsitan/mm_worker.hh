#pragma once
//
// mm_worker.hh - imber_worker::startDetached for the 4ms MetaModule.
//
// Upstream starts every background render (sylla, imber, olim, spira, vates)
// through one function, imber_worker::startDetached(fn), which spawns a
// detached pthread. The MetaModule runs bare metal: there is no pthread, only
// MetaModule::AsyncThread, which belongs to a module and is scheduled behind
// the audio thread.
//
// The MetaModule build gives each module that renders in the background a
// Pump member (one line added by the port), and its call to startDetached is
// pointed at that pump. The pump keeps the job in a fixed, global, lock-free
// slot table and runs it on the pump's own AsyncThread.
//
// ── Why the job's lifetime is so carefully owned ─────────────────────────────
//
// This toolchain is "Thread model: single": libstdc++ is built without
// gthreads, so std::shared_ptr's reference count is a plain load, add, store,
// with no atomic instruction and no barrier. Every upstream job captures a
// shared_ptr to its state, and the module holds another. If the worker
// destroyed the lambda (dropping its reference) while the audio thread ran
// `job.reset()` on the other core, both could read a count of 2 and both write
// 1: the job, and whatever it holds (a whole sample for sylla, up to 58 MB for
// olim), would never be freed, or worse.
//
// So the reference count is only ever touched by one thread at a time:
//
//   - The lambda is copied in startDetached, on the owning module's audio
//     thread, the same thread that owns the module's own shared_ptr.
//   - The worker only RUNS the lambda. The bodies use `j->...` and never copy
//     or drop a shared_ptr (checked for sylla, olim and spira).
//   - When the run is over the slot becomes Done. The owning module destroys
//     the lambda itself, at the top of its next process() call (reap), on its
//     audio thread again.
//   - If the module is deleted, ~Pump runs after the module's own members are
//     gone (the pump is its first member, so it is destroyed last). The slot's
//     lambda then holds the last reference, so whichever single thread drops
//     it is the only one touching the count: ~Pump drops Ready and Done slots,
//     and marks a Running one Orphaned so the worker drops it when it ends.
//
// The slot table is multi-producer, multi-consumer: the MetaModule has two
// cores and may run modules on both, and several AsyncThread runners exist.
// Each slot is claimed with a compare-exchange on its own state, so no lock is
// needed and nothing blocks the audio thread. Nothing here allocates.

#include <atomic>
#include <cstddef>
#include <new>
#include <type_traits>
#include <utility>

#include "threads/async_thread.hh"

namespace imber_worker {

namespace detail {

// Largest capture list upstream uses is sylla's: a shared_ptr, three ints,
// a Tuning struct, a float and a uint64 (about 64 bytes). The static_assert in
// Pump::startDetached catches anything bigger at compile time.
inline constexpr std::size_t kJobBytes = 256;
inline constexpr int kSlots = 16;

enum SlotState : int {
	Empty,     // free
	Writing,   // a producer is constructing the job
	Ready,     // queued, waiting for a worker
	Running,   // a worker is running it
	Done,      // ran; the owner destroys it on its own audio thread
	Orphaned,  // still running, but its owner is gone: the worker destroys it
};

struct Slot {
	std::atomic<int> state{Empty};
	std::atomic<const void*> owner{nullptr};
	void (*run)(void*) = nullptr;
	void (*destroy)(void*) = nullptr;
	alignas(std::max_align_t) unsigned char storage[kJobBytes];
};

// Namespace scope, not a function-local static: the SDK builds with
// -fno-threadsafe-statics, and the MetaModule has two cores, so a local static
// could be initialised twice. This one is zero-initialised (.bss) when the
// plugin loads, before any module exists.
inline Slot g_slots[kSlots]{};

template <typename Fn>
void runThunk(void* p) {
	(*static_cast<Fn*>(p))();
}

template <typename Fn>
void destroyThunk(void* p) {
	static_cast<Fn*>(p)->~Fn();
}

inline void release(Slot& s) {
	s.destroy(s.storage);
	s.owner.store(nullptr, std::memory_order_relaxed);
	s.state.store(Empty, std::memory_order_release);
}

// Worker side: takes one queued job, runs it, hands it back. Never destroys a
// job whose owner is alive (see the header comment).
inline void runOne() {
	for (auto& s : g_slots) {
		int expected = Ready;
		if (!s.state.compare_exchange_strong(expected, Running,
		                                     std::memory_order_acquire))
			continue;
		try {
			s.run(s.storage);
		}
		catch (...) {
			// Upstream's jobs do not throw. If one ever does, the slot must
			// not stay Running forever, and the exception must not escape
			// into the firmware's runner.
		}
		expected = Running;
		if (!s.state.compare_exchange_strong(expected, Done,
		                                     std::memory_order_acq_rel)) {
			// The owner was deleted while this ran: nobody else holds a
			// reference any more, so this thread is the only one to drop it.
			std::atomic_thread_fence(std::memory_order_acquire);
			release(s);
		}
		return;
	}
}

} // namespace detail

// No pump, no worker: tells the caller the job could not be started, which
// every upstream call site already handles. Only reachable from code the port
// did not wire to a Pump.
template <typename Fn>
inline bool startDetached(const Fn&) {
	return false;
}

// One per module that renders in the background.
struct Pump {
	explicit Pump(CoreProcessor* module)
	    : thread(module, [] { detail::runOne(); }) {
		// The AsyncThread constructor only registers the callback; nothing
		// runs until start(). An earlier sylla port shipped with the GEN light
		// stuck on because of exactly that.
		thread.start();
	}
	Pump(const Pump&) = delete;
	Pump& operator=(const Pump&) = delete;

	// Called from the owning module's process(), on its audio thread. Copies
	// the job into a free slot; never allocates or blocks. Returns false if
	// every slot is busy, as upstream does when a thread cannot be started.
	template <typename Fn>
	bool startDetached(const Fn& fn) {
		using F = typename std::decay<Fn>::type;
		static_assert(sizeof(F) <= detail::kJobBytes,
		              "job capture list is larger than a worker slot; raise kJobBytes");
		static_assert(alignof(F) <= alignof(std::max_align_t),
		              "job capture list is over-aligned for a worker slot");
		reap();
		for (auto& s : detail::g_slots) {
			int expected = detail::Empty;
			if (!s.state.compare_exchange_strong(expected, detail::Writing,
			                                     std::memory_order_acquire))
				continue;
			::new (static_cast<void*>(s.storage)) F(fn);
			s.run = &detail::runThunk<F>;
			s.destroy = &detail::destroyThunk<F>;
			s.owner.store(this, std::memory_order_relaxed);
			s.state.store(detail::Ready, std::memory_order_release);
			return true;
		}
		return false;
	}

	// Called at the top of the owning module's process(): destroys this
	// module's finished jobs on its own audio thread. A scan of 16 atomics.
	void reap() {
		for (auto& s : detail::g_slots) {
			if (s.state.load(std::memory_order_acquire) != detail::Done)
				continue;
			if (s.owner.load(std::memory_order_relaxed) != this)
				continue;
			detail::release(s);
		}
	}

	~Pump() {
		// The module's own members (including its shared_ptr to any job) are
		// already destroyed, so each slot of ours holds its job's last
		// reference. Drop what has not run or has finished; leave a running
		// job to the worker by marking it Orphaned.
		for (auto& s : detail::g_slots) {
			if (s.owner.load(std::memory_order_acquire) != this)
				continue;
			for (;;) {
				int st = s.state.load(std::memory_order_acquire);
				if (st == detail::Ready) {
					// claim it so no worker starts it, then drop it
					if (s.state.compare_exchange_strong(st, detail::Writing,
					                                    std::memory_order_acquire)) {
						detail::release(s);
						break;
					}
				}
				else if (st == detail::Done) {
					detail::release(s);
					break;
				}
				else if (st == detail::Running) {
					if (s.state.compare_exchange_strong(st, detail::Orphaned,
					                                    std::memory_order_acq_rel))
						break;
				}
				else {
					break;   // Empty, Writing (not ours), or already Orphaned
				}
			}
		}
	}

	MetaModule::AsyncThread thread;
};

} // namespace imber_worker
