#include "middleware/router/router.hpp"
#include <iostream>

nimbus::Router::Router(HTTPServer *server){
    // routes = std::map<std::string, std::function<void(ClientRequest *request)>>();
    this->server = server;
}

void nimbus::Router::addRoute(std::string path, std::string method, std::function<void(ClientRequest *request)> handler){
    if (routes.find(make_pair(path, method)) != routes.end()){
        std::cerr << "Route already exists for combination of path: " << path << " and method: " << method << std::endl;
        throw std::runtime_error("Route already exists");
    }
    routes[make_pair(path, method)] = handler;
    std::cout << "Route added for path: " << path << " with method: " << method << std::endl;
}

void nimbus::Router::processRequest(){
    while(true){
        std::cout << "Waiting for requests to route" << std::endl;
        ClientRequest *request = this->server->task_queue.dequeue();
        if (request == nullptr){
            std::cout << "No request to process" << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }

        std::cout << "Processing request: " << request->header << std::endl;

        if (request->header_options.find("Method") == request->header_options.end()){
            std::cerr << "Method not found in request" << std::endl;
            throw std::runtime_error("Method not found");
        }
        if (request->header_options.find("Path") == request->header_options.end()){
            std::cerr << "Path not found in request" << std::endl;
            throw std::runtime_error("Path not found");
        }

        std::string method = request->header_options["Method"];
        std::string path = request->header_options["Path"];

        if (routes.find(make_pair(path, method)) == routes.end()){
            std::cerr << "Route not found for combination of path: " << path << " and method: " << method << std::endl;
            throw std::runtime_error("Route not found");
        }

        routes[make_pair(path, method)](request);

        server->send_response(request);
    }
}

void nimbus::Router::join_threads(){
    for (int i = 0; i < ROUTER_WORKER_COUNT; i++){
        thread_pool[i].join();
    }
}

void nimbus::Router::start(){
    for (int i = 0; i < ROUTER_WORKER_COUNT; i++){
        thread_pool[i] = std::thread(&nimbus::Router::processRequest, this);
    }
}