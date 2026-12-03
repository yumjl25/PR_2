#include "requesthandler.hpp"
#include "jsonparser.hpp"


using namespace std;

RequestHandler::RequestHandler(Schema* schema, Storage* storage) : schema(schema), storage(storage) {}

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

    if (database->getValue() != schema->getName()){
        delete root;
        return createResponse(false, "Database not found");
    }

    if (schema->findCollection(collection->getValue()) == nullptr){
        delete root;
        return createResponse(false, "Collection not found");
    }

    string op = operation->getValue();
    string collectionName = collection->getValue();
    string response;

    if (op == "insert"){
        JsonValue* data = root->find("data");
        if (data == nullptr || data->getType() != JSON_ARRAY){
            response = createResponse(false, "Invalid insert data");
        }else{
            int expectedCount = 0;
            JsonValue* current = data->getChild();
            while (current != nullptr){
                expectedCount++;
                current = current->getNext();

                int inserted = storage->insertMany(collectionName, data);

                if (inserted < 0){
                    response = createResponse(false, "Insert failde");
                }
                else if (inserted != expectedCount){
                    response = createResponse(false, "Incomlete insert", inserted);
                }
                else{
                    response = createResponse(true, "Documents inserted", inserted);
                }
            }
        }
    }else if (op == "delete"){
        JsonValue* query = root->find("query");
        if (query == nullptr || query->getType() != JSON_OBJECT){
            response = createResponse(false, "Invalid query");
        }else{
            int deleted = storage->deleteMany(collectionName, query);

            if (deleted < 0){
                response = createResponse(false, "Delete failed");
            }else{
                response = createResponse(true, "Documents deleted", deleted);
            }
        }
    }else if (op == "update"){
        JsonValue* query = root->find("query");
        JsonValue* update = root->find("update");

        if (query == nullptr || query->getType() != JSON_OBJECT){
            response = createResponse(false, "Invalid query");
        }else if (update == nullptr || update->getType() != JSON_OBJECT){
            response = createResponse(false, "Invalid update");
        }
        else{
            int updated = storage->updateMany(collectionName, query, update);

            if (updated < 0){
                response = createResponse(false, "Update failed");
            }else{
                response = createResponse(true, "Documents updated", updated);
            }
        }
    }else if (op == "find"){
        JsonValue* query = root->find("query");

        if (query == nullptr || query->getType() != JSON_OBJECT){
            response = createResponse(false, "Invalid query");
        }
        else{
            response = createResponse(true, "Find request accepted");
        }
    }else{
        response = createResponse(false, "Unknown operation");
    }

    delete root;
    return response;
}