// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Project Izumi
#include "ParcelCompat.h"

#include <binder/Parcel.h>

namespace mf1shim {
Parcel::Parcel() : parcel_(new android::Parcel()) {}
Parcel::~Parcel() { delete parcel_; }
int32_t Parcel::writeInt32(int32_t value) { return parcel_->writeInt32(value); }
int32_t Parcel::writeString16(const unsigned short* value, size_t length) {
    static_assert(sizeof(unsigned short) == sizeof(char16_t));
    return parcel_->writeString16(reinterpret_cast<const char16_t*>(value), length);
}
int32_t Parcel::write(const void* data, size_t length) { return parcel_->write(data, length); }
int32_t Parcel::setData(const uint8_t* data, size_t length) { return parcel_->setData(data, length); }
const void* Parcel::readInplace(size_t length) const { return parcel_->readInplace(length); }
size_t Parcel::dataPosition() const { return parcel_->dataPosition(); }
void Parcel::setDataPosition(size_t position) const { parcel_->setDataPosition(position); }
const uint8_t* Parcel::data() const { return parcel_->data(); }
size_t Parcel::dataSize() const { return parcel_->dataSize(); }
int32_t Parcel::readInt32(int32_t* value) const { return parcel_->readInt32(value); }
}
