#include <map>
#include <thread>
#include <string>
#include <functional>
#include "httpserver/httpserver.hpp"
#include "core/helpers.hpp"
#pragma once

namespace nimbus{
    const int ROUTER_WORKER_COUNT = 5;

    class Router{
        private:
            HTTPServer *server;
            std::map<std::pair<std::string, std::string>, std::function<void(ClientRequest *request)>> routes;
            std::thread thread_pool[ROUTER_WORKER_COUNT];
        public:
            Router(HTTPServer *server);
            ~Router() {};
            void addRoute(std::string path, std::string method, std::function<void(ClientRequest *request)> handler);
            void start();
            void processRequest();
            void join_threads();
    };
}
