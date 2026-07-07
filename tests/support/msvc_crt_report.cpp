// The tests and corpus programs verify behaviour with <cassert>. On Windows
// the debug CRT turns a failed assert (or abort) into an interactive dialog
// box, which hangs headless CI runners instead of failing the test. Route
// those reports to stderr and terminate the process instead. This file is
// linked into every test binary when building with MSVC.
#if defined(_MSC_VER)

#include <crtdbg.h>

#include <cstdlib>

namespace {
struct headless_crt_reporting {
    headless_crt_reporting() {
        _set_abort_behavior(0, _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
        _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_FILE);
        _CrtSetReportFile(_CRT_WARN, _CRTDBG_FILE_STDERR);
        _CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_FILE);
        _CrtSetReportFile(_CRT_ERROR, _CRTDBG_FILE_STDERR);
        _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
        _CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDERR);
    }
};

const headless_crt_reporting headless_crt_reporting_instance{};
}

#endif
