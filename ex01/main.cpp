#include <cassert>
#include <iostream>

#include "CompositeScalar.hpp"
#include "Data.hpp"
#include "Serializer.hpp"

int main()
{
    std::cout << "------------------------------------" << std::endl;
    {
        Data *data = new Data();
        data->name = "John Doe";
        data->age = 30;

        std::cout << "Original Data - Name: " << data->name
                  << ", Age: " << data->age << std::endl;

        uintptr_t raw = Serializer<Data>::serialize(data);
        assert(raw != 0);
        assert(reinterpret_cast<Data *>(raw) == data);
        std::cout << "Serialized: " << raw << std::endl;

        Data *deserializedData = Serializer<Data>::deserialize(raw);
        assert(deserializedData == data);
        assert(deserializedData->name == data->name);
        assert(deserializedData->age == data->age);
        if (deserializedData)
        {
            std::cout << "Deserialized Data - Name: " << deserializedData->name
                      << ", Age: " << deserializedData->age << std::endl;
        }
        else
        {
            std::cout << "Deserialization failed!" << std::endl;
        }

        delete data;
    }
    std::cout << "------------------------------------" << std::endl;
    {
        char charPtr = 'a';
        int intPtr = 97;
        float floatPtr = 97.0f;
        double doublePtr = 97.0;
        CompositeScalar *scalar =
            new CompositeScalar(0, &charPtr, &intPtr, &floatPtr, &doublePtr);
        std::cout << "char: " << scalar->getCharAsString() << std::endl;
        std::cout << "int: " << scalar->getIntAsString() << std::endl;
        std::cout << "float: " << scalar->getFloatAsString() << std::endl;
        std::cout << "double: " << scalar->getDoubleAsString() << std::endl;

        uintptr_t raw = Serializer<CompositeScalar>::serialize(scalar);
        assert(raw != 0);
        assert(reinterpret_cast<CompositeScalar *>(raw) == scalar);
        std::cout << "Serialized: " << raw << std::endl;

        CompositeScalar *deserializedScalar =
            Serializer<CompositeScalar>::deserialize(raw);
        assert(deserializedScalar == scalar);
        assert(
            deserializedScalar->getCharAsString() == scalar->getCharAsString());
        assert(
            deserializedScalar->getIntAsString() == scalar->getIntAsString());
        assert(deserializedScalar->getFloatAsString() ==
               scalar->getFloatAsString());
        assert(deserializedScalar->getDoubleAsString() ==
               scalar->getDoubleAsString());
        if (deserializedScalar)
        {
            std::cout << "Deserialized char: "
                      << deserializedScalar->getCharAsString() << std::endl;
            std::cout << "Deserialized int: "
                      << deserializedScalar->getIntAsString() << std::endl;
            std::cout << "Deserialized float: "
                      << deserializedScalar->getFloatAsString() << std::endl;
            std::cout << "Deserialized double: "
                      << deserializedScalar->getDoubleAsString() << std::endl;
        }
        else
        {
            std::cout << "Deserialization failed!" << std::endl;
        }

        delete scalar;
    }

    return 0;
}
