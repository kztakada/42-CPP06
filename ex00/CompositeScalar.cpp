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

CompositeScalar::CompositeScalar(const size_t decimalPlaces, const char *c,
    const int *i, const float *f, const double *d)
    : _char(0),
      _int(0),
      _float(0.0f),
      _double(0.0),
      _decimalPlaces(decimalPlaces),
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

size_t CompositeScalar::getDecimalPlaces() const {
    if (getType() == TYPE_FLOAT) {
        std::stringstream ss;
        ss << _float;
        size_t decimalPlaces = countDecimalPlaces(ss.str());
        return decimalPlaces > _decimalPlaces ? decimalPlaces : _decimalPlaces;
    }
    if (getType() == TYPE_DOUBLE) {
        std::stringstream ss;
        ss << _double;
        size_t decimalPlaces = countDecimalPlaces(ss.str());
        return decimalPlaces > _decimalPlaces ? decimalPlaces : _decimalPlaces;
    }
    if (getType() == TYPE_INT || getType() == TYPE_CHAR ||
        getType() == TYPE_NULL) {
        return 0;
    }
    // TYPE_MULTIPLE
    return _decimalPlaces;
}

static bool hasPoint(const std::string &s) {
    return s.find('.') != std::string::npos;
}

static bool isScientific(const std::string &s) {
    return s.find('e') != std::string::npos || s.find('E') != std::string::npos;
}

static bool isOnlyUnderPoint(const float f) {
    if (f > 0.0f)
        return f < 0.0001f;
    return f > -0.0001f;
}

static bool isSpecialFloat(const float f) {
    return std::isnan(f) || std::isinf(f);
}

// float is ensured to have 6 digits precision, 9 digits is unreliable
std::string const CompositeScalar::getFloatAsString() const {
    if (!_isFloatExist)
        return "impossible";
    size_t precision = _decimalPlaces > 6 ? 6 : _decimalPlaces;

    std::stringstream ss;
    ss << _float;
    if (!isScientific(ss.str())) {
        ss.str("");
        ss << std::fixed << std::setprecision(precision) << _float;
    }
    if (_float <= static_cast<float>(INT_MAX) &&
        _float >= static_cast<float>(INT_MIN) && isScientific(ss.str()) &&
        !isOnlyUnderPoint(_float)) {
        ss.str("");
        ss << std::fixed << std::setprecision(precision) << _float;
    }
    std::string s = ss.str();
    if (!isScientific(s) && hasPoint(s)) {
        while (s.length() > 2 && s[s.length() - 1] == '0' &&
               s[s.length() - 2] != '.') {
            s = s.substr(0, s.length() - 1);
        }
        if (_decimalPlaces > 0) {
            size_t pointPos = s.find('.');
            if (pointPos != std::string::npos &&
                s.length() > pointPos + 1 + _decimalPlaces) {
                s = s.substr(0, pointPos + 1 + _decimalPlaces);
            }
        }
        if (_decimalPlaces == 0) {
            size_t pointPos = s.find('.');
            if (pointPos != std::string::npos) {
                s = s.substr(0, pointPos);
                s += ".0";
            }
        }
    }
    if (!isScientific(s) && !hasPoint(s) && !isSpecialFloat(_float))
        s += ".0";
    if (isScientific(s)) {
        size_t pointPos = s.find('.');
        size_t ePos = s.find('e');
        if (ePos == std::string::npos)
            ePos = s.find('E');
        if (pointPos != std::string::npos && ePos != std::string::npos &&
            ePos > pointPos) {
            if (ePos > pointPos + 1 + _decimalPlaces) {
                s = s.substr(0, pointPos + 1 + _decimalPlaces) + s.substr(ePos);
            }
        }
    }
    s += "f";
    return s;
}

static bool isOnlyUnderPoint(const double d) {
    if (d > 0.0f)
        return d < 0.0001f;
    return d > -0.0001f;
}

static bool isSpecialDouble(const double d) {
    return std::isnan(d) || std::isinf(d);
}

// double is ensured to have 15 digits precision, 17 digits is unreliable
std::string const CompositeScalar::getDoubleAsString() const {
    if (!_isDoubleExist)
        return "impossible";
    size_t precision = _decimalPlaces > 15 ? 15 : _decimalPlaces;

    std::stringstream ss;
    ss << _double;
    if (!isScientific(ss.str())) {
        ss.str("");
        ss << std::fixed << std::setprecision(precision) << _double;
    }
    if (_double <= static_cast<double>(INT_MAX) &&
        _double >= static_cast<double>(INT_MIN) && isScientific(ss.str()) &&
        !isOnlyUnderPoint(_double)) {
        ss.str("");
        ss << std::fixed << std::setprecision(precision) << _double;
    }
    std::string s = ss.str();
    if (!isScientific(s) && hasPoint(s)) {
        while (s.length() > 2 && s[s.length() - 1] == '0' &&
               s[s.length() - 2] != '.') {
            s = s.substr(0, s.length() - 1);
        }
        if (_decimalPlaces > 0) {
            size_t pointPos = s.find('.');
            if (pointPos != std::string::npos &&
                s.length() > pointPos + 1 + _decimalPlaces) {
                s = s.substr(0, pointPos + 1 + _decimalPlaces);
            }
        }
        if (_decimalPlaces == 0) {
            size_t pointPos = s.find('.');
            if (pointPos != std::string::npos) {
                s = s.substr(0, pointPos);
                s += ".0";
            }
        }
    }
    if (!isScientific(s) && !hasPoint(s) && !isSpecialDouble(_double))
        s += ".0";
    if (isScientific(s)) {
        size_t pointPos = s.find('.');
        size_t ePos = s.find('e');
        if (ePos == std::string::npos)
            ePos = s.find('E');
        if (pointPos != std::string::npos && ePos != std::string::npos &&
            ePos > pointPos) {
            if (ePos > pointPos + 1 + _decimalPlaces) {
                s = s.substr(0, pointPos + 1 + _decimalPlaces) + s.substr(ePos);
            }
        }
    }
    return s;
}

size_t CompositeScalar::countDecimalPlaces(const std::string &s) {
    size_t pointPos = s.find('.');
    if (pointPos == std::string::npos)
        return 0;
    size_t ePos = s.find('e');
    if (ePos == std::string::npos)
        ePos = s.find('E');
    if (ePos != std::string::npos && ePos > pointPos)
        return ePos - pointPos - 1;
    size_t fPos = s.find('f');
    if (fPos == std::string::npos)
        return s.length() - pointPos - 1;
    return fPos - pointPos - 1;
}
