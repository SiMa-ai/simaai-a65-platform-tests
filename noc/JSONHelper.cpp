#include "JSONHelper.h"
#include <sstream>
#include <exception>
#include <filesystem>
#include <fstream>

JSONHelper::JSONHelper(const std::string& jsonString, bool isFilePath)
{
    try
    {
        if(isFilePath)
        {
            std::filesystem::path filePath = jsonString;
            if(std::filesystem::exists(filePath))
            {
                std::ifstream fileStream(filePath);
                root = json::parse(fileStream);
            }
            else
            {
                std::stringstream ss;
                ss << "File does not exist at path: " << jsonString;
                throw std::runtime_error(ss.str());
            }
        }
        else
        {
            root = json::parse(jsonString);
        }
        initializeJSONKeyValueMap(jsonKeyValueMap, root, "");
    }
    catch(const std::exception& e)
    {
        throw std::runtime_error(std::string("Error in parsing json data. Message: ") +  e.what());
    }
    
}

bool JSONHelper::isAvailable(const std::string& key)
{
    if(jsonKeyValueMap.find(key) != jsonKeyValueMap.end())
    {
        return true;
    }
    return false;
}

const json& JSONHelper::getObject()
{
    return root;
}

void JSONHelper::initializeJSONKeyValueMap(std::map<std::string, json>& jsonKeyValueMap, json& obj, std::string keyPath)
{
    if(!obj.is_object() && !obj.is_array())
    {
        jsonKeyValueMap[keyPath] = obj;
        return;
    }

    if(obj.is_object())
    {
        for(auto it = obj.begin(); it!= obj.end(); it++)
        {
            std::string newKeyPath = keyPath + JSON_KEY_PATH_SEPARATOR + it.key();
            jsonKeyValueMap[newKeyPath] = it.value();
            if(it.value().is_array())
            {
                for(int index = 0; index < it.value().size(); index++)
                {
                    std::stringstream ss;
                    ss << newKeyPath << "[" << index << "]";
                    initializeJSONKeyValueMap(jsonKeyValueMap, it.value()[index], ss.str());
                }
            }
            else if(it.value().is_object())
            {
                initializeJSONKeyValueMap(jsonKeyValueMap, it.value(), newKeyPath);
            }
        }
    }
    else if(obj.is_array())
    {
        for(int index = 0; index < obj.size(); index++)
        {
            std::stringstream ss;
            ss << keyPath << JSON_KEY_PATH_SEPARATOR << "[" << index << "]";
            jsonKeyValueMap[ss.str()] = obj[index];
            initializeJSONKeyValueMap(jsonKeyValueMap, obj[index], ss.str());
        }
    }
}

// void JSONHelper::initializeJSONKeyValueMap(std::map<std::string, json>& jsonKeyValueMap, json& obj, std::string keyPath)
// {
//     if(!obj.is_object())
//     {
//         jsonKeyValueMap[keyPath] = obj;
//         return;
//     }
//     for(auto it = obj.begin(); it!= obj.end(); it++)
//     {
//         std::string newKeyPath = keyPath + JSON_KEY_PATH_SEPARATOR + it.key();
//         jsonKeyValueMap[newKeyPath] = it.value();
//         if(it.value().is_array())
//         {
//             for(int index = 0; index < it.value().size(); index++)
//             {
//               std::stringstream ss;
//               ss << newKeyPath << "[" << index << "]";
//               initializeJSONKeyValueMap(jsonKeyValueMap, it.value()[index], ss.str());
//             }
//         }
//         else if(it.value().is_object())
//         {
//             initializeJSONKeyValueMap(jsonKeyValueMap, it.value(), newKeyPath);
//         }
//     }
// }
