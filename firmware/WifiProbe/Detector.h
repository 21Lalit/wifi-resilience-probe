#pragma once

#include <stdint.h>

struct Observation {
    const char* event;
    bool alert;
};

class Detector {
public:
    Observation sample(uint32_t now, bool connected) {
        while (count && now - losses[0] > windowMs) {
            removeOldest();
        }

        if (!initialized || connected != previous) {
            const bool lost = initialized && previous && !connected;
            previous = connected;
            initialized = true;
            if (lost) {
                const bool alreadyAlerting = count == threshold;
                if (alreadyAlerting) removeOldest();
                losses[count++] = now;
                return {"LOSS", count == threshold && !alreadyAlerting};
            }
            return {connected ? "UP" : "WAITING", false};
        }
        return {nullptr, false};
    }

private:
    void removeOldest() {
        for (unsigned i = 1; i < count; ++i) losses[i - 1] = losses[i];
        --count;
    }

    static constexpr uint32_t windowMs = 60000;
    static constexpr unsigned threshold = 3;
    uint32_t losses[threshold] = {};
    unsigned count = 0;
    bool previous = false;
    bool initialized = false;
};
