#include "protocol.hpp"

#include <stdexcept>

std::vector<std::uint8_t> serialize(const User& user) {
    if (user.name.size() > 255) {
        throw std::invalid_argument("Name exceeds 255 bytes");
    }

    std::vector<std::uint8_t> data;
    data.reserve(2 + user.name.size());
    data.push_back(user.age);
    data.push_back(static_cast<std::uint8_t>(user.name.size()));
    data.insert(data.end(), user.name.begin(), user.name.end());
    return data;
}

User deserialize(const std::vector<std::uint8_t>& data) {
    if (data.size() < 2) {
        throw std::invalid_argument("Incomplete user header");
    }

    std::size_t nameLen = data[1];
    if (data.size() != 2 + nameLen) {
        throw std::invalid_argument("Invalid name length");
    }

    std::string name;
    for (std::size_t i = 2; i < data.size(); ++i) {
        name += data[i];
    }
    return User{data[0], name};
}

void writeUint16(std::vector<std::uint8_t>& data, std::uint16_t value) {
    data.push_back(static_cast<std::uint8_t>(value >> 8));
    data.push_back(static_cast<std::uint8_t>(value & 0xFF));
}

std::uint16_t readUint16(const std::vector<std::uint8_t>& data, std::size_t offset) {
    if (offset >= data.size() || data.size() - offset < 2) {
        throw std::invalid_argument("Not enough bytes for uint16");
    }

    return static_cast<std::uint16_t>((data[offset] << 8) | data[offset + 1]);
}

Request makeRequest(std::uint8_t methodId, const std::vector<std::uint8_t>& payload) {
    return Request{methodId, payload};
}

Response makeResponse(std::uint8_t status, const std::vector<std::uint8_t>& payload) {
    return Response{status, payload};
}

std::vector<std::uint8_t> serializeRequest(const Request& request) {
    std::size_t size = request.payload.size();
    if (size > 65535) {
        throw std::invalid_argument("Payload exceeds 65535 bytes");
    }

    std::vector<std::uint8_t> result;
    result.reserve(3 + size);
    writeUint16(result, static_cast<std::uint16_t>(size));
    result.push_back(request.methodId);
    result.insert(result.end(), request.payload.begin(), request.payload.end());
    return result;
}

Request deserializeRequest(const std::vector<std::uint8_t>& data) {
    if (data.size() < 3) {
        throw std::invalid_argument("Incomplete request header");
    }
    std::size_t size = static_cast<std::size_t>(readUint16(data, 0));
    if (data.size() != 3 + size) {
        throw std::invalid_argument("Invalid payload length");
    }

    Request request;
    request.methodId = data[2];
    request.payload.assign(data.begin() + 3, data.end());
    return request;
}

std::vector<std::uint8_t> serializeResponse(const Response& response) {
    std::size_t size = response.payload.size();
    if (size > 65535) {
        throw std::invalid_argument("Payload exceeds 65535 bytes");
    }

    std::vector<std::uint8_t> result;
    result.reserve(3 + size);
    writeUint16(result, static_cast<std::uint16_t>(size));
    result.push_back(response.status);
    result.insert(result.end(), response.payload.begin(), response.payload.end());
    return result;
}

Response deserializeResponse(const std::vector<std::uint8_t>& data) {
    if (data.size() < 3) {
        throw std::invalid_argument("Incomplete response header");
    }
    std::size_t size = readUint16(data, 0);
    if (data.size() != 3 + size) {
        throw std::invalid_argument("Invalid payload length");
    }

    Response response;
    response.status = data[2];
    response.payload.assign(data.begin() + 3, data.end());
    return response;
}
