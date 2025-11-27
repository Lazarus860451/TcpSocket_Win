#include <iostream>
#include <winsock2.h>
#include <fstream>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#define BUFFER_SIZE 1024

//初始化网络库
bool init_socket() {
    WSADATA wsaData;
    if (0!=WSAStartup(MAKEWORD(2,2),&wsaData))
        {std::cerr <<"WSAStartup failed with error: "<<WSAGetLastError()<<std::endl;
            return false;
        }
    return true;
}

//关闭网络库
bool close_socket() {
    if (0!=WSACleanup())
    {std::cerr <<"WSACleanup failed with error: "<<WSAGetLastError()<<std::endl;
        return false;
    }
    return true;
}

//创建服务器
SOCKET create_serverSocket() {
    //1.创建空的socket,(IPv4还是6，什么样的套接字，tcp还是udp）
    SOCKET server_fd = socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    if (INVALID_SOCKET == server_fd) {
        //socket() 函数在失败时会返回一个预定义的 INVALID_SOCKET（通常值为-1），
        //而不是一个有效的套接字描述符。，这里是检查 是否成功
        std::cerr <<"Socket failed with error: "<<WSAGetLastError()<<std::endl;
        return INVALID_SOCKET;
    }
    //2.绑定IP地址和port
    struct sockaddr_in address;
    address.sin_family =AF_INET;
    address.sin_port =htons(1234);
    address.sin_addr.s_addr = INADDR_ANY;//绑定本地任意ip
    if (SOCKET_ERROR ==bind(server_fd, (struct sockaddr*)&address, sizeof(address))) {
        std::cerr <<"Bind failed with error: "<<WSAGetLastError()<<std::endl;
        closesocket(server_fd);
        return INVALID_SOCKET;
    }
    //3.开始监听
    if (SOCKET_ERROR == listen(server_fd, 10)) {
        // 检查listen是否成功
        std::cerr << "Listen failed with error: " << WSAGetLastError() << std::endl;
        closesocket(server_fd);
        return INVALID_SOCKET;
    }
        return server_fd;
}

int main()
{
 init_socket();
    SOCKET server_fd = create_serverSocket();
    std::cout << "Waiting for client connection..." << std::endl;
    //等待客户端连接
    SOCKET client_fd = accept(server_fd,NULL,NULL);
    if (client_fd == INVALID_SOCKET) {
        std::cerr <<"Accept failed with error: "<<WSAGetLastError()<<std::endl;
        closesocket(server_fd);
        close_socket();
        return INVALID_SOCKET;
    }
    std::cout << "Client connected successfully!" << std::endl;
    //可以开始通信了
    char recvBuf[BUFFER_SIZE] = "";
    int ret = recv(client_fd, recvBuf,BUFFER_SIZE ,0);


    while (true) {
        int valread = recv(client_fd,recvBuf,BUFFER_SIZE,0);
        if (valread == 0) {
            std::cout<<"The client is shut down normally\n";
        }
        else if(ret == SOCKET_ERROR)
        {
            std::cerr <<"Recv failed with error: "<<WSAGetLastError()<<std::endl;
        }


    }




    if (SOCKET_ERROR == send(client_fd, "Hello",5,0)) {
        std::cerr <<"Send failed with error: "<<WSAGetLastError()<<std::endl;
    }

    send(clifd,"PING",4,0);


    close_socket();
    getchar();
    return 0; // 返回0表示程序成功退出
}