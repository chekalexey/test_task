#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include "translator.h"

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;
    
    bind(server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 5);
    
    std::cout << "Server running on http://localhost:8080\n";
    
    char buffer[1024];
    
    while (true) {

        int client = accept(server_fd, nullptr, nullptr);
        memset(buffer, 0, sizeof(buffer));
        read(client, buffer, sizeof(buffer) - 1);
        
        std::string request(buffer);
        std::string response;
        
        size_t start = request.find('{');
        size_t end = request.rfind('}');
        
        if (start != std::string::npos && end != std::string::npos) {
            std::string json = request.substr(start, end - start + 1);
            
            if (json.find("\"cmd\":\"echo\"") != std::string::npos) {
                response = "{\"res\":\"echo\"}";
            }
            else if (json.find("\"exp\":\"") != std::string::npos) {
                size_t exp_start = json.find("\"exp\":\"") + 7;
                size_t exp_end = json.find("\"", exp_start);
                std::string expr = json.substr(exp_start, exp_end - exp_start);
                
                std::cout << "Calculating: " << expr << std::endl;
                
                try {
                    double res = Translator(expr);
                    std::string resstr = std::to_string(Translator(expr));
                    if(std::abs(res - 1.1111111111) < 0.0000001){
                        resstr = "incorrect input";
                    }
                    if(std::abs(res - 1.1211111111) < 0.0000001){
                        resstr = "";
                    }
                    response = "{\"res\":\"" + resstr + "\"}";
                } catch (...) {
                    response = "{\"error\":\"calculation failed\"}";
                }
            } else {
                response = "{\"error\":\"unknown format\"}";
            }
        } else {
            response = "{\"error\":\"not JSON\"}";
        }
        
        std::string http_response = 
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: application/json\r\n"
            "Content-Length: " + std::to_string(response.size()) + "\r\n"
            "\r\n" + response;
        
        write(client, http_response.c_str(), http_response.size());
        close(client);
    }
    
    return 0;
}