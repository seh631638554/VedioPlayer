#include "TcpSocket.hpp"

void SocketUtil::SetNonBlock(int sockfd)
{
    int flags = fcntl(sockfd,F_GETFL,0);
    fcntl(sockfd,F_SETFL,flags|O_NONBLOCK);
}

void SocketUtil::SetBlock(int sockfd)
{
    ;
}


//addr reuse
void SocketUtil::SetReuseAddr(int sockfd)
{   
    int on = 1;
    setsockopt(sockfd,SOL_SOCKET,SO_REUSEADDR,(const void *)&on,sizeof(on));
}

// port resue
void SocketUtil::SetReusePort(int sockfd)
{
    int on = 1;
    setsockopt(sockfd,SOL_SOCKET,SO_REUSEPORT,(const void *)&on,sizeof(on));
}

//传输层长连接，兜底处理
void SocketUtil::SetKeepAlive(int sockfd)
{
    int on = 1;
    setsockopt(sockfd,SOL_SOCKET,SO_KEEPALIVE,(const void *)&on,sizeof(on));
}

//设置内核缓存区大小
void SocketUtil::SetSendBufSize(int sockfd, int size)
{
    setsockopt(sockfd,SOL_SOCKET,SO_SNDBUF,(const void *)&size,sizeof(size));
}

void SocketUtil::SetRecvBufSize(int sockfd, int size)
{
    setsockopt(sockfd,SOL_SOCKET,SO_RCVBUF,(const void *)&size,sizeof(size));
}

TcpSocket::TcpSocket()
{
}

TcpSocket::~TcpSocket()
{
}

int TcpSocket::Create(){
    sockfd_ = socket(AF_INET,SOCK_STREAM,0);
    return sockfd_;
}

bool TcpSocket::Bind(std::string ip, short port)
{
    if(sockfd_==-1){
        return false;
    }
    struct sockaddr_in addr;
    memset(&addr,0,sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip.c_str());
    int ret = bind(sockfd_,(struct sockaddr*)&addr,sizeof(addr));
    // if(ret)
    // return false;
    return ret!=-1;
}

bool TcpSocket::Listen(int backlog)
{
    if(sockfd_ == -1){
        return false;
    }
    int ret = listen(sockfd_,backlog);
    return ret !=-1;
    // return false;
}

int TcpSocket::Accept()
{
    struct sockaddr_in addr;
    memset(&addr,0,sizeof(addr));
    socklen_t addrlen = sizeof(addr);
    return accept(sockfd_,(struct sockaddr*)&addr,&addrlen);
    // return 0;
}
void TcpSocket::Close(){
    if(sockfd_ == -1)   return;
    close(sockfd_);
}

void TcpSocket::ShutdownWrite(){
    if(sockfd_ ==-1)    return;
    shutdown(sockfd_,SHUT_WR);
}
