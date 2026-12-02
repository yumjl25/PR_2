#include "requesthandler.hpp"
#include "jsonparser.hpp"

using namespace std;

string RequestHandler::createResponse(bool success, const string& message, int count, const JsonValue* data){
    JsonValue response;
    response.setObject();

    JsonValue* status = new JsonValue();
    status->setKey("status");
    status->setString(success ? "success" : "error");
    response.addChild(status);

    JsonValue* msg = new JsonValue();
    msg->setKey("message");
    msg->setString(message);
    response.addChild(msg);

    JsonValue* result = new JsonValue();
    result->setArray();

    if (data != nullptr){
        if (!result->copyFrom(data)){
            delete result;
            return "";
        }
    }

    result->setKey("data");
    response.addChild(result);

    JsonValue* counter = new JsonValue();
    counter->setKey("count");
    counter->setInt(count);
    response.addChild(counter);

    return JsonParser::stringify(&response);
}

string RequestHandler::handleRequest(const string& request){
    JsonValue* root = JsonParser::parse(request);
    if (root == nullptr){
        return createResponse(false, "Invalid JSON");
    }

    if (root->getType() != JSON_OBJECT){
        delete root;
        return createResponse(false, "Request must be an object");
    }

    JsonValue* database = root->find("database");
    JsonValue* collection = root->find("collection");
    JsonValue* operation = root->find("operation");

    if (database == nullptr || database->getType() != JSON_STRING || database->getValue().empty()){
        delete root;
        return createResponse(false, "Invalid database");
    }

    if (collection == nullptr || collection->getType() != JSON_STRING || collection->getValue().empty()){
        delete root;
        return createResponse(false, "Invalid collection");
    }

    if (operation == nullptr || operation->getType() != JSON_STRING || operation->getValue().empty()){
        delete root;
        return createResponse(false, "Invalid operation");
    }

    string op = operation->getValue();
    string response;

    if (op == "insert"){
        JsonValue* data = root->find("data");
        if (data == nullptr || data->getType() != JSON_ARRAY){
            response = createResponse(false, "Invalid insert data");
        }else{
            response = createResponse(true, "Insert request accepted");
        }
    }else if (op == "find" || op == "delete" || op == "update"){
        JsonValue* query = root->find("query");
        if (query == nullptr || query->getType() != JSON_OBJECT){
            response = createResponse(false, "Invalid query");
        }else{
            response = createResponse(true, op + " request accepted");
        }
    }else{
        response = createResponse(false, "Unknown operation");
    }
    delete root;
    return response;
}