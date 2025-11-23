#include "httpserver/httpserver.hpp"
#include <iostream>

void nimbus::HTTPServer::setup_connection(){
    // 1. create socket
    socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc < 0){
        std::cerr << "Socket creation failed" << std::endl;
        exit(-5);
    }

    // 2. bind socket to port
    sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(socket_desc, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0){
        std::cerr << "Binding failed" << std::endl;
        exit(-5);
    }

    // 3. listen for connections
    if (listen(socket_desc, BACKLOG) < 0){
        std::cerr << "Listening failed" << std::endl;
        exit(-5);
    }
}

void nimbus::process_request(HTTPServer *server){
    while(true){
        ClientRequest *client = server->task_queue.dequeue();
        std::cout << "Processing request" << std::endl;
        std::cout << "Header: " << client->header << std::endl;
        std::cout << "Data: " << client->data << std::endl;
    }
}

void nimbus::HTTPServer::init_workers(){
    for (int i = 0; i < HTTP_SERVER_WORKER_COUNT; i++){
        thread_pool[i] = std::thread(&nimbus::HTTPServer::handle_connections, this);
    }
}

void nimbus::HTTPServer::handle_connections() {
    while (true) {
        std::cout << "Waiting for connection" << std::endl;

        ClientRequest *client = new ClientRequest;

        memset(&client->client_addr, 0, sizeof(sockaddr_storage));
        client->client_addr_len = sizeof(client->client_addr);

        std::cout << "Client address length: " << client->client_addr_len << std::endl;

        client->socket_desc = accept(
            socket_desc,
            (struct sockaddr *)&client->client_addr,
            &client->client_addr_len
        );

        std::cout << "Socket descriptor: " << client->socket_desc << std::endl;

        if (client->socket_desc < 0) {
            std::cerr << "Accept failed" << std::endl;
            delete client;
            continue;
        }

        std::cout << "Connection accepted" << std::endl;

        HTTPRequestParser parser;
        parser.parse(client->socket_desc);
        client->header = parser.getHeader();
        client->data = parser.getBody();
        client->header_options = parser.getHeaderOptions();

        task_queue.enqueue(client);
    }
}

void nimbus::HTTPServer::send_response(ClientRequest *request){
    std::cout << "Sending response" << std::endl;
    std::string response = request->response;
    std::cout << "Response: " << response << std::endl;
    send(request->socket_desc, response.c_str(), response.length(), 0);
    close(request->socket_desc);
    delete request;
}

void nimbus::HTTPServer::join_threads(){
    for (int i = 0; i < HTTP_SERVER_WORKER_COUNT; i++){
        thread_pool[i].join();
    }
}

void nimbus::HTTPServer::run(){
    std::cout << "Starting server on port " << port << std::endl;
    setup_connection();
    std::cout << "Server setup complete" << std::endl;

    init_workers();
    std::cout << "Workers initialized" << std::endl;
}