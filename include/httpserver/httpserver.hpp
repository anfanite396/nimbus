#include "core/helpers.hpp"
#include <thread>
#pragma once

namespace nimbus{
    const int HTTP_SERVER_WORKER_COUNT = 1;
    class HTTPRequestParser{
        public:
            std::string header;
            std::map<std::string, std::string> header_options;
            std::string body;
            void parse(int socket_desc);
            void parse_headers(std::string header, std::string data, std::map<std::string, std::string> &header_options);
            std::string getHeader() { return header; }
            std::map<std::string, std::string> getHeaderOptions() { return header_options; }
            std::string getBody() { return body; }
    };

    class HTTPServer{
        public:
            int socket_desc;
            int port;
            std::thread thread_pool[HTTP_SERVER_WORKER_COUNT];
            TaskQueue task_queue;
            TaskQueue response_queue;
            HTTPServer(int port = 8080) { this->port = port;}
            ~HTTPServer() {};
            void setup_connection();
            void init_workers();
            void handle_connections();
            void send_response(ClientRequest *request);
            void run();
            void join_threads();
    };

    void process_request(HTTPServer *server);
}