#include "BufferReader.hpp"

BufferReader::BufferReader(uint32_t initial_size)
{
    buffer_.resize(initial_size);
    reader_index_ = writer_index_ = 0;
}

BufferReader::~BufferReader()
{
    buffer_.clear();
    reader_index_ = writer_index_ = 0;
}

int BufferReader::Read(int sockfd)
{
    uint32_t size = WritableBytes();
    //kuorong
    if(size<MAX_BYTES_PER_READ){
        uint32_t bufferReadSize = buffer_.size();
        if(bufferReadSize > MAX_BUFFER_SIZE)
            return 0;
        buffer_.resize(bufferReadSize+MAX_BYTES_PER_READ);
    }

    int byteRead = recv(sockfd,(void *)BeginWrite(),MAX_BYTES_PER_READ,0);
    if(byteRead)

    return 0;
}

uint32_t BufferReader::ReadAll(std::string &data)
{
    uint32_t size = ReadableBytes();
    if(size > 0){
        data.assign(Peek(),size);
        writer_index_ = reader_index_ = 0;
    }
    return 0;
}
