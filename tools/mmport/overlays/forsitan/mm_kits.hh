#pragma once
// mmport: small pieces pellicula and vates need on the MetaModule.
//
// The toolchain's C++ library is built single-threaded, so std::mutex locks
// nothing there, while the menu (GUI thread), the patch loader and the audio
// thread all touch the shared kits-folder setting. SpinMutex is a real lock
// for those few string copies; the audio thread only ever uses try_lock.
//
// Request is a one-slot mailbox from the GUI side to the audio thread: the
// menu posts a kit name, process() takes it and starts the load there, so
// every shared_ptr of a load job is created and dropped on the audio thread
// (the library's reference counts are not atomic either).

#include <atomic>
#include <string>

namespace forsitan_mm {

struct SpinMutex {
	std::atomic_flag f = ATOMIC_FLAG_INIT;
	void lock() {
		while (f.test_and_set(std::memory_order_acquire))
			;
	}
	bool try_lock() { return !f.test_and_set(std::memory_order_acquire); }
	void unlock() { f.clear(std::memory_order_release); }
};

class Request {
public:
	// GUI side.
	void post(const std::string& s) {
		lock.lock();
		value = s;
		lock.unlock();
		pending.store(true, std::memory_order_release);
	}
	// Audio thread: never waits; swaps the string out, so nothing is allocated.
	bool take(std::string& out) {
		if (!pending.load(std::memory_order_acquire) || !lock.try_lock())
			return false;
		out.swap(value);
		pending.store(false, std::memory_order_relaxed);
		lock.unlock();
		return true;
	}

private:
	SpinMutex lock;
	std::string value;
	std::atomic<bool> pending{false};
};

} // namespace forsitan_mm
