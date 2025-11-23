#include <string>
#include "httpserver/httpserver.hpp"
#include "middleware/router/router.hpp"
#pragma once

namespace nimbus{
    class Nimbus{
        private:
            std::string name;
            HTTPServer http_server;
            Router router;
        public:
            Nimbus(std::string name) : http_server(8080), router(&http_server) { this->name = name; }
            ~Nimbus() {};
            void addRoute(std::string path, std::string method, std::function<void(ClientRequest *request)> handler){
                this->router.addRoute(path, method, handler);
            }
            void run();
    };
}