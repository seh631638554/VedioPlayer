#ifndef BUFFER_READER_H
#define BUFFER_READER_H
#include <cstdio>
#include <cstdint>
#include <vector>
#include <string>
#include <sys/socket.h>
#endif

class BufferReader
{
public:	
	BufferReader(uint32_t initial_size = 2048);
	virtual ~BufferReader();

	uint32_t ReadableBytes() const
	{ return (uint32_t)(writer_index_ - reader_index_); }

	uint32_t WritableBytes() const
	{  return (uint32_t)(buffer_.size() - writer_index_); }

	char* Peek() 
	{ return Begin() + reader_index_; }

	const char* Peek() const
	{ return Begin() + reader_index_; }
	void RetrieveAll()  { 
		writer_index_ = 0; 
		reader_index_ = 0; 
	}
	void Retrieve(size_t len) {
		if (len <= ReadableBytes()) {
			reader_index_ += len;
			if(reader_index_ == writer_index_) {
				reader_index_ = 0;
				writer_index_ = 0;
			}
		}
		else {
			RetrieveAll();
		}
	}
	int Read(int sockfd);
	uint32_t ReadAll(std::string& data);
	uint32_t Size() const 
	{ return (uint32_t)buffer_.size(); }
private:
	char* Begin()
	{ return &*buffer_.begin(); }

	const char* Begin() const
	{ return &*buffer_.begin(); }

	char* beginWrite()
	{ return Begin() + writer_index_; }

	const char* BeginWrite() const
	{ return Begin() + writer_index_; }

	std::vector<char> buffer_;
	size_t reader_index_ = 0;
	size_t writer_index_ = 0;
	static const uint32_t MAX_BYTES_PER_READ = 4096;
	static const uint32_t MAX_BUFFER_SIZE = 1024 * 100000;
};