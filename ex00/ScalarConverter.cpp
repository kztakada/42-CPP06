#include "ScalarConverter.hpp"

#include <cerrno>
#include <cfloat>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <iostream>

// public
// ------------------------------------------------------------------------------

// static function
CompositeScalar ScalarConverter::convert(const std::string &literal)
{
    if (literal.empty())
        throw ConversionException("Error: empty input");
    CompositeScalar singleScalar = stringToSingleScalar(literal);
    if (singleScalar.getType() == TYPE_NULL)
        throw ConversionException("Error: invalid input");
    size_t decimalPlaces = singleScalar.getDecimalPlaces();

    switch (singleScalar.getType())
    {
    case TYPE_CHAR:
    {
        if (!singleScalar.getChar())
            throw ConversionException("Error: invalid CompositeScalar");
        char c = *(singleScalar.getChar());
        int i = static_cast<int>(c);
        float f = static_cast<float>(c);
        double d = static_cast<double>(c);
        return CompositeScalar(decimalPlaces, &c, &i, &f, &d);
    }
    break;
    case TYPE_INT:
    {
        if (!singleScalar.getInt())
            throw ConversionException("Error: invalid CompositeScalar");
        int i = *(singleScalar.getInt());
        float f = static_cast<float>(i);
        double d = static_cast<double>(i);
        if (i < static_cast<int>(CHAR_MIN) ||
            i > static_cast<int>(CHAR_MAX))
            return CompositeScalar(decimalPlaces, NULL, &i, &f, &d);
        char c = static_cast<char>(i);
        return CompositeScalar(decimalPlaces, &c, &i, &f, &d);
    }
    break;
    case TYPE_FLOAT:
    {
        if (!singleScalar.getFloat())
            throw ConversionException("Error: invalid CompositeScalar");
        if (isNan(*(singleScalar.getFloat())))
        {
            float f = *(singleScalar.getFloat());
            double d = static_cast<double>(f);
            return CompositeScalar(decimalPlaces, NULL, NULL, &f, &d);
        }
        if (isInf(*(singleScalar.getFloat())))
        {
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
    }
    break;
    case TYPE_DOUBLE:
    {
        if (!singleScalar.getDouble())
            throw ConversionException("Error: invalid CompositeScalar");
        if (isNan(*(singleScalar.getDouble())))
        {
            double d = *(singleScalar.getDouble());
            float f = static_cast<float>(d);
            return CompositeScalar(decimalPlaces, NULL, NULL, &f, &d);
        }
        if (isInf(*(singleScalar.getDouble())))
        {
            double d = *(singleScalar.getDouble());
            float f = static_cast<float>(d);
            return CompositeScalar(decimalPlaces, NULL, NULL, &f, &d);
        }
        double d = *(singleScalar.getDouble());
        float f = static_cast<float>(d);
        int i = static_cast<int>(d);
        char c = static_cast<char>(d);
        if (std::abs(d) < FLT_MIN)
        {
            i = static_cast<int>(d);
            if (d < CHAR_MIN || d > CHAR_MAX)
                return CompositeScalar(decimalPlaces, NULL, &i, &f, &d);
            c = static_cast<char>(d);
            return CompositeScalar(decimalPlaces, &c, &i, &f, &d);
        }
        if (std::abs(d) > FLT_MAX)
            return CompositeScalar(decimalPlaces, NULL, NULL, NULL, &d);
        f = static_cast<float>(d);
        if (d < INT_MIN || d > INT_MAX)
            return CompositeScalar(decimalPlaces, NULL, NULL, &f, &d);
        i = static_cast<int>(d);
        if (d < CHAR_MIN || d > CHAR_MAX)
            return CompositeScalar(decimalPlaces, NULL, &i, &f, &d);
        c = static_cast<char>(d);
        return CompositeScalar(decimalPlaces, &c, &i, &f, &d);
    }
    break;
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
const char *ScalarConverter::ConversionException::what() const throw()
{
    return _message.c_str();
}

// private static member function
// ------------------------------------------------------------------------------

CompositeScalar ScalarConverter::stringToSingleScalar(
    const std::string &literal)
{
    if (literal.empty())
        return CompositeScalar();
    size_t decimalPlaces = CompositeScalar::countDecimalPlaces(literal);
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

bool ScalarConverter::isCharLiteral(const std::string &literal)
{
    return (literal.length() == 1 && !std::isdigit(literal[0]));
}

bool ScalarConverter::isIntLiteral(const std::string &literal, int *out)
{
    if (literal.empty() || literal.find('.') != std::string::npos ||
        literal.find('f') != std::string::npos)
        return false;

    char *endptr = NULL;
    errno = 0;
    long val = strtol(literal.c_str(), &endptr, 10);

    if (errno == ERANGE || val < INT_MIN || val > INT_MAX)
    {
        if (*endptr != '\0')
            return false;
        throw ConversionException("int: impossible");
    }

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

bool ScalarConverter::isFloatLiteral(const std::string &literal, float *out)
{
    if (literal.empty() || literal.find('f') == std::string::npos)
        return false;

    for (size_t i = 0;
         i < sizeof(SPECIAL_STR_FLOAT) / sizeof(SPECIAL_STR_FLOAT[0]); i++)
    {
        if (literal == SPECIAL_STR_FLOAT[i])
        {
            *out = strtof(literal.c_str(), NULL);
            return true;
        }
    }

    char *endptr = NULL;
    errno = 0;
    float val = strtof(literal.c_str(), &endptr);

    if (errno == ERANGE)
    {
        if (*endptr == '\0')
            return false;
        throw ConversionException("float: impossible");
    }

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

bool ScalarConverter::isDoubleLiteral(const std::string &literal, double *out)
{
    if (literal.empty())
        return false;

    for (size_t i = 0;
         i < sizeof(SPECIAL_STR_DOUBLE) / sizeof(SPECIAL_STR_DOUBLE[0]); i++)
    {
        if (literal == SPECIAL_STR_DOUBLE[i])
        {
            *out = strtod(literal.c_str(), NULL);
            return true;
        }
    }

    char *endptr = NULL;
    errno = 0;
    double val = strtod(literal.c_str(), &endptr);

    if (errno == ERANGE)
    {
        if (*endptr != '\0')
            return false;
        throw ConversionException("double: impossible");
    }

    if (*endptr != '\0')
        return false;

    *out = val;
    return true;
}
