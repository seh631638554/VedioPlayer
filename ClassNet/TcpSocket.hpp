#include <string>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <cstring>
class SocketUtil
{
public:
    static void SetNonBlock(int sockfd);
    static void SetBlock(int sockfd);
    static void SetReuseAddr(int sockfd);
    static void SetReusePort(int sockfd);
    static void SetKeepAlive(int sockfd);
    static void SetSendBufSize(int sockfd, int size);
    static void SetRecvBufSize(int sockfd, int size);
};
class TcpSocket
{
public:
    TcpSocket();
    virtual ~TcpSocket();

    int Create();
    bool Bind(std::string ip, short port);
    bool Listen(int backlog);
    int  Accept();
    void Close();
    void ShutdownWrite();
    int GetSocket() const { return sockfd_; }
private:
    int sockfd_ = -1;
};