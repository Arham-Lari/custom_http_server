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
            TcpServer(std::string ip_address,int port);
            ~TcpServer();

        private:
            // server inforamtion
            std::string m_ip_address;
            int m_port;

            //socket discription
            int m_socket;
            int m_new_socket;

            //incoming messsage
            long m_incomingMessage;

            //server response
            std::string m_serverMessage;            


            //socket address store information using socket Api
            socklen_t m_socketAddress_len;
            sockaddr_in m_socketAddress;            

            //server fuctions
            int startServer();
            void closeServer();
            void startListen();

            //http fuctions
            std::string buildResponse();
            void sendResponse();

            //connection handing
            void acceptConnection(int& new_socket);

    };
}
