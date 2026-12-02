#ifndef REQUESTHANDLER_HPP
#define REQUESTHANDLER_HPP

#include <string>
#include "document.hpp"

class RequestHandler{
private:
    std::string createResponse(bool success, const std::string& message, int count = 0, const JsonValue* data = nullptr);
public:
    std::string handleRequest(const std::string& request);
};

#endif