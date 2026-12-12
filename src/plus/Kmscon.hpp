#pragma once

// kmscon support. kmscon (a KMS console that replaces the VT's getty) keeps the GPU's DRM device open while its
// terminal is shown, so a compositor started from it can't take the device and Hyprland stopped with
// "CBackend::create() failed!". kmscon gives the device up when its terminal is sent the OSC "setBackground" and takes
// it back on "setForeground"; its own kmscon-launch-gui script does just that around a command. Hyprland does it itself
// now, so `Hyprland` or `start-hyprland` typed at a kmscon prompt works, and the console comes back when it exits.
// kmscon marks the shells it starts on a DRM device with TERM_SESSION_TYPE=kms.

namespace Plus::Kmscon {
    // Whether this process was started from a kmscon terminal that holds the GPU.
    bool underKmscon();
    // Asks kmscon to give up the GPU and waits for it to. Does nothing outside kmscon, or a second time.
    void release();
    // Whether release() asked kmscon for the GPU (it is cleared by reclaim()).
    bool released();
    // Hands the GPU back to kmscon, if release() took it. Safe to call from a signal handler.
    void reclaim();
}
