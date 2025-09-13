#include "CompositeScalar.hpp"

#include <climits>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <sstream>

CompositeScalar::CompositeScalar()
    : _char(0),
      _int(0),
      _float(0.0f),
      _double(0.0),
      _isCharExist(false),
      _isIntExist(false),
      _isFloatExist(false),
      _isDoubleExist(false) {}
CompositeScalar::CompositeScalar(
    const char *c, const int *i, const float *f, const double *d)
    : _char(0),
      _int(0),
      _float(0.0f),
      _double(0.0),
      _isCharExist(false),
      _isIntExist(false),
      _isFloatExist(false),
      _isDoubleExist(false) {
    if (c) {
        _char = *c;
        _isCharExist = true;
    }
    if (i) {
        _int = *i;
        _isIntExist = true;
    }
    if (f) {
        _float = *f;
        _isFloatExist = true;
    }
    if (d) {
        _double = *d;
        _isDoubleExist = true;
    }
}

CompositeScalar::~CompositeScalar() {}

CompositeScalar::CompositeScalar(CompositeScalar const &other)
    : _char(other._char),
      _int(other._int),
      _float(other._float),
      _double(other._double),
      _isCharExist(other._isCharExist),
      _isIntExist(other._isIntExist),
      _isFloatExist(other._isFloatExist),
      _isDoubleExist(other._isDoubleExist) {}

CompositeScalar &CompositeScalar::operator=(CompositeScalar const &other) {
    if (this != &other) {
        _char = other._char;
        _int = other._int;
        _float = other._float;
        _double = other._double;
        _isCharExist = other._isCharExist;
        _isIntExist = other._isIntExist;
        _isFloatExist = other._isFloatExist;
        _isDoubleExist = other._isDoubleExist;
    }
    return *this;
}

const char *CompositeScalar::getChar() const {
    return _isCharExist ? &_char : NULL;
}
const int *CompositeScalar::getInt() const {
    return _isIntExist ? &_int : NULL;
}
const float *CompositeScalar::getFloat() const {
    return _isFloatExist ? &_float : NULL;
}
const double *CompositeScalar::getDouble() const {
    return _isDoubleExist ? &_double : NULL;
}

LiteralType CompositeScalar::getType() const {
    if (_isCharExist && !_isIntExist && !_isFloatExist && !_isDoubleExist)
        return TYPE_CHAR;
    if (!_isCharExist && _isIntExist && !_isFloatExist && !_isDoubleExist)
        return TYPE_INT;
    if (!_isCharExist && !_isIntExist && _isFloatExist && !_isDoubleExist)
        return TYPE_FLOAT;
    if (!_isCharExist && !_isIntExist && !_isFloatExist && _isDoubleExist)
        return TYPE_DOUBLE;
    if (!_isCharExist && !_isIntExist && !_isFloatExist && !_isDoubleExist)
        return TYPE_NULL;
    return TYPE_MULTIPLE;
}

std::string const CompositeScalar::getCharAsString() const {
    if (!_isCharExist)
        return "impossible";
    if (_char >= 32 && _char <= 126) {
        std::string s;
        s = _char;
        return s;
    }
    return "Non displayable";
}

std::string const CompositeScalar::getIntAsString() const {
    if (!_isIntExist)
        return "impossible";
    std::stringstream ss;
    ss << _int;
    return ss.str();
}

std::string const CompositeScalar::getFloatAsString() const {
    if (!_isFloatExist)
        return "impossible";
    std::stringstream ss;
    if (_float <= static_cast<float>(INT_MAX) &&
        _float >= static_cast<float>(INT_MIN) &&
        _float - static_cast<int>(_float) == 0) {
        ss << std::fixed << std::setprecision(1) << _float;
    } else {
        ss << _float;
        if (std::abs(_float - static_cast<int>(_float)) < 0.001 &&
            ss.str().find('e') == std::string::npos)
            ss << ".0";
    }
    ss << "f";
    return ss.str();
}

std::string const CompositeScalar::getDoubleAsString() const {
    if (!_isDoubleExist)
        return "impossible";
    std::stringstream ss;
    if (_double <= static_cast<double>(INT_MAX) &&
        _double >= static_cast<double>(INT_MIN) &&
        _double - static_cast<int>(_double) == 0) {
        ss << std::fixed << std::setprecision(1) << _double;
        return ss.str();
    }
    ss << _double;
    if (std::abs(_double - static_cast<int>(_double)) < 0.001 &&
        ss.str().find('e') == std::string::npos)
        ss << ".0";
    return ss.str();
}
