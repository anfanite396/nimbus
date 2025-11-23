#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>


void test_server(){
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0){
        std::cerr << "Socket creation failed" << std::endl;
        exit(-5);
    }

    std::cout << "Socket created" << std::endl;

    sockaddr_in client_addr;
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(8080);
    client_addr.sin_addr.s_addr = INADDR_ANY;

    if (connect(client_socket, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0){
        std::cerr << "Connection failed" << std::endl;
        exit(-5);
    }

    std::cout << "Connected to server" << std::endl;

    std::cout << "Sending request" << std::endl;
    std::string request_payload = "GET /uri.cgi HTTP/1.1\r\n"
                        "User-Agent: Mozilla/5.0\r\n"
                        "Accept: text/html,application/xhtml+xml,application/xml;q=0.9,*/*;q=0.8\r\n"
                        "Content-Length: 13\r\n"
                        "Host: 127.0.0.1\r\n"
                        "\r\n";
    request_payload += "Hello, world!";

    send(client_socket, request_payload.c_str(), request_payload.length(), 0);

    std::cout << "Request sent" << std::endl;

    // char buffer[1024];
    // recv(client_socket, buffer, 1024, 0);
    // std::cout << buffer << std::endl;

    close(client_socket);
}

int main(){
    test_server();
    // test_parser();
    return 0;
}