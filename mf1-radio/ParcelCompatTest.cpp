// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Project Izumi
#include "ParcelCompat.h"

#include <array>
#include <cstring>
#include <cstdlib>
#include <new>
#include <gtest/gtest.h>
#include <binder/Parcel.h>

extern "C" uint16_t* strdup8to16(const char*, size_t*);

TEST(Mf1Parcel, LegacyModifiedUtf8OwnershipAndLength) {
    size_t length = 99;
    uint16_t* text = strdup8to16("MF1", &length);
    ASSERT_NE(nullptr, text);
    EXPECT_EQ(3u, length);
    EXPECT_EQ('M', text[0]);
    EXPECT_EQ('1', text[2]);
    free(text);
    text = strdup8to16("\xc0\x80", &length); // Modified UTF-8 embedded NUL.
    ASSERT_NE(nullptr, text);
    EXPECT_EQ(1u, length);
    EXPECT_EQ(0, text[0]);
    free(text);
    text = strdup8to16("", &length);
    ASSERT_NE(nullptr, text);
    EXPECT_EQ(0u, length);
    free(text);
    EXPECT_EQ(nullptr, strdup8to16(nullptr, &length));
    EXPECT_EQ(0u, length);
    EXPECT_EQ(nullptr, strdup8to16("MF1", nullptr));
}

TEST(Mf1Parcel, LegacyAllocationCanaryAndWireFormat) {
    // Android 4.1's ARM Parcel occupies 48 bytes. Even on a 64-bit test host
    // the adapter must leave every byte after its pointer untouched.
    alignas(mf1shim::Parcel) std::array<unsigned char, 80> storage;
    storage.fill(0xa5);
    auto* parcel = new (storage.data()) mf1shim::Parcel;
    ASSERT_EQ(0, parcel->writeInt32(0x12345678));
    const unsigned short text[] = { 'M', 'F', '1' };
    ASSERT_EQ(0, parcel->writeString16(text, 3));
    const uint8_t expected[] = {0x78,0x56,0x34,0x12,3,0,0,0,'M',0,'F',0,'1',0,0,0};
    ASSERT_EQ(sizeof(expected), parcel->dataSize());
    EXPECT_EQ(0, std::memcmp(expected, parcel->data(), sizeof(expected)));
    parcel->setDataPosition(0);
    int32_t value = 0;
    EXPECT_EQ(0, parcel->readInt32(&value));
    EXPECT_EQ(0x12345678, value);
    EXPECT_EQ(4u, parcel->dataPosition());
    EXPECT_NE(nullptr, parcel->readInplace(12));
    EXPECT_EQ(nullptr, parcel->readInplace(4));
    parcel->~Parcel();
    for (size_t i = sizeof(void*); i < storage.size(); ++i) EXPECT_EQ(0xa5, storage[i]);
}

TEST(Mf1Parcel, IndependentInstancesAndCurrentParserBounds) {
    mf1shim::Parcel first, second;
    const uint8_t source[] = {7,0,0,0,8,0,0,0};
    ASSERT_EQ(0, first.setData(source, sizeof(source)));
    ASSERT_EQ(0, second.writeInt32(99));
    int32_t value = 0;
    ASSERT_EQ(0, first.readInt32(&value));
    EXPECT_EQ(7, value);
    second.setDataPosition(0);
    ASSERT_EQ(0, second.readInt32(&value));
    EXPECT_EQ(99, value);
    first.setDataPosition(sizeof(source));
    EXPECT_NE(0, first.readInt32(&value));
    const uint8_t bytes[] = {1,2,3};
    android::Parcel reference;
    ASSERT_EQ(0, reference.write(bytes, sizeof(bytes)));
    mf1shim::Parcel wrapped;
    ASSERT_EQ(0, wrapped.write(bytes, sizeof(bytes)));
    ASSERT_EQ(reference.dataSize(), wrapped.dataSize());
    EXPECT_EQ(0, std::memcmp(reference.data(), wrapped.data(), wrapped.dataSize()));
}
