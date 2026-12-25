#include "server.hpp"

#include <sockpp/tcp_acceptor.h>

#include <cerrno>
#include <iostream>
#include <stdexcept>

Response handleRequest(const Request& request) {
    switch (request.methodId) {
        case 1: {
            try {
                User user = deserialize(request.payload);
                return makeResponse(0, serialize(user));
            } catch (const std::invalid_argument& error) {
                std::string message = error.what();
                return makeResponse(2, {message.begin(), message.end()});
            }
        }
        case 2: {
            if (request.payload.size() != 4) {
                std::string message = "Add expects two uint16 values";
                return makeResponse(2, {message.begin(), message.end()});
            }

            std::uint16_t a = readUint16(request.payload, 0);
            std::uint16_t b = readUint16(request.payload, 2);
            std::uint32_t sum = static_cast<std::uint32_t>(a) + b;
            if (sum > 65535) {
                std::string message = "Sum exceeds 65535";
                return makeResponse(3, {message.begin(), message.end()});
            }

            std::vector<std::uint8_t> payload;
            writeUint16(payload, static_cast<std::uint16_t>(sum));
            return makeResponse(0, payload);
        }
        default: {
            std::string message = "Unknown method";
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
        sockpp::tcp_socket client = server.accept();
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

        std::uint16_t len = readUint16(header, 0);
        std::vector<std::uint8_t> payload(len);
        if (client.read_n(payload.data(), len) != len) {
            continue;
        }

        Request req = makeRequest(header.back(), payload);
        Response resp = handleRequest(req);
        std::vector<std::uint8_t> serResp = serializeResponse(resp);
        ssize_t sent = client.write_n(serResp.data(), serResp.size());
        if (sent != static_cast<ssize_t>(serResp.size())) {
            std::cerr << "Не удалось отправить ответ полностью\n";
        }
    }
}
