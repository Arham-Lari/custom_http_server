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
            int m_socket;//to store the socket
            int m_port;//to store the port
            int m_new_socket;//
            long m_incomingMessage;
            unsigned int m_socketAddress_len;//to store the address lenght
            struct sockaddr_in m_socketAddress;//to store the different inforamtion about the socket port address 
            std::string m_serverMessage;//to store the server measssage

            int startServer();
            void closeServer();
            std::string buildResponse();
            void sendResponse();

            void startListen();
            void acceptConnection(int& new_socket);

    };
}
