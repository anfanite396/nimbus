#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>
#include <string>
#include <map>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <iostream>

namespace nimbus{
    const int MAX_REQUEST_QUEUE_SIZE = 10;
    const int MAX_REQUEST_SIZE = 32768;
    const int BACKLOG = 5;

    class ClientRequest{
        public:
            int socket_desc;
            int client_id;
            struct sockaddr_storage client_addr;
            socklen_t client_addr_len;
            int bytes_read;
            std::string data;
            std::string header;
            std::map<std::string, std::string> header_options;
            std::string response;

            ClientRequest() {};
            ~ClientRequest() {};
    };

    class TaskQueue{
        public:
            std::queue<ClientRequest *> queue;
            std::mutex mutex;
            std::condition_variable isEmpty;

            void enqueue(ClientRequest *client){
                std::unique_lock<std::mutex> lock(mutex);
                queue.push(client);
                isEmpty.notify_one();
            }
            ClientRequest *dequeue(){
                std::unique_lock<std::mutex> lock(mutex);
                isEmpty.wait(lock, [this](){ return !queue.empty(); });
                ClientRequest *client = queue.front();
                queue.pop();
                return client;
            }
    };
}