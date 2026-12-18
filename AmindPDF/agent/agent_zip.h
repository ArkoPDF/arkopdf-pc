#pragma once

#include <string>
#include <vector>








namespace AgentZip
{
    struct Entry
    {
        std::string name;
        std::string data;
        Entry() {}
        Entry(const std::string& n, const std::string& d) : name(n), data(d) {}
    };

    void Append16(std::vector<unsigned char>& buf, unsigned int v);
    void Append32(std::vector<unsigned char>& buf, unsigned long v);
    unsigned long Crc32(const unsigned char* pData, size_t nLen);
    unsigned long Crc32Begin();
    unsigned long Crc32Update(unsigned long crc, const unsigned char* pData, size_t nLen);
    unsigned long Crc32End(unsigned long crc);
    void DosTimeDate(unsigned int& nTime, unsigned int& nDate);

    
    std::vector<unsigned char> BuildStored(const std::vector<Entry>& entries);
}
