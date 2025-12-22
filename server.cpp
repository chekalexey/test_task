#include <iostream>
#include <string>
#include <cstring>
#include <map>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include "translator.h"

std::map<std::string, std::map<std::string, double>> user_variables;
std::map<std::string, int> user_ops_count;

std::string extract_nickname(const std::string& request) {
    size_t pos = request.find("\"nick\":\"");
    if (pos != std::string::npos) {
        pos += 8;
        size_t end = request.find("\"", pos);
        if (end != std::string::npos) {
            return request.substr(pos, end - pos);
        }
    }
    return "";
}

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
            
            std::string nickname = extract_nickname(json);
            
            if (json.find("\"cmd\":\"echo\"") != std::string::npos) {
                response = "{\"res\":\"echo\"";
                if (!nickname.empty()) {
                    response += ", \"nick\":\"" + nickname + "\"";
                    response += ", \"ops\":" + std::to_string(user_ops_count[nickname]);
                }
                response += "}";
            }
            else if (json.find("\"cmd\":\"reset\"") != std::string::npos) {
                if (!nickname.empty()) {
                    user_variables.erase(nickname);
                    user_ops_count.erase(nickname);
                    response = "{\"res\":\"session_reset\"";
                    response += ", \"nick\":\"" + nickname + "\"";
                    response += "}";
                } else {
                    response = "{\"error\":\"nick required\"}";
                }
            }
            else if (json.find("\"exp\":\"") != std::string::npos) {
                size_t exp_start = json.find("\"exp\":\"") + 7;
                size_t exp_end = json.find("\"", exp_start);
                std::string expr = json.substr(exp_start, exp_end - exp_start);
                
                std::cout << "User: " << (nickname.empty() ? "guest" : nickname) 
                          << ", Expr: " << expr << std::endl;
                
                try {
                    double res;
                    
                    if (!nickname.empty()) {
                        res = Translator(expr, user_variables[nickname]);
                    } else {
                        static std::map<std::string, double> temp_vars;
                        res = Translator(expr, temp_vars);
                    }
                    
                    std::string resstr = std::to_string(res);
                    
                    if(std::abs(res - 1.1111111111) < 0.0000001){
                        resstr = "incorrect input";
                    }
                    if(std::abs(res - 1.1311111111) < 0.0000001){
                        resstr = "unknown variable";
                    }
                    if(std::abs(res - 1.1211111111) < 0.0000001){
                        resstr = "";
                    }
                    
                    response = "{\"res\":\"" + resstr + "\"";
                    if (!nickname.empty()) {
                        user_ops_count[nickname]++;
                        response += ", \"nick\":\"" + nickname + "\"";
                        response += ", \"ops\":" + std::to_string(user_ops_count[nickname]);
                        response += ", \"vars\":" + std::to_string(user_variables[nickname].size());
                    }
                    response += "}";
                } catch (...) {
                    response = "{\"error\":\"calculation failed\"}";
                    if (!nickname.empty()) {
                        response = response.substr(0, response.length() - 1);
                        response += ", \"nick\":\"" + nickname + "\"}";
                    }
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