#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage:\n";
        std::cout << "  " << argv[0] << " echo\n";
        std::cout << "  " << argv[0] << " \"2+2\"\n";
        return 1;
    }
    
    std::string input = argv[1];
    
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        std::cout << "Error: cannot create socket" << std::endl;
        return 1;
    }
    
    sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    
    if (inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr) <= 0) {
        std::cout << "Error: invalid address" << std::endl;
        close(sock);
        return 1;
    }
    
    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cout << "Error: server not found" << std::endl;
        close(sock);
        return 1;
    }
    
    std::string json;
    if (input == "echo") {
        json = "{\"cmd\":\"echo\"}";
    } else {
        json = "{\"exp\":\"" + input + "\"}";
    }
    
    std::string request = 
        "POST / HTTP/1.1\r\n"
        "Content-Type: application/json\r\n"
        "Content-Length: " + std::to_string(json.size()) + "\r\n"
        "\r\n" + json;
    
    send(sock, request.c_str(), request.size(), 0);
    
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    int bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
    
    close(sock);
    
    if (bytes <= 0) {
        std::cout << "Error: no response" << std::endl;
        return 1;
    }
    
    std::string response(buffer);
    size_t pos = response.find("\"res\":");
    
    if (pos != std::string::npos) {
        pos += 6; 
        while (pos < response.size() && 
               (response[pos] == ' ' || response[pos] == ':')) {
            pos++;
        }
        
        std::string result;
        while (pos < response.size()) {
            char c = response[pos];
            if (c == ',' || c == '}' || c == '\r' || c == '\n') break;
            result += c;
            pos++;
        }
        
        if (!result.empty() && result[0] == '"') {
            result = result.substr(1, result.size() - 2);
        }
        
        std::cout << result << std::endl;
    } else {
        std::cout << "No result in response" << std::endl;
    }
    
    return 0;
}