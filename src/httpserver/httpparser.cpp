#include "httpserver/httpserver.hpp"


void nimbus::HTTPRequestParser::parse_headers(std::string header, std::string data, std::map<std::string, std::string> &header_options){
    HTTPRequestParser parser;
    header_options["Method"] = "GET";
    header_options["Path"] = "/test";
}


void nimbus::HTTPRequestParser::parse(int socket_desc){
    char buffer[MAX_REQUEST_SIZE];
    ssize_t total_bytes = 0, bytes_read = 0;
    std::string request_data;

    // Extract header
    while(true){
        bytes_read = recv(socket_desc, buffer + total_bytes, MAX_REQUEST_SIZE - 1 - total_bytes, 0);
        if (bytes_read < 0){
            std::cerr << "Reading failed" << std::endl;
            exit(-5);
        }
        else if (bytes_read == 0){
            break;
        }

        if (total_bytes >= MAX_REQUEST_SIZE - 1){
            std::cerr << "Request too large" << std::endl;
            exit(-5);
        }

        request_data.append(buffer, bytes_read);
        total_bytes += bytes_read;

        if (request_data.find("\r\n\r\n") != std::string::npos){
            break;
        }
    }

    if (request_data.find("\r\n\r\n") == std::string::npos){
        std::cerr << "Invalid request" << std::endl;
        exit(-5);
    }

    header = request_data.substr(0, request_data.find("\r\n\r\n"));
    size_t body_start = request_data.find("\r\n\r\n") + 4;

    // Body extracted along with the header
    size_t cur_body_length = request_data.length() - body_start;

    size_t cl_pos = header.find("Content-Length:");

    if (cl_pos == std::string::npos){
        std::cout << "No Content-Length found" << std::endl;
        return;
    }

    cl_pos += 15;
    size_t cl_end = header.find("\r\n", cl_pos);
    std::string cl_value = header.substr(cl_pos, cl_end - cl_pos);
    size_t body_length = std::stoi(cl_value);

    while (cur_body_length < body_length){
        bytes_read = recv(socket_desc, buffer + total_bytes, MAX_REQUEST_SIZE - 1 - total_bytes, 0);
        if (bytes_read < 0){
            std::cerr << "Reading failed" << std::endl;
            exit(-5);
        }
        else if (bytes_read == 0){
            std::cerr << "Error: Client closed connection early (Incomplete body)." << std::endl;
            break;
        }
        
        request_data.append(buffer, bytes_read);
        total_bytes += bytes_read;
        cur_body_length += bytes_read;
    }

    if (cur_body_length < body_length){
        std::cerr << "Error: Client sent incomplete body." << std::endl;
        exit(-5);
    }

    body = request_data.substr(body_start, body_length);

    parse_headers(header, body, header_options);
}