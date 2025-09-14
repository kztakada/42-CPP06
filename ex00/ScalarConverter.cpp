#include "ScalarConverter.hpp"

#include <cerrno>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <limits>

bool ScalarConverter::isCharLiteral(const std::string &literal) {
    return (literal.length() == 1 && !std::isdigit(literal[0]));
}

bool ScalarConverter::isIntLiteral(const std::string &literal, int *out) {
    if (literal.empty() || literal.find('.') != std::string::npos ||
        literal.find('f') != std::string::npos)
        return false;

    char *endptr = NULL;
    errno = 0;
    long val = strtol(literal.c_str(), &endptr, 10);

    // 変換エラーのチェック
    if (errno == ERANGE || val < INT_MIN || val > INT_MAX) {
        if (*endptr != '\0')
            return false;
        throw ConversionException("Error: integer overflow");
    }

    // 全ての文字が変換されたかチェック
    // 数字以外の文字が含まれていないかチェック
    if (*endptr != '\0')
        return false;

    *out = static_cast<int>(val);
    return true;
}

static const std::string SPECIAL_STR_FLOAT[] = {
    "nanf",
    "+inff",
    "-inff",
    "inff",
};

bool ScalarConverter::isFloatLiteral(const std::string &literal, float *out) {
    if (literal.empty())
        return false;

    for (size_t i = 0;
        i < sizeof(SPECIAL_STR_FLOAT) / sizeof(SPECIAL_STR_FLOAT[0]); i++) {
        if (literal == SPECIAL_STR_FLOAT[i]) {
            *out = strtof(literal.c_str(), NULL);
            return true;
        }
    }

    char *endptr = NULL;
    errno = 0;
    float val = strtof(literal.c_str(), &endptr);

    // 変換エラーのチェック
    if (errno == ERANGE) {
        if (*endptr == '\0')
            return false;
        throw ConversionException("Error: float overflow");
    }
    // 全ての文字が変換されたかチェック
    // 数字以外の文字が含まれていないかチェック
    if (*endptr != '\0' && !(*endptr == 'f' && *(endptr + 1) == '\0'))
        return false;

    *out = val;
    return true;
}

static const std::string SPECIAL_STR_DOUBLE[] = {
    "nan",
    "+inf",
    "-inf",
    "inf",
};

bool ScalarConverter::isDoubleLiteral(const std::string &literal, double *out) {
    if (literal.empty())
        return false;

    for (size_t i = 0;
        i < sizeof(SPECIAL_STR_DOUBLE) / sizeof(SPECIAL_STR_DOUBLE[0]); i++) {
        if (literal == SPECIAL_STR_DOUBLE[i]) {
            *out = strtod(literal.c_str(), NULL);
            return true;
        }
    }

    char *endptr = NULL;
    errno = 0;
    double val = strtod(literal.c_str(), &endptr);

    // 変換エラーのチェック
    if (errno == ERANGE) {
        if (*endptr != '\0')
            return false;
        throw ConversionException("Error: double overflow");
    }

    // 全ての文字が変換されたかチェック
    // 数字以外の文字が含まれていないかチェック
    if (*endptr != '\0')
        return false;

    *out = val;
    return true;
}

static size_t countDecimalPlaces(const std::string &s) {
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

CompositeScalar ScalarConverter::stringToSingleScalar(
    const std::string &literal) {
    if (literal.empty())
        return CompositeScalar();
    size_t decimalPlaces = countDecimalPlaces(literal);
    if (isCharLiteral(literal))
        return CompositeScalar(decimalPlaces, &literal[0], NULL, NULL, NULL);
    int intValue;
    if (isIntLiteral(literal, &intValue))
        return CompositeScalar(decimalPlaces, NULL, &intValue, NULL, NULL);
    float floatValue;
    if (isFloatLiteral(literal, &floatValue))
        return CompositeScalar(decimalPlaces, NULL, NULL, &floatValue, NULL);
    double doubleValue;
    if (isDoubleLiteral(literal, &doubleValue))
        return CompositeScalar(decimalPlaces, NULL, NULL, NULL, &doubleValue);
    return CompositeScalar();
}

CompositeScalar ScalarConverter::convert(const std::string &literal) {
    if (literal.empty())
        throw ConversionException("Error: empty literal");
    size_t decimalPlaces = countDecimalPlaces(literal);
    CompositeScalar singleScalar = stringToSingleScalar(literal);
    if (singleScalar.getType() == TYPE_NULL)
        throw ConversionException("Error: invalid literal");

    switch (singleScalar.getType()) {
        case TYPE_CHAR: {
            char c = *(singleScalar.getChar());
            int i = static_cast<int>(c);
            float f = static_cast<float>(c);
            double d = static_cast<double>(c);
            return CompositeScalar(decimalPlaces, &c, &i, &f, &d);
        } break;
        case TYPE_INT: {
            int i = *(singleScalar.getInt());
            float f = static_cast<float>(i);
            double d = static_cast<double>(i);
            if (i < static_cast<int>(CHAR_MIN) ||
                i > static_cast<int>(CHAR_MAX))
                return CompositeScalar(decimalPlaces, NULL, &i, &f, &d);
            char c = static_cast<char>(i);
            return CompositeScalar(decimalPlaces, &c, &i, &f, &d);
        } break;
        case TYPE_FLOAT: {
            if (std::isnan(*(singleScalar.getFloat()))) {
                float f = *(singleScalar.getFloat());
                double d = static_cast<double>(f);
                return CompositeScalar(decimalPlaces, NULL, NULL, &f, &d);
            }
            if (std::isinf(*(singleScalar.getFloat()))) {
                float f = *(singleScalar.getFloat());
                double d = static_cast<double>(f);
                return CompositeScalar(decimalPlaces, NULL, NULL, &f, &d);
            }
            float f = *(singleScalar.getFloat());
            double d = static_cast<double>(f);
            if (f < static_cast<float>(INT_MIN) ||
                f > static_cast<float>(INT_MAX))
                return CompositeScalar(decimalPlaces, NULL, NULL, &f, &d);
            int i = static_cast<int>(f);
            if (f < static_cast<float>(CHAR_MIN) ||
                f > static_cast<float>(CHAR_MAX))
                return CompositeScalar(decimalPlaces, NULL, &i, &f, &d);
            char c = static_cast<char>(f);
            return CompositeScalar(decimalPlaces, &c, &i, &f, &d);
        } break;
        case TYPE_DOUBLE: {
            if (std::isnan(*(singleScalar.getDouble()))) {
                double d = *(singleScalar.getDouble());
                float f = static_cast<float>(d);
                return CompositeScalar(decimalPlaces, NULL, NULL, &f, &d);
            }
            if (std::isinf(*(singleScalar.getDouble()))) {
                double d = *(singleScalar.getDouble());
                float f = static_cast<float>(d);
                return CompositeScalar(decimalPlaces, NULL, NULL, &f, &d);
            }
            float f = 0.0f;
            int i = 0;
            char c = 0;
            double d = *(singleScalar.getDouble());
            if (std::abs(d) < std::numeric_limits<float>::min()) {
                i = static_cast<int>(d);
                if (d < CHAR_MIN || d > CHAR_MAX)
                    return CompositeScalar(decimalPlaces, NULL, &i, &f, &d);
                c = static_cast<char>(d);
                return CompositeScalar(decimalPlaces, &c, &i, &f, &d);
            }
            if (std::abs(d) > std::numeric_limits<float>::max())
                return CompositeScalar(decimalPlaces, NULL, NULL, NULL, &d);
            f = static_cast<float>(d);
            if (d < INT_MIN || d > INT_MAX)
                return CompositeScalar(decimalPlaces, NULL, NULL, &f, &d);
            i = static_cast<int>(d);
            if (d < CHAR_MIN || d > CHAR_MAX)
                return CompositeScalar(decimalPlaces, NULL, &i, &f, &d);
            c = static_cast<char>(d);
            return CompositeScalar(decimalPlaces, &c, &i, &f, &d);
        } break;
        case TYPE_MULTIPLE:
        case TYPE_NULL:
        default:
            break;
    }
    throw ConversionException("Error: unknown type");
}

// Error handling with exceptions
ScalarConverter::ConversionException::ConversionException(
    const std::string &message)
    : _message(message) {}
ScalarConverter::ConversionException::~ConversionException() throw() {}
const char *ScalarConverter::ConversionException::what() const throw() {
    return _message.c_str();
}