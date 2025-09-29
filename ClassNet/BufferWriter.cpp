#include "BufferWriter.hpp"
#include <cstring>
#include <error.h>
#include <errno.h>
bool BufferWriter::Append(std::shared_ptr<char> data, uint32_t size, uint32_t index)
{

    if(size<index){
        return false;
    }
    if(buffer_.size()>=max_queue_length_){
        return false;
    }
    Packet packet = Packet{data,size,index};
    buffer_.emplace(std::move(packet));
    return true;
}

bool BufferWriter::Append(const char *data, uint32_t size, uint32_t index)
{
    if(size<index){
        return false;
    }
    if(buffer_.size()>=max_queue_length_){
        return false;
    }

    // Packet packet;
    // packet.data.reset(new char[size],std::default_delete<char[]>());
    // memcpy(packet.data.get(),data,size);
    // packet.size = size,packet.writeIndex = index;
    // buffer_.emplace(std::move(packet));



    //定义析构函数，防止delete p
    std::shared_ptr<char> ptr(new char[size], [](char* p) { delete[] p; });
    memcpy(ptr.get(),data,size);
    Packet packet = Packet{ptr,size,index};
    buffer_.emplace(std::move(packet));
    return true;
}

int BufferWriter::Send(int sockfd)
{
    int ret = 0;
    while(true){
        if(buffer_.empty())
            break;
        Packet &packet = buffer_.front();
        ret  = send(sockfd,packet.data.get()+packet.writeIndex
        ,packet.size-packet.writeIndex,0);
        if(ret>0){
            packet.writeIndex+=ret;
            //发送完毕
            if(packet.writeIndex == packet.size){
                buffer_.pop();
                continue;
            }
        }else if(ret<0){
            if(errno==EINTR||errno==EAGAIN){
                ret  = 0;
            }
            break;
        }
    }
    return ret;
}
