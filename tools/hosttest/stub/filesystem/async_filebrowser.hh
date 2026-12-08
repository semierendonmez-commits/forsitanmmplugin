#pragma once
// Host stub of the SDK's async file browser: the test sets the kits folder directly.
#include <osdialog.h>
#include <functional>
inline void async_osdialog_file(osdialog_file_action, const char*, const char*, osdialog_filters*,
                                std::function<void(char*)>&& f) { f(nullptr); }
