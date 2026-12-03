#include "server.hpp"
#include "schema.hpp"
#include "storage.hpp"
#include <iostream>

using namespace std;

int main() {
    Schema schema;
    if (!schema.loadFromFile("schema.json")){
        cerr << "Schema loading error" << endl;
        return 1;
    }

    schema.createDirectories();

    Storage storage(&schema);

    Server server(8080, &schema, &storage);

    if (!server.start()){
        return 1;
    }

    server.run();

    return 0;
}