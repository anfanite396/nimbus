#include "nimbus.hpp"
#include <iostream>

void nimbus::Nimbus::run(){
    std::cout << "Nimbus app : " << name << " is running" << std::endl;

    // Start the HTTP server
    this->http_server.run();

    std::cout << "HTTP server started" << std::endl;

    // Start the router
    this->router.start();

    std::cout << "Router started" << std::endl;

    http_server.join_threads();
    router.join_threads();
}