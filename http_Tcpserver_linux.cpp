#include "./http_Tcpserver_linux.h"
#include <arpa/inet.h>
#include <cstdlib>
#include <iostream>
#include <netinet/in.h>
#include <sstream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>    

namespace  {

    const int BUFFER_SIZE = 30720;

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
        :m_ip_address(ip_address),m_port(port),m_socket(-1),
        m_new_socket(-1),m_incomingMessage(),m_socketAddress(),
        m_socketAddress_len(sizeof(m_socketAddress)),m_serverMessage(buildResponse())
    {
        //configuring the socket
        m_socketAddress.sin_family = AF_INET;
        m_socketAddress.sin_port = htons(m_port);
        m_socketAddress.sin_addr.s_addr = inet_addr(m_ip_address.c_str());

        if(startServer() != 0){
            
            std::ostringstream ss;
            ss << "failed to start the server with the Port : "<<ntohs(m_port);
            exitWithError(ss.str());
        }

        startListen();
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

        //assign address to the socket
        if(bind(m_socket, (sockaddr*)&m_socketAddress,m_socketAddress_len) < 0){
            exitWithError("Cannot connect to socket address");
            return 1;
        }
        return 0;
    }    

    void TcpServer::closeServer(){
     
       close(m_socket);
       close(m_new_socket);
       m_socket = -1;
       m_new_socket = -1;
    }

    std::string TcpServer::buildResponse(){


            std::string htmlFile =
                "<!DOCTYPE html>"
                "<html lang=\"en\">"
                "<body>"
                "<h1>HOME</h1>"
                "<p>Hello from your Server :)</p>"
                "</body>"
                "</html>";

            std::ostringstream ss;

            ss << "HTTP/1.1 200 OK\r\n";
            ss << "Content-Type: text/html\r\n";
            ss << "Content-Length: " << htmlFile.size() << "\r\n";
            ss << "Connection: close\r\n";
            ss << "\r\n";
            ss << htmlFile;

            return ss.str();
    }

    void TcpServer::acceptConnection(int &new_socket){

        new_socket = accept(m_socket, (sockaddr *)&m_socketAddress,&m_socketAddress_len );
        if(new_socket < 0){

            std::ostringstream ss;
            ss<< "Server failed to accept incoming connection from Address"<< inet_ntoa(m_socketAddress.sin_addr) << "; Port :"<<ntohs(m_socketAddress.sin_port);
            exitWithError(ss.str());

        }
    }

    void TcpServer::startListen(){
        //listen helps us to listen for the request and 20 means the lenght of the queue
        if(listen(m_socket, 20) < 0){
            exitWithError("Socket listen failed");
        }

        std::ostringstream ss ;
        ss << "\n** listen on Address "<< inet_ntoa(m_socketAddress.sin_addr)<<"Port" << ntohs(m_socketAddress.sin_port);

        log(ss.str());

        int byteRecieved;

        while(true){
          
            log("========== waiting for the new connection ===============");
            acceptConnection(m_new_socket);

            char buffer[BUFFER_SIZE] = {0};
            byteRecieved = read(m_new_socket,buffer,BUFFER_SIZE);//reading the byte reccevie
           
            if(byteRecieved < 0){
                exitWithError("Failed to read the byte");
            }

            std::ostringstream ss;
            ss<<"=============Recevied Bytes====================";
            log(ss.str());

            sendResponse();

            close(m_new_socket);
            m_new_socket = -1;
        }
    }

    void TcpServer::sendResponse(){
        long byteSent;
        
        byteSent = write(m_new_socket, m_serverMessage.c_str(), m_serverMessage.size());

        if(byteSent == m_serverMessage.size())
        {
            log("server response sent to client\n\n");
        }else{
            log("Error sending response to client\n\n");
        }
    }
}

