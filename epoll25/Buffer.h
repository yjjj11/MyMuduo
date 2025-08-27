#pragma once
#include<string>
#include<iostream>
#include <cstdint>
#include<cstring>
class Buffer
{
private:
    std::string buf_;
    const uint64_t sep_;//分割府
public:
    Buffer(uint64_t sep=1);
    ~Buffer();

    void append(const char*data,size_t size);
    void appendwithsep(const char* data,size_t size);
    size_t size();
    const char* data();         //返回buf的首地址
    void clear();     
    void erase(size_t pos,size_t nn);  


    bool pickmessage(std::string& ss);
};