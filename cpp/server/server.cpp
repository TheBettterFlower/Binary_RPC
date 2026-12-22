#include "server.hpp"

#include <sockpp/tcp_acceptor.h>

#include <cerrno>
#include <iostream>
#include <stdexcept>

Response handleRequest(const Request& request) {
    switch (request.methodId) {
        case 1: {
            try {
                const User user = deserialize(request.payload);
                return makeResponse(0, serialize(user));
            } catch (const std::invalid_argument& error) {
                const std::string message = error.what();
                return makeResponse(2, {message.begin(), message.end()});
            }
        }
        case 2: {
            if (request.payload.size() != 4) {
                const std::string message = "Add expects two uint16 values";
                return makeResponse(2, {message.begin(), message.end()});
            }

            const auto a = readUint16(request.payload, 0);
            const auto b = readUint16(request.payload, 2);
            const std::uint32_t sum = static_cast<std::uint32_t>(a) + b;
            if (sum > 65535) {
                const std::string message = "Sum exceeds 65535";
                return makeResponse(3, {message.begin(), message.end()});
            }

            std::vector<std::uint8_t> payload;
            writeUint16(payload, static_cast<std::uint16_t>(sum));
            return makeResponse(0, payload);
        }
        default: {
            const std::string message = "Unknown method";
            return makeResponse(1, {message.begin(), message.end()});
        }
    }
}

int runServer() {
    sockpp::initialize();
    sockpp::inet_address address("127.0.0.1", 8080);
    sockpp::tcp_acceptor server(address);
    if (!server) {
        std::cerr << "Ошибка запуска сервера: " << server.last_error_str() << "\n";
        return 1;
    }
    std::cout << "Сервер слушает " << address << std::endl;

    while (true) {
        auto client = server.accept();
        if (!client) {
            if (server.last_error() == EINTR) {
                continue;
            }
            std::cerr << "Ошибка подключения: " << server.last_error_str() << "\n";
            return 1;
        }
        std::cout << "Клиент подключился\n";

        std::vector<std::uint8_t> header(3);
        if (client.read_n(header.data(), header.size()) != 3) {
            continue;
        }

        auto len = readUint16(header, 0);
        std::vector<std::uint8_t> payload(len);
        if (client.read_n(payload.data(), len) != len) {
            continue;
        }

        auto req = makeRequest(header.back(), payload);
        auto resp = handleRequest(req);
        auto serResp = serializeResponse(resp);
        auto sent = client.write_n(serResp.data(), serResp.size());
        if (sent != static_cast<ssize_t>(serResp.size())) {
            std::cerr << "Не удалось отправить ответ полностью\n";
        }
    }
}
