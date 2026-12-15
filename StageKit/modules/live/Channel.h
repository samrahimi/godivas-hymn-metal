#pragma once
#include <cstdint>
#include <unistd.h>

namespace Live {
// Both ends are built with the same compiler on the same Mac. Only the
// clock, keyboard events and BGRA pixels cross this private socket.
struct Key {
    uint64_t tick;
    uint16_t code;
    bool down, repeat;
};
struct Frame {
    double seconds;
    uint64_t keys;
};

inline bool transfer(int fd, void *data, size_t size, bool sending) {
    auto p = static_cast<unsigned char *>(data);
    while (size) {
        auto n = sending ? write(fd, p, size) : read(fd, p, size);
        if (n <= 0) return false;
        size -= n;
        p += n;
    }
    return true;
}
} // namespace Live
