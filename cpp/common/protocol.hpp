#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct User {
    std::uint8_t age;
    std::string name;
};

struct Request {
    std::uint8_t methodId;
    std::vector<std::uint8_t> payload;
};

struct Response {
    std::uint8_t status;
    std::vector<std::uint8_t> payload;
};

std::vector<std::uint8_t> serialize(const User& user);
User deserialize(const std::vector<std::uint8_t>& data);

void writeUint16(std::vector<std::uint8_t>& data, std::uint16_t value);
std::uint16_t readUint16(const std::vector<std::uint8_t>& data, std::size_t offset);

Request makeRequest(std::uint8_t methodId, const std::vector<std::uint8_t>& payload);
Response makeResponse(std::uint8_t status, const std::vector<std::uint8_t>& payload);

std::vector<std::uint8_t> serializeRequest(const Request& request);
Request deserializeRequest(const std::vector<std::uint8_t>& data);

std::vector<std::uint8_t> serializeResponse(const Response& response);
Response deserializeResponse(const std::vector<std::uint8_t>& data);
