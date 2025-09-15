#ifndef SERIALIZER_HPP
#define SERIALIZER_HPP

#include <stdint.h>

// static class
template <typename Data>
class Serializer {
   public:
    static uintptr_t serialize(Data *ptr) {
        return reinterpret_cast<uintptr_t>(ptr);
    }
    static Data *deserialize(uintptr_t raw) {
        return reinterpret_cast<Data *>(raw);
    }

   private:
    Serializer();                                    // = delete;
    ~Serializer();                                   // = delete;
    Serializer(Serializer const &other);             // = delete;
    Serializer &operator=(Serializer const &other);  // = delete;
};
// uintptr_t is an unsigned integer type that is capable of storing a data
// pointer. It is defined in the <cstdint> header (or <stdint.h> in C) and is
// part of the C++11 standard and later. This type is particularly useful for
// low-level programming tasks, such as serialization and deserialization of
// pointers, where you need to convert a pointer to an integer type without
// losing information.

#endif /* SERIALIZER_HPP */