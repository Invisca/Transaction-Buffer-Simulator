#ifndef REGISTER_FILE_H
#define REGISTER_FILE_H

#include <string>
#include <vector>

class RegisterFile {
public:
    RegisterFile();

    void write(const std::string& name, int value);
    int read(const std::string& name) const;
    bool exists(const std::string& name) const;
    std::string toString() const;

private:
    std::vector<std::string> registerOrder;
    std::vector<int> registerValues;

    int findRegisterIndex(const std::string& name) const;
};

#endif
