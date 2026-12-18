#include "pch.h"
#include "agent_zip.h"

namespace AgentZip
{

void Append16(std::vector<unsigned char>& buf, unsigned int v)
{
    buf.push_back((unsigned char)(v & 0xFF));
    buf.push_back((unsigned char)((v >> 8) & 0xFF));
}

void Append32(std::vector<unsigned char>& buf, unsigned long v)
{
    buf.push_back((unsigned char)(v & 0xFF));
    buf.push_back((unsigned char)((v >> 8) & 0xFF));
    buf.push_back((unsigned char)((v >> 16) & 0xFF));
    buf.push_back((unsigned char)((v >> 24) & 0xFF));
}

namespace
{
unsigned long* _CrcTable()
{
    static unsigned long s_table[256];
    static bool s_init = false;
    if (!s_init)
    {
        for (unsigned long i = 0; i < 256; ++i)
        {
            unsigned long c = i;
            for (int k = 0; k < 8; ++k)
                c = (c & 1) ? (0xEDB88320UL ^ (c >> 1)) : (c >> 1);
            s_table[i] = c;
        }
        s_init = true;
    }
    return s_table;
}
}

unsigned long Crc32Begin()
{
    return 0xFFFFFFFFUL;
}

unsigned long Crc32Update(unsigned long crc, const unsigned char* pData, size_t nLen)
{
    const unsigned long* pTable = _CrcTable();
    for (size_t i = 0; i < nLen; ++i)
        crc = pTable[(crc ^ pData[i]) & 0xFF] ^ (crc >> 8);
    return crc;
}

unsigned long Crc32End(unsigned long crc)
{
    return crc ^ 0xFFFFFFFFUL;
}

unsigned long Crc32(const unsigned char* pData, size_t nLen)
{
    return Crc32End(Crc32Update(Crc32Begin(), pData, nLen));
}

void DosTimeDate(unsigned int& nTime, unsigned int& nDate)
{
    SYSTEMTIME st;
    GetLocalTime(&st);
    nTime = (unsigned int)(((st.wHour & 0x1F) << 11) |
                           ((st.wMinute & 0x3F) << 5) |
                           ((st.wSecond / 2) & 0x1F));
    nDate = (unsigned int)((((st.wYear - 1980) & 0x7F) << 9) |
                           ((st.wMonth & 0x0F) << 5) |
                           (st.wDay & 0x1F));
}

std::vector<unsigned char> BuildStored(const std::vector<Entry>& entries)
{
    unsigned int dosTime = 0;
    unsigned int dosDate = 0;
    DosTimeDate(dosTime, dosDate);

    std::vector<unsigned char> out;
    std::vector<unsigned long> offsets;

    for (size_t i = 0; i < entries.size(); ++i)
    {
        const Entry& e = entries[i];
        const unsigned long crc =
            Crc32((const unsigned char*)e.data.data(), e.data.size());
        offsets.push_back((unsigned long)out.size());

        Append32(out, 0x04034b50UL);          
        Append16(out, 20);                    
        Append16(out, 0x0800);                
        Append16(out, 0);                     
        Append16(out, dosTime);
        Append16(out, dosDate);
        Append32(out, crc);
        Append32(out, (unsigned long)e.data.size());
        Append32(out, (unsigned long)e.data.size());
        Append16(out, (unsigned int)e.name.size());
        Append16(out, 0);                     
        out.insert(out.end(), e.name.begin(), e.name.end());
        out.insert(out.end(), e.data.begin(), e.data.end());
    }

    const unsigned long cdOffset = (unsigned long)out.size();
    for (size_t i = 0; i < entries.size(); ++i)
    {
        const Entry& e = entries[i];
        const unsigned long crc =
            Crc32((const unsigned char*)e.data.data(), e.data.size());

        Append32(out, 0x02014b50UL);          
        Append16(out, 20);                    
        Append16(out, 20);                    
        Append16(out, 0x0800);
        Append16(out, 0);
        Append16(out, dosTime);
        Append16(out, dosDate);
        Append32(out, crc);
        Append32(out, (unsigned long)e.data.size());
        Append32(out, (unsigned long)e.data.size());
        Append16(out, (unsigned int)e.name.size());
        Append16(out, 0);                     
        Append16(out, 0);                     
        Append16(out, 0);                     
        Append16(out, 0);                     
        Append32(out, 0);                     
        Append32(out, offsets[i]);
        out.insert(out.end(), e.name.begin(), e.name.end());
    }

    const unsigned long cdSize = (unsigned long)out.size() - cdOffset;
    Append32(out, 0x06054b50UL);              
    Append16(out, 0);
    Append16(out, 0);
    Append16(out, (unsigned int)entries.size());
    Append16(out, (unsigned int)entries.size());
    Append32(out, cdSize);
    Append32(out, cdOffset);
    Append16(out, 0);
    return out;
}

} 
