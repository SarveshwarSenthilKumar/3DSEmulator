#ifndef ROM_LOADER_H
#define ROM_LOADER_H

#include <string>
#include <vector>
#include <cstdint>

class ROMLoader {
public:
    ROMLoader();
    ~ROMLoader();
    
    bool loadROM(const std::string& path, std::vector<uint8_t>& buffer);

private:
    // ROM parsing functions
    bool validateHeader(const std::vector<uint8_t>& buffer);
    void parseNCSDHeader(const std::vector<uint8_t>& buffer);
    void parseExHeader(const std::vector<uint8_t>& buffer);
};

#endif // ROM_LOADER_H
