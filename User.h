#pragma once
#include <string>
#include <vector>

class User {
public:
    User(int id, const std::string& username, const std::string& email, const std::string& password);
    static std::vector<User> readUsers(const std::string& nombreArchivo);

    int getId() const;
    std::string getUsername() const;
    std::string getEmail() const;
    std::string getPassword() const;

private:
    int id;
    std::string username;
    std::string email;
    std::string password;
};