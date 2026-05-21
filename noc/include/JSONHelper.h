#ifndef JSON_HELPER_H
#define JSON_HELPER_H

#include <iostream>
#include <string> 
#include <fstream>
#include <map>
#include "nlohmann/json.hpp"

#define JSON_KEY_PATH_SEPARATOR     "/"

using json = nlohmann::json;

class JSONHelper
{
    public:
        JSONHelper(const std::string& jsonString, bool isFilePath = false);

        virtual ~JSONHelper() {};

        template <typename T>
        T getValue(const std::string& key);
      
        bool isAvailable(const std::string& key);

        const json& getObject();

    private:
        json root;
        std::map<std::string, json> jsonKeyValueMap;
        static void initializeJSONKeyValueMap(std::map<std::string, json>& jsonKeyValueMap, json& obj, std::string keyPath);
};


template <typename T>
T JSONHelper::getValue(const std::string& key)
{
    if(isAvailable(key))
    {
        try
        {
            return jsonKeyValueMap[key].get<T>();
        }
        catch(const std::exception& e)
        {
            throw std::runtime_error("Error in fetching value for Key: " + key + ", Message: " +  e.what());
        }
    }
    throw std::runtime_error("Key Not found: " + key);
}

#endif // JSON_HELPER_H
