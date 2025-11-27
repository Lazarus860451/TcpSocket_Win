#include <iostream>
#include <winsock2.h>
#include <fstream>

#pragma comment(lib, "ws2_32.lib")

#define SERVER_IP "127.0.0.1"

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

SOCKET create_clientSocket() {
    //1.创建空的socket,(IPv4还是6，什么样的套接字，tcp还是udp）
    SOCKET fd = socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    if (INVALID_SOCKET == fd) {
        //socket() 函数在失败时会返回一个预定义的 INVALID_SOCKET（通常值为-1），
        //而不是一个有效的套接字描述符。，这里是检查 是否成功
        std::cerr <<"Socket failed with error: "<<WSAGetLastError()<<std::endl;
        return INVALID_SOCKET;
    }
    //2.绑定服务器的IP地址和port
    struct sockaddr_in address;
    address.sin_family =AF_INET;
    address.sin_port =htons(1234);
    address.sin_addr.s_addr = inet_addr(SERVER_IP);//绑定服务器ip
    //sin_addr.s_addr 字段用于存储IP地址。
    //inet_addr() 函数：将点分十进制字符串格式的IP地址（如"127.0.0.1"）转换为32位二进制网络字节序的IP地址。
    if (connect(fd, (struct sockaddr *) &address, sizeof(address)) == SOCKET_ERROR) {
        std::cerr << "Connect failed with error: " << WSAGetLastError() << std::endl;
        closesocket(fd);
        return INVALID_SOCKET;
    }
        return fd;
    }

int main()
    {
        init_socket();
        SOCKET Clifd = create_clientSocket();

        char recvBuf[1024] = "";
        int ret = recv(fd,recvBuf,1024,0);
        //ret：函数返回一个整数，表示实际读取的字节数。这个值是后续逻辑判断的关键。
        if (ret == 0) {//对方正常关闭时，ret显示0
            std::cout<<"The server is shut down normally\n";
        }
        else if (ret == SOCKET_ERROR) {
            std::cerr <<"Recv failed with error: "<<WSAGetLastError()<<std::endl;
        }

        closesocket(fd);
        close_socket();
        return 0; // 返回0表示程序成功退出
        }