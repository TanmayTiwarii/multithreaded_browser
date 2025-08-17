#define _WIN32_WINNT 0x0600  // Enable Vista+ APIs (needed for getaddrinfo)

#include <iostream>
#include <sstream>
#include <string>
#include <map>
#include <cstring>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <sys/types.h>
    #include <sys/socket.h>
    #include <netdb.h>
    #include <unistd.h>
#endif

// Structure for parsed HTTP response
struct HttpResponse {
    std::string http_version;
    int status_code;
    std::string status_message;
    std::map<std::string, std::string> headers;
    std::string body;
};

// Function to parse raw HTTP response
HttpResponse parseHttpResponse(const std::string& raw_response) {
    HttpResponse response;
    std::istringstream stream(raw_response);
    std::string line;

    // --- Parse status line ---
    std::getline(stream, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    std::istringstream status_line(line);
    status_line >> response.http_version >> response.status_code;
    std::getline(status_line, response.status_message);
    if (!response.status_message.empty() && response.status_message.front() == ' ')
        response.status_message.erase(0, 1);

    // --- Parse headers ---
    while (std::getline(stream, line) && line != "\r") {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        size_t colon = line.find(":");
        if (colon != std::string::npos) {
            std::string key = line.substr(0, colon);
            std::string value = line.substr(colon + 1);
            if (!value.empty() && value.front() == ' ') value.erase(0, 1);
            response.headers[key] = value;
        }
    }

    // --- Remaining is body ---
    std::string body;
    while (std::getline(stream, line)) {
        body += line + "\n";
    }
    response.body = body;

    return response;
}

int main() {
#ifdef _WIN32
    // Initialize Winsock
    WSADATA wsaData;
    int wsaerr = WSAStartup(MAKEWORD(2,2), &wsaData);
    if (wsaerr != 0) {
        std::cerr << "WSAStartup failed: " << wsaerr << std::endl;
        return 1;
    }
#endif

    struct addrinfo hints{}, *addr_res;
    hints.ai_family = AF_UNSPEC;     // IPv4 or IPv6
    hints.ai_socktype = SOCK_STREAM; // TCP socket

    int status = getaddrinfo("example.com", "80", &hints, &addr_res);
    if (status != 0) {
        std::cerr << "getaddrinfo: " << gai_strerror(status) << std::endl;
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    int sock = -1;
    struct addrinfo *p;
    for (p = addr_res; p != nullptr; p = p->ai_next) {
        sock = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        if (sock == -1) continue;

        if (connect(sock, p->ai_addr, p->ai_addrlen) == 0) {
            break; // success
        }

    #ifdef _WIN32
        closesocket(sock);
    #else
        close(sock);
    #endif
        sock = -1;
    }

    freeaddrinfo(addr_res);

    if (sock == -1) {
        std::cerr << "Connection failed (all addresses)" << std::endl;
    #ifdef _WIN32
        WSACleanup();
    #endif
        return 1;
    }


    // Connect

    freeaddrinfo(addr_res);

    // Send HTTP GET request
    const char *request = "GET / HTTP/1.1\r\nHost: example.com\r\nConnection: close\r\n\r\n";
    send(sock, request, strlen(request), 0);

    // Receive full response into string
    std::string raw_response;
    char buffer[4096];
    int bytes_received;
    while ((bytes_received = recv(sock, buffer, sizeof(buffer)-1, 0)) > 0) {
        buffer[bytes_received] = '\0';
        raw_response += buffer;
    }

    // Close socket
#ifdef _WIN32
    closesocket(sock);
    WSACleanup();
#else
    close(sock);
#endif

    // Parse HTTP response
    HttpResponse http_res = parseHttpResponse(raw_response);

    // Print parsed details
    std::cout << "HTTP Version: " << http_res.http_version << "\n";
    std::cout << "Status Code: " << http_res.status_code << "\n";
    std::cout << "Status Message: " << http_res.status_message << "\n\n";

    std::cout << "Headers:\n";
    for (auto& kv : http_res.headers) {
        std::cout << "  " << kv.first << ": " << kv.second << "\n";
    }

    std::cout << "\nBody (first 300 chars):\n"
              << http_res.body.substr(0, 300) << "...\n";

    return 0;
}
