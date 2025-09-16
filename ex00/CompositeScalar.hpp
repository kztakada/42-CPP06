#ifndef COMPOSITESCALAR_HPP
#define COMPOSITESCALAR_HPP

#include <string>
#include <limits>

enum LiteralType
{
    TYPE_CHAR,
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_MULTIPLE,
    TYPE_NULL
};

class CompositeScalar
{
public:
    CompositeScalar();
    CompositeScalar(const size_t decimalPlaces, const char *c, const int *i,
                    const float *f, const double *d);
    ~CompositeScalar();
    CompositeScalar(CompositeScalar const &other);
    CompositeScalar &operator=(CompositeScalar const &other);

    const char *getChar() const;
    const int *getInt() const;
    const float *getFloat() const;
    const double *getDouble() const;
    size_t getDecimalPlaces() const;

    std::string const getCharAsString() const;
    std::string const getIntAsString() const;
    std::string const getFloatAsString() const;
    std::string const getDoubleAsString() const;

    LiteralType getType() const;

    static size_t countDecimalPlaces(const std::string &s);

private:
    char _char;
    int _int;
    float _float;
    double _double;
    size_t _decimalPlaces; // max decimal places from input literals

    bool _isCharExist;
    bool _isIntExist;
    bool _isFloatExist;
    bool _isDoubleExist;

    // Helper functions
    std::string formatDecimalString(const std::string &s, bool isSpecial) const;
};

template <typename T>
bool isInf(const T value)
{
    return (value == std::numeric_limits<T>::infinity() ||
            value == -std::numeric_limits<T>::infinity());
}

template <typename T>
bool isNan(const T value)
{
    return value != value;
}

template <typename T>
bool isSpecial(const T value)
{
    return isNan(value) || isInf(value);
}

template <typename T>
bool isOnlyUnderPoint(const T value)
{
    if (value > 0)
        return value < static_cast<T>(0.0001);
    return value > static_cast<T>(-0.0001);
}

#endif /* COMPOSITESCALAR_HPP */
