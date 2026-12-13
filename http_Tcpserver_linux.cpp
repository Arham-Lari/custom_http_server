#include "./http_Tcpserver_linux.h"
#include <cerrno>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>    

namespace  {
   void log(const std::string &msg){
     std::cout<<msg<<std::endl;
   } 

   void exitWithError(const std::string &errorMsg){
       log(errorMsg);
       exit(1);
   }
}
 
namespace http {
   
    TcpServer::TcpServer(std::string ip_address,int port)
        :m_ip_address(ip_address),m_port(port),m_socket(),
        m_new_socket(),m_incomingMessage(),m_socketAddress(),
        m_socketAddress_len(sizeof(m_socketAddress)),m_serverMessage(buildResponse())
    {
        startServer();
    }

    TcpServer::~TcpServer(){
        closeServer();
    }

    int TcpServer::startServer(){

        m_socket = socket(AF_INET, SOCK_STREAM, 0);
        if(m_socket < 0){
            exitWithError("cannot able to create the socket");
            return 1;
        }
        return 0;
    }    

    void TcpServer::closeServer(){
     
       close(m_socket);
       close(m_new_socket);
    }

    std::string TcpServer::buildResponse(){

        std::string htmlFile = "<!DOCTYPE html><html lang=\"en\"><body><h1> HOME </h1><p> Hello from your Server :) </p></body></html>";

        std::ostringstream ss;
        ss << "HTTP/1.1 200 OK\n content - type : text/html \n Content-Lenght" + htmlFile <<"\n\n";
        return ss.str();

    }
}
