#pragma once
// Host stub of the MetaModule SDK's AsyncThread, as documented (docs/async-threads.md):
// the action runs repeatedly on another core and each run completes; stop() only
// prevents the next run. Used to run mmport's MetaModule code paths under ASan.
#include <rack.hpp>
#include <atomic>
#include <chrono>
#include <functional>
#include <memory>
#include <thread>
using CoreProcessor = rack::engine::Module;
namespace MetaModule {
class AsyncThread {
	struct State {
		std::function<void()> action;
		std::atomic<bool> enabled{false}, quit{false};
	};
	std::shared_ptr<State> st = std::make_shared<State>();
public:
	template <typename M, typename F> AsyncThread(M*, F&& a) { st->action = std::forward<F>(a); }
	void start() {
		if (st->enabled.exchange(true)) return;
		std::thread([s = st]() {
			while (!s->quit) {
				if (s->enabled) s->action();
				std::this_thread::sleep_for(std::chrono::microseconds(500));
			}
		}).detach();
	}
	void stop() { st->enabled = false; }
	~AsyncThread() { st->enabled = false; st->quit = true; }
};
} // namespace MetaModule
