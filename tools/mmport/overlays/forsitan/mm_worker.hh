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
// So the MetaModule build splits the job in two:
//
//   startDetached(fn)  - called from process() on the audio thread. It does
//                        not start anything; it moves fn into a slot of a
//                        fixed, global, lock-free queue and returns true. It
//                        never touches the heap.
//
//   Pump               - one per module that renders in the background, a
//                        single member line added by the port. It owns an
//                        AsyncThread that takes one job from the queue each
//                        time it runs and runs it to completion.
//
// Any module's pump may run any module's job. That is safe because every
// upstream call site captures its job by shared_ptr and by value, never
// `this`, so a job does not depend on which module runs it or whether the
// module that queued it still exists.
//
// The queue is multi-producer, multi-consumer: the MetaModule has two cores
// and may run modules on both, and more than one AsyncThread runner exists.
// Each slot is claimed with a compare-exchange on its own state, so no lock
// is needed and nothing blocks the audio thread.
//
// If every slot is busy startDetached returns false, exactly as upstream does
// when pthread_create fails, and each call site already handles that.

#include <atomic>
#include <cstddef>
#include <new>
#include <type_traits>
#include <utility>

#include "threads/async_thread.hh"

namespace imber_worker {

namespace detail {

// Largest capture list upstream uses is sylla's: a shared_ptr, three ints,
// a Tuning struct, a float and a uint64. 256 bytes leaves ample room; the
// static_assert in startDetached catches anything bigger at compile time.
inline constexpr std::size_t kJobBytes = 256;
inline constexpr int kSlots = 16;

enum SlotState : int { Empty = 0, Writing = 1, Ready = 2, Running = 3 };

struct Slot {
	std::atomic<int> state{Empty};
	void (*run)(void*) = nullptr;
	void (*destroy)(void*) = nullptr;
	alignas(std::max_align_t) unsigned char storage[kJobBytes];
};

// Namespace scope, not a function-local static: the SDK builds with
// -fno-threadsafe-statics, and the MetaModule has two cores, so a local static
// could be initialised twice by two modules reaching it at once. This one is
// set up when the plugin loads, before any module exists.
inline Slot g_slots[kSlots]{};

inline Slot* slots() {
	return g_slots;
}

template <typename Fn>
void runThunk(void* p) {
	(*static_cast<Fn*>(p))();
}

template <typename Fn>
void destroyThunk(void* p) {
	static_cast<Fn*>(p)->~Fn();
}

// Takes one ready job, runs it, frees the slot. Returns true if it ran one.
inline bool runOne() {
	Slot* s = slots();
	for (int i = 0; i < kSlots; i++) {
		int expected = Ready;
		if (!s[i].state.compare_exchange_strong(expected, Running,
		                                        std::memory_order_acquire))
			continue;
		s[i].run(s[i].storage);
		s[i].destroy(s[i].storage);
		s[i].state.store(Empty, std::memory_order_release);
		return true;
	}
	return false;
}

} // namespace detail

template <typename Fn>
inline bool startDetached(const Fn& fn) {
	using F = typename std::decay<Fn>::type;
	static_assert(sizeof(F) <= detail::kJobBytes,
	              "job capture list is larger than a worker slot; raise kJobBytes");
	static_assert(alignof(F) <= alignof(std::max_align_t),
	              "job capture list is over-aligned for a worker slot");

	detail::Slot* s = detail::slots();
	for (int i = 0; i < detail::kSlots; i++) {
		int expected = detail::Empty;
		if (!s[i].state.compare_exchange_strong(expected, detail::Writing,
		                                        std::memory_order_acquire))
			continue;
		::new (static_cast<void*>(s[i].storage)) F(fn);
		s[i].run = &detail::runThunk<F>;
		s[i].destroy = &detail::destroyThunk<F>;
		s[i].state.store(detail::Ready, std::memory_order_release);
		return true;
	}
	return false;   // every slot busy: the caller's fallback path takes over
}

// One per module that renders in the background. The AsyncThread constructor
// only registers the callback; it does not run until start(), which is easy
// to forget (an earlier sylla port shipped with the GEN light stuck on
// because of exactly that), so the pump starts itself.
struct Pump {
	explicit Pump(CoreProcessor* module)
	    : thread(module, [] { detail::runOne(); }) {
		thread.start();
	}
	Pump(const Pump&) = delete;
	Pump& operator=(const Pump&) = delete;

	MetaModule::AsyncThread thread;
};

} // namespace imber_worker
