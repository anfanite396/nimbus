#include "nimbus.hpp"
#include "core/helpers.hpp"
#include <iostream>

void test_route(nimbus::ClientRequest *request){
    std::cout << "Test route" << std::endl;
    request->response = "HTTP/1.1 200 OK\r\n"
                        "Content-Type: text/html\r\n"
                        "Content-Length: 12\r\n"
                        "\r\n"
                        "Hello, world!";
}

int main(){
    nimbus::Nimbus app("Test App");
    app.addRoute("/test", "GET", test_route);
    app.run();
    return 0;
}