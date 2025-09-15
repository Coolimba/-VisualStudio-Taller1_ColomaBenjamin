#include "User.h"
#include <fstream>
#include <sstream>

User::User(int id, const std::string& username, const std::string& email, const std::string& password)
    : id(id), username(username), email(email), password(password) {
}

int User::getId() const {
    return id;
}

std::string User::getUsername() const {
    return username;
}

std::string User::getEmail() const {
    return email;
}

std::string User::getPassword() const {
    return password;
}

std::vector<User> User::readUsers(const std::string& nombreArchivo) {
    std::vector<User> usuarios;
    std::ifstream archivo(nombreArchivo);
    std::string linea;
    std::getline(archivo, linea);
    while (std::getline(archivo, linea)) {
        std::istringstream iss(linea);
        std::string idStr, username, email, password;

        if (std::getline(iss, idStr, ',') &&
            std::getline(iss, username, ',') &&
            std::getline(iss, email, ',') &&
            std::getline(iss, password, ',')) {
            int id = std::stoi(idStr);
            usuarios.emplace_back(id, username, email, password);
        }
    }
    return usuarios;
}