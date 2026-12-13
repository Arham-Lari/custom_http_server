#pragma once
#include <cerrno>
#include <cstring>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>


namespace http
{
    class TcpServer
    {
        public:
            TcpServer(std::string id_address,int port);
            ~TcpServer();

        private:
            std::string m_ip_address;
            int m_socket;
            int m_port;
            int m_new_socket;
            long m_incomingMessage;
            unsigned int m_socketAddress_len;
            struct sockaddr_in m_socketAddress;
            std::string m_serverMessage;

            int startServer();
            void closeServer();
            std::string buildResponse();

            void startListen();
            void acceptConnection(int& new_socket);

    };
}
