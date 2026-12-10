// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Project Izumi
#pragma once

#include <cstddef>
#include <cstdint>

namespace android { class Parcel; }

// MF1's imported Parcel symbols are renamed to this namespace. The legacy
// caller reserves its old object size; only a pointer is stored in that space.
// The current Android Parcel is allocated separately, so its constructor never
// writes past a legacy caller's allocation. Do not export android::Parcel aliases.
namespace mf1shim {
class Parcel {
public:
    Parcel();
    ~Parcel();
    Parcel(const Parcel&) = delete;
    Parcel& operator=(const Parcel&) = delete;

    int32_t writeInt32(int32_t value);
    int32_t writeString16(const unsigned short* value, size_t length);
    int32_t write(const void* data, size_t length);
    int32_t setData(const uint8_t* data, size_t length);
    const void* readInplace(size_t length) const;
    size_t dataPosition() const;
    void setDataPosition(size_t position) const;
    const uint8_t* data() const;
    size_t dataSize() const;
    int32_t readInt32(int32_t* value) const;

private:
    android::Parcel* parcel_;
};
static_assert(sizeof(Parcel) == sizeof(void*), "Legacy storage must only hold a pointer");
}
