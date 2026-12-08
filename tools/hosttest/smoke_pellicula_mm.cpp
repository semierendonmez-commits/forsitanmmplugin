// pellicula's MetaModule kit loading (mmport overlay), run on the host with the
// AsyncThread stub: a kit requested from a GUI thread while audio runs arrives and
// plays; switching kits mid-load ends on the last request; deleting the module
// mid-load is clean. Build with -DMETAMODULE and the mmhost stubs, under ASan.
#include "smoke_harness.hpp"
#include "../src/pellicula.cpp"
#include <chrono>
#include <cstdlib>
#include <thread>

static std::string g_root;

static void writeWav(const std::string& path, float hz, int frames) {
	FILE* f = std::fopen(path.c_str(), "wb");
	auto w32 = [&](uint32_t v) { std::fwrite(&v, 4, 1, f); };
	auto w16 = [&](uint16_t v) { std::fwrite(&v, 2, 1, f); };
	std::fwrite("RIFF", 1, 4, f); w32(36 + frames * 2); std::fwrite("WAVEfmt ", 1, 8, f);
	w32(16); w16(1); w16(1); w32(48000); w32(96000); w16(2); w16(16);
	std::fwrite("data", 1, 4, f); w32(frames * 2);
	for (int i = 0; i < frames; i++) {
		int16_t s = (int16_t) (20000 * std::sin(2 * M_PI * hz * i / 48000.0) * (1.0 - (double) i / frames));
		std::fwrite(&s, 2, 1, f);
	}
	std::fclose(f);
}

static void makeKits() {
	char tmpl[] = "/tmp/pellicula_kits_XXXXXX";
	g_root = mkdtemp(tmpl);
	for (const char* kit : {"alpha", "beta"}) {
		std::string d = g_root + "/" + kit;
		system::createDirectories(d);
		for (int i = 0; i < 12; i++)
			writeWav(d + "/" + std::to_string(10 + i) + ".wav", 110.f * (i + 1), 24000);
	}
	forsitan_sampler::setKitsFolder(g_root, /*persist=*/false);
}

// run audio until `pred` or a timeout; returns frames run
template <typename P>
static long runUntil(Pellicula& m, long& frame, P pred, double seconds) {
	long n = 0;
	while (!pred() && n < (long) (seconds * SR)) {
		m.process(makeArgs(frame++));
		n++;
		if (n % 512 == 0) std::this_thread::sleep_for(std::chrono::microseconds(200));
	}
	return n;
}

static void testLoadAndPlay() {
	Pellicula m;
	long frame = 0;
	std::thread gui([&] { m.loadKit("alpha"); });   // the menu, on another thread
	gui.join();
	runUntil(m, frame, [&] { return m.bank && m.bank->samples.size() == 12; }, 10.0);
	report("pellicula", "kit_loaded_samples", m.bank ? (double) m.bank->samples.size() : -1,
	       m.bank && m.bank->samples.size() == 12);
	// trigger voice 1 and listen
	m.inputs[Pellicula::TRIG_INPUT + 0].channels = 1;
	m.inputs[Pellicula::TRIG_INPUT + 0].setVoltage(10.f);
	Stats s;
	for (int i = 0; i < 4800; i++) {
		m.process(makeArgs(frame++));
		s.add(m.outputs[Pellicula::MIX_OUTPUT].getVoltage());
	}
	report("pellicula", "plays_after_load_rms", s.rms(), s.rms() > 0.1);
}

static void testSwitchMidLoad() {
	Pellicula m;
	long frame = 0;
	m.loadKit("alpha");
	for (int i = 0; i < 64; i++) m.process(makeArgs(frame++));   // alpha starts
	m.loadKit("beta");                                              // superseded mid-load
	runUntil(m, frame, [&] { return m.bank && !m.mmKitJob && m.bank->samples.size() == 12; }, 10.0);
	// a later request always wins: let anything in flight settle, then check
	runUntil(m, frame, [] { return false; }, 0.3);
	report("pellicula", "last_request_wins", m.kitName == "beta" && m.bank && m.bank->samples.size() == 12,
	       m.kitName == "beta" && m.bank && m.bank->samples.size() == 12);
}

static void testDeleteMidLoad() {
	int clean = 0;
	for (int k = 0; k < 40; k++) {
		auto* m = new Pellicula;
		long frame = 0;
		m->loadKit(k % 2 ? "alpha" : "beta");
		for (int i = 0; i < 32 + k * 7; i++) m->process(makeArgs(frame++));   // job queued or running
		delete m;
		clean++;
	}
	std::this_thread::sleep_for(std::chrono::milliseconds(300));   // orphaned jobs finish
	report("pellicula", "delete_mid_load", clean, clean == 40);
}

static void testPatchCarriesFolder() {
	Pellicula a;
	a.kitName = "alpha";
	json_t* j = a.dataToJson();
	std::string saved = json_string_value(json_object_get(j, "kitsFolder"));
	forsitan_sampler::setKitsFolder("", false);
	Pellicula b;
	b.dataFromJson(j);
	json_decref(j);
	report("pellicula", "patch_restores_folder", saved == g_root && forsitan_sampler::getKitsFolder() == g_root,
	       saved == g_root && forsitan_sampler::getKitsFolder() == g_root);
}

static void setup() { makeKits(); }

SMOKE_MAIN(setup, testLoadAndPlay, testSwitchMidLoad, testDeleteMidLoad, testPatchCarriesFolder)
