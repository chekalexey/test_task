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
        std::cout << "  " << argv[0] << " \"expression\" [nickname]\n";
        std::cout << "  " << argv[0] << " echo [nickname]\n";
        std::cout << "  " << argv[0] << " reset [nickname]\n";
        std::cout << "\nExamples:\n";
        std::cout << "  " << argv[0] << " \"2+2\"\n";
        std::cout << "  " << argv[0] << " \"2+2\" alice\n";
        std::cout << "  " << argv[0] << " reset alice\n";
        return 1;
    }
    
    std::string input = argv[1];
    std::string nickname = (argc >= 3) ? argv[2] : "";
    
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        std::cout << "Error: socket" << std::endl;
        return 1;
    }
    
    sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    
    if (inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr) <= 0) {
        std::cout << "Error: address" << std::endl;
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
        json = "{\"cmd\":\"echo\"";
    } else if (input == "reset") {
        json = "{\"cmd\":\"reset\"";
    } else {
        json = "{\"exp\":\"" + input + "\"";
    }
    
    if (!nickname.empty()) {
        json += ", \"nick\":\"" + nickname + "\"";
    }
    json += "}";
    
    std::string request = 
        "POST / HTTP/1.1\r\n"
        "Content-Type: application/json\r\n"
        "Content-Length: " + std::to_string(json.size()) + "\r\n"
        "\r\n" + json;
    
    send(sock, request.c_str(), request.size(), 0);
    
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    recv(sock, buffer, sizeof(buffer) - 1, 0);
    
    close(sock);
    
    std::string response(buffer);
    
    size_t res_start = response.find("\"res\":");
    if (res_start != std::string::npos) {
        res_start += 6;
        if (response[res_start] == '"') res_start++;
        
        size_t res_end = response.find("\"", res_start);
        if (res_end == std::string::npos) res_end = response.find(",", res_start);
        if (res_end == std::string::npos) res_end = response.find("}", res_start);
        
        if (res_end != std::string::npos) {
            std::string result = response.substr(res_start, res_end - res_start);
            std::cout << result << std::endl;
        }
    }
    
    size_t nick_start = response.find("\"nick\":\"");
    if (nick_start != std::string::npos) {
        nick_start += 8;
        size_t nick_end = response.find("\"", nick_start);
        if (nick_end != std::string::npos) {
            std::string nick = response.substr(nick_start, nick_end - nick_start);
            std::cout << "User: " << nick << std::endl;
        }
    }
    
    size_t ops_start = response.find("\"ops\":");
    if (ops_start != std::string::npos) {
        ops_start += 5;
        size_t ops_end = response.find(",", ops_start);
        if (ops_end == std::string::npos) ops_end = response.find("}", ops_start);
        
        if (ops_end != std::string::npos) {
            std::string ops = response.substr(ops_start, ops_end - ops_start);
            std::cout << "Operations: " << ops << std::endl;
        }
    }
    
    return 0;
}