#include "Kmscon.hpp"

#include <atomic>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <thread>
#include <unistd.h>

using namespace Plus;

static std::atomic<bool> g_released = false;

static void              writeToTerminal(const char* seq) {
    // The controlling terminal is kmscon's pty, whatever stdout and stderr were sent to. open/write/close are
    // async-signal-safe.
    const int FD = open("/dev/tty", O_WRONLY | O_NOCTTY | O_CLOEXEC);
    if (FD < 0)
        return;
    [[maybe_unused]] auto w = write(FD, seq, strlen(seq));
    close(FD);
}

bool Kmscon::underKmscon() {
    const char* type = getenv("TERM_SESSION_TYPE");
    return type && strcmp(type, "kms") == 0;
}

void Kmscon::release() {
    if (g_released || !underKmscon())
        return;

    writeToTerminal("\033]setBackground\a");
    g_released = true;

    // kmscon drops DRM master asynchronously; kmscon-launch-gui waits 0.2s too.
    std::this_thread::sleep_for(std::chrono::milliseconds(250));

    // Programs started inside Hyprland aren't on kmscon's GPU session: don't let them think so.
    unsetenv("TERM_SESSION_TYPE");
    unsetenv("KMS_START_SCRIPT");

    std::atexit([] { reclaim(); });
}

bool Kmscon::released() {
    return g_released;
}

void Kmscon::reclaim() {
    if (!g_released.exchange(false))
        return;
    writeToTerminal("\033]setForeground\a");
}
