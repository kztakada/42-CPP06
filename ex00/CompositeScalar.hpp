#ifndef COMPOSITESCALAR_HPP
#define COMPOSITESCALAR_HPP

#include <string>

enum LiteralType {
    TYPE_CHAR,
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_MULTIPLE,
    TYPE_NULL
};

class CompositeScalar {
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
    size_t _decimalPlaces;  // 小数点以下の有効桁数

    bool _isCharExist;
    bool _isIntExist;
    bool _isFloatExist;
    bool _isDoubleExist;

    // Helper functions
    std::string formatDecimalString(const std::string &s, bool isSpecial) const;
};

#endif /* COMPOSITESCALAR_HPP */
