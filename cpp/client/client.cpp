#include "client.hpp"
#include "protocol.hpp"

#include <sockpp/tcp_connector.h>

#include <iostream>
#include <string>

int runClient() {
    sockpp::initialize();
    sockpp::inet_address address("127.0.0.1", 8080);
    sockpp::tcp_connector client(address);
    if (!client) {
        std::cerr << "Ошибка подключения: " << client.last_error_str() << "\n";
        return 1;
    }

    std::vector<std::uint8_t> payload;
    writeUint16(payload, 300);
    writeUint16(payload, 500);
    Request addRequest = makeRequest(2, payload);
    std::vector<std::uint8_t> addBytes = serializeRequest(addRequest);
    ssize_t sent = client.write_n(addBytes.data(), addBytes.size());
    if (sent != static_cast<ssize_t>(addBytes.size())) {
        std::cerr << "Не удалось отправить запрос полностью\n";
        return 1;
    }

    std::vector<std::uint8_t> header(3);
    if (client.read_n(header.data(), header.size()) != 3) {
        std::cerr << "Не удалось прочитать заголовок ответа\n";
        return 1;
    }

    std::uint16_t len = readUint16(header, 0);
    std::vector<std::uint8_t> responsePayload(len);
    if (client.read_n(responsePayload.data(), len) != len) {
        std::cerr << "Не удалось прочитать тело ответа\n";
        return 1;
    }

    std::uint8_t status = header.back();
    if (status != 0) {
        std::string message;
        for (std::size_t i = 0; i < responsePayload.size(); ++i) {
            message += responsePayload[i];
        }
        std::cerr << "Ошибка сервера (код " << static_cast<int>(status) << "): " << message << "\n";
        return 1;
    }

    if (responsePayload.size() != 2) {
        std::cerr << "Неверная длина ответа Add: ожидалось 2 байта, получено " << responsePayload.size() << "\n";
        return 1;
    }

    std::uint16_t result = readUint16(responsePayload, 0);
    std::cout << result << "\n";
    return 0;
}
