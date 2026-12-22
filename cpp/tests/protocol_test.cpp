#include "protocol.hpp"
#include "server.hpp"

#include <gtest/gtest.h>
#include <stdexcept>

TEST(Protocol, WriteUint16) {
    std::vector<std::uint8_t> data;
    writeUint16(data, 300);

    std::vector<std::uint8_t> expected = {1, 44};
    EXPECT_EQ(data, expected);
}

TEST(Protocol, ReadUint16) {
    std::vector<std::uint8_t> data = {1, 44, 1, 244};

    EXPECT_EQ(readUint16(data, 0), 300);
    EXPECT_EQ(readUint16(data, 2), 500);
}

TEST(Protocol, User) {
    User user{25, "Bob"};
    auto data = serialize(user);
    std::vector<std::uint8_t> expected = {25, 3, 'B', 'o', 'b'};
    EXPECT_EQ(data, expected);

    auto result = deserialize(data);
    EXPECT_EQ(result.age, 25);
    EXPECT_EQ(result.name, "Bob");
}

TEST(Protocol, WrongNameLength) {
    std::vector<std::uint8_t> data = {25, 3, 'B', 'o'};
    EXPECT_THROW(deserialize(data), std::invalid_argument);
}

TEST(Protocol, Request) {
    auto request = makeRequest(2, {1, 44, 1, 244});
    auto data = serializeRequest(request);
    std::vector<std::uint8_t> expected = {0, 4, 2, 1, 44, 1, 244};
    EXPECT_EQ(data, expected);

    auto result = deserializeRequest(data);
    EXPECT_EQ(result.methodId, 2);
    EXPECT_EQ(result.payload, request.payload);
}

TEST(Protocol, Response) {
    auto response = makeResponse(0, {3, 32});
    auto data = serializeResponse(response);
    std::vector<std::uint8_t> expected = {0, 2, 0, 3, 32};
    EXPECT_EQ(data, expected);

    auto result = deserializeResponse(data);
    EXPECT_EQ(result.status, 0);
    EXPECT_EQ(result.payload, response.payload);
}

TEST(Server, Add) {
    std::vector<std::uint8_t> payload;
    writeUint16(payload, 300);
    writeUint16(payload, 500);

    auto request = makeRequest(2, payload);
    auto response = handleRequest(request);

    EXPECT_EQ(response.status, 0);
    EXPECT_EQ(readUint16(response.payload, 0), 800);
}

TEST(Server, EchoUser) {
    User user{25, "Bob"};
    auto request = makeRequest(1, serialize(user));
    auto response = handleRequest(request);

    EXPECT_EQ(response.status, 0);
    EXPECT_EQ(response.payload, request.payload);
}

TEST(Server, UnknownMethod) {
    auto request = makeRequest(99, {});
    auto response = handleRequest(request);

    EXPECT_EQ(response.status, 1);
}
