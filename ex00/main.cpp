#include <cassert>
#include <cfloat>
#include <climits>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

#include "CompositeScalar.hpp"
#include "ScalarConverter.hpp"

const char *INVALID_LITERAL = "Error: invalid input";
const char *EMPTY_LITERAL = "Error: empty input";
const char *INT_OVERFLOW = "int: impossible";
const char *FLOAT_OVERFLOW = "float: impossible";
const char *DOUBLE_OVERFLOW = "double: impossible";

void testConvert()
{
    {
        CompositeScalar scalar = ScalarConverter::convert("a");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "a");
        assert(scalar.getIntAsString() == "97");
        assert(scalar.getFloatAsString() == "97.0f");
        assert(scalar.getDoubleAsString() == "97.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert(" ");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == " ");
        assert(scalar.getIntAsString() == "32");
        assert(scalar.getFloatAsString() == "32.0f");
        assert(scalar.getDoubleAsString() == "32.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("*");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "*");
        assert(scalar.getIntAsString() == "42");
        assert(scalar.getFloatAsString() == "42.0f");
        assert(scalar.getDoubleAsString() == "42.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("0");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "0");
        assert(scalar.getFloatAsString() == "0.0f");
        assert(scalar.getDoubleAsString() == "0.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("31");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "31");
        assert(scalar.getFloatAsString() == "31.0f");
        assert(scalar.getDoubleAsString() == "31.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("32");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == " ");
        assert(scalar.getIntAsString() == "32");
        assert(scalar.getFloatAsString() == "32.0f");
        assert(scalar.getDoubleAsString() == "32.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("42");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "*");
        assert(scalar.getIntAsString() == "42");
        assert(scalar.getFloatAsString() == "42.0f");
        assert(scalar.getDoubleAsString() == "42.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("126");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "~");
        assert(scalar.getIntAsString() == "126");
        assert(scalar.getFloatAsString() == "126.0f");
        assert(scalar.getDoubleAsString() == "126.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("127");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "127");
        assert(scalar.getFloatAsString() == "127.0f");
        assert(scalar.getDoubleAsString() == "127.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-1");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        if (CHAR_MIN < 0)
            assert(scalar.getCharAsString() == "Non displayable");
        else
            assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "-1");
        assert(scalar.getFloatAsString() == "-1.0f");
        assert(scalar.getDoubleAsString() == "-1.0");
    }
    {
        std::stringstream ss;
        ss << CHAR_MAX;
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == ss.str());
        assert(scalar.getFloatAsString() == ss.str() + ".0f");
        assert(scalar.getDoubleAsString() == ss.str() + ".0");
    }
    {
        std::stringstream ss;
        ss << CHAR_MAX + 1;
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == ss.str());
        assert(scalar.getFloatAsString() == ss.str() + ".0f");
        assert(scalar.getDoubleAsString() == ss.str() + ".0");
    }
    {
        std::stringstream ss;
        ss << CHAR_MIN;
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == ss.str());
        assert(scalar.getFloatAsString() == ss.str() + ".0f");
        assert(scalar.getDoubleAsString() == ss.str() + ".0");
    }
    {
        std::stringstream ss;
        ss << CHAR_MIN - 1;
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == ss.str());
        assert(scalar.getFloatAsString() == ss.str() + ".0f");
        assert(scalar.getDoubleAsString() == ss.str() + ".0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-129");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "-129");
        assert(scalar.getFloatAsString() == "-129.0f");
        assert(scalar.getDoubleAsString() == "-129.0");
    }
    {
        std::stringstream ss;
        ss << INT_MAX;
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == ss.str());
        std::stringstream sf;
        sf << std::fixed << std::setprecision(1) << static_cast<float>(INT_MAX);
        assert(scalar.getFloatAsString() == sf.str() + "f");
        sf.str("");
        sf << std::fixed << std::setprecision(1)
           << static_cast<double>(INT_MAX);
        assert(scalar.getDoubleAsString() == sf.str());
    }
    {
        std::stringstream ss;
        ss << INT_MIN;
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == ss.str());
        std::stringstream sf;
        sf << std::fixed << std::setprecision(1) << static_cast<float>(INT_MIN);
        assert(scalar.getFloatAsString() == sf.str() + "f");
        sf.str("");
        sf << std::fixed << std::setprecision(1)
           << static_cast<double>(INT_MIN);
        assert(scalar.getDoubleAsString() == sf.str());
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("31.0f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 1);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "31");
        assert(scalar.getFloatAsString() == "31.0f");
        assert(scalar.getDoubleAsString() == "31.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("32.0f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 1);
        assert(scalar.getCharAsString() == " ");
        assert(scalar.getIntAsString() == "32");
        assert(scalar.getFloatAsString() == "32.0f");
        assert(scalar.getDoubleAsString() == "32.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("42.0f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 1);
        assert(scalar.getCharAsString() == "*");
        assert(scalar.getIntAsString() == "42");
        assert(scalar.getFloatAsString() == "42.0f");
        assert(scalar.getDoubleAsString() == "42.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("126.0f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 1);
        assert(scalar.getCharAsString() == "~");
        assert(scalar.getIntAsString() == "126");
        assert(scalar.getFloatAsString() == "126.0f");
        assert(scalar.getDoubleAsString() == "126.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("127.0f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 1);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "127");
        assert(scalar.getFloatAsString() == "127.0f");
        assert(scalar.getDoubleAsString() == "127.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-1.0f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 1);
        if (CHAR_MIN < 0)
            assert(scalar.getCharAsString() == "Non displayable");
        else
            assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "-1");
        assert(scalar.getFloatAsString() == "-1.0f");
        assert(scalar.getDoubleAsString() == "-1.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-129.0f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 1);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "-129");
        assert(scalar.getFloatAsString() == "-129.0f");
        assert(scalar.getDoubleAsString() == "-129.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("3.14f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 2);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "3");
        assert(scalar.getFloatAsString() == "3.14f");
        assert(scalar.getDoubleAsString() == "3.14");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("30.00004f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 5);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "30");
        assert(scalar.getFloatAsString() == "30.00004f");
        assert(scalar.getDoubleAsString() == "30.00004");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("4234.353f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 3);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "4234");
        assert(scalar.getFloatAsString() == "4234.353f");
        assert(scalar.getDoubleAsString() == "4234.353");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("1e-05f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "0");
        assert(scalar.getFloatAsString() == "1e-05f");
        assert(scalar.getDoubleAsString() == "1e-05");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-1e-05f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        if (CHAR_MIN < 0)
            assert(scalar.getCharAsString() == "Non displayable");
        else
            assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "0");
        assert(scalar.getFloatAsString() == "-1e-05f");
        assert(scalar.getDoubleAsString() == "-1e-05");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("1e-04f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 4);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "0");
        assert(scalar.getFloatAsString() == "0.0001f");
        assert(scalar.getDoubleAsString() == "0.0001");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-1e-04f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 4);
        if (CHAR_MIN < 0)
            assert(scalar.getCharAsString() == "Non displayable");
        else
            assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "0");
        assert(scalar.getFloatAsString() == "-0.0001f");
        assert(scalar.getDoubleAsString() == "-0.0001");
    }
    {
        std::stringstream ss;
        ss << FLT_MAX << "f"; // 3.40282e+38f
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 5);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        std::stringstream sf;
        sf << static_cast<float>(FLT_MAX);
        assert(scalar.getFloatAsString() == sf.str() + "f");
        sf.str("");
        sf << static_cast<double>(FLT_MAX); // 3.40282e+38
        assert(scalar.getDoubleAsString() == sf.str());
    }
    {
        std::stringstream ss;
        ss << FLT_MIN * 10 << "f"; // -1.17549e-37f
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 5);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "0");
        std::stringstream sf;
        sf << static_cast<float>(FLT_MIN * 10);
        assert(scalar.getFloatAsString() == sf.str() + "f");
        sf.str("");
        sf << static_cast<double>(FLT_MIN * 10);
        assert(scalar.getDoubleAsString() == sf.str());
    }
    {
        std::stringstream ss;
        ss << -FLT_MAX << "f"; // -3.40282e+38f
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 5);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        std::stringstream sf;
        sf << static_cast<float>(-FLT_MAX);
        assert(scalar.getFloatAsString() == sf.str() + "f");
        sf.str("");
        sf << static_cast<double>(-FLT_MAX);
        assert(scalar.getDoubleAsString() == sf.str());
    }
    {
        std::stringstream ss;
        ss << -FLT_MIN * 10 << "f"; // -1.17549e-37f
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 5);
        if (CHAR_MIN < 0)
            assert(scalar.getCharAsString() == "Non displayable");
        else
            assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "0");
        std::stringstream sf;
        sf << static_cast<float>(-(FLT_MIN * 10));
        assert(scalar.getFloatAsString() == sf.str() + "f");
        sf.str("");
        sf << static_cast<double>(-(FLT_MIN * 10));
        assert(scalar.getDoubleAsString() == sf.str());
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("2.71828");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 5);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "2");
        assert(scalar.getFloatAsString() == "2.71828f");
        assert(scalar.getDoubleAsString() == "2.71828");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("30.00004");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 5);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "30");
        assert(scalar.getFloatAsString() == "30.00004f");
        assert(scalar.getDoubleAsString() == "30.00004");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("4234.353");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 3);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "4234");
        assert(scalar.getFloatAsString() == "4234.353f");
        assert(scalar.getDoubleAsString() == "4234.353");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("300000.8434");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 4);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "300000");
        assert(scalar.getFloatAsString() == "300000.8438f");
        assert(scalar.getDoubleAsString() == "300000.8434");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("1e-05");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "0");
        assert(scalar.getFloatAsString() == "1e-05f");
        assert(scalar.getDoubleAsString() == "1e-05");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-1e-05");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        if (CHAR_MIN < 0)
            assert(scalar.getCharAsString() == "Non displayable");
        else
            assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "0");
        assert(scalar.getFloatAsString() == "-1e-05f");
        assert(scalar.getDoubleAsString() == "-1e-05");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("1e-04");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 4);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "0");
        assert(scalar.getFloatAsString() == "0.0001f");
        assert(scalar.getDoubleAsString() == "0.0001");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-1e-04");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 4);
        if (CHAR_MIN < 0)
            assert(scalar.getCharAsString() == "Non displayable");
        else
            assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "0");
        assert(scalar.getFloatAsString() == "-0.0001f");
        assert(scalar.getDoubleAsString() == "-0.0001");
    }
    {
        std::stringstream ss;
        ss << DBL_MAX; // 1.79769e+308
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_DOUBLE);
        assert(scalar.getDecimalPlaces() == 5);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "impossible");
        assert(scalar.getDoubleAsString() == ss.str());
    }
    {
        std::stringstream ss;
        ss << DBL_MIN * 10; // 2.22507e-307
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 5);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "0");
        assert(scalar.getFloatAsString() == "0.0f");
        assert(scalar.getDoubleAsString() == ss.str());
    }
    {
        std::stringstream ss;
        ss << -DBL_MAX; // -1.79769e+308
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_DOUBLE);
        assert(scalar.getDecimalPlaces() == 5);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "impossible");
        assert(scalar.getDoubleAsString() == ss.str());
    }
    {
        std::stringstream ss;
        ss << -DBL_MIN * 10; // -2.22507e-307
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 5);
        if (CHAR_MIN < 0)
            assert(scalar.getCharAsString() == "Non displayable");
        else
            assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "0");
        assert(scalar.getFloatAsString() == "-0.0f");
        assert(scalar.getDoubleAsString() == ss.str());
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("nan");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "nanf");
        assert(scalar.getDoubleAsString() == "nan");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("nanf");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "nanf");
        assert(scalar.getDoubleAsString() == "nan");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("inff");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "inff");
        assert(scalar.getDoubleAsString() == "inf");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("+inff");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "inff");
        assert(scalar.getDoubleAsString() == "inf");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-inff");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "-inff");
        assert(scalar.getDoubleAsString() == "-inf");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("inf");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "inff");
        assert(scalar.getDoubleAsString() == "inf");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("+inf");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "inff");
        assert(scalar.getDoubleAsString() == "inf");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-inf");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getDecimalPlaces() == 0);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "-inff");
        assert(scalar.getDoubleAsString() == "-inf");
    }
    {
        try
        {
            CompositeScalar scalar = ScalarConverter::convert("ab");
            assert(false); // should not reach here
        }
        catch (const std::exception &e)
        {
            assert(std::string(e.what()) == INVALID_LITERAL);
        }
    }
    {
        try
        {
            CompositeScalar scalar = ScalarConverter::convert("1.2.3");
            assert(false); // should not reach here
        }
        catch (const std::exception &e)
        {
            assert(std::string(e.what()) == INVALID_LITERAL);
        }
    }
    {
        try
        {
            CompositeScalar scalar = ScalarConverter::convert("");
            assert(false); // should not reach here
        }
        catch (const std::exception &e)
        {
            assert(std::string(e.what()) == EMPTY_LITERAL);
        }
    }
    {
        try
        {
            std::stringstream ss;
            ss << INT_MAX + 1ULL; // 2147483648
            CompositeScalar scalar = ScalarConverter::convert(ss.str());
            assert(false); // should not reach here
        }
        catch (const std::exception &e)
        {
            assert(std::string(e.what()) == INT_OVERFLOW);
        }
    }
    {
        try
        {
            std::stringstream ss;
            ss << INT_MIN - 1ULL; // 2147483649
            CompositeScalar scalar = ScalarConverter::convert(ss.str());
            assert(false); // should not reach here
        }
        catch (const std::exception &e)
        {
            assert(std::string(e.what()) == INT_OVERFLOW);
        }
    }
    {
        try
        {
            std::stringstream ss;
            ss << "1.402398e+39";
            ss << "f";
            CompositeScalar scalar = ScalarConverter::convert(ss.str());
            assert(false); // should not reach here
        }
        catch (const std::exception &e)
        {
            assert(std::string(e.what()) == FLOAT_OVERFLOW);
        }
    }
    {
        try
        {
            std::stringstream ss;
            ss << FLT_MIN; // 1.17549e-38
            ss << "f";
            CompositeScalar scalar = ScalarConverter::convert(ss.str());
            assert(false); // should not reach here
        }
        catch (const std::exception &e)
        {
            assert(std::string(e.what()) == FLOAT_OVERFLOW);
        }
    }
    {
        try
        {
            std::stringstream ss;
            ss << "1.7976931348623157e+309";

            CompositeScalar scalar = ScalarConverter::convert(ss.str());
            assert(false); // should not reach here
        }
        catch (const std::exception &e)
        {
            assert(std::string(e.what()) == DOUBLE_OVERFLOW);
        }
    }
    {
        try
        {
            std::stringstream ss;
            ss << DBL_MIN;
            CompositeScalar scalar = ScalarConverter::convert(ss.str());
            assert(false); // should not reach here
        }
        catch (const std::exception &e)
        {
            assert(std::string(e.what()) == DOUBLE_OVERFLOW);
        }
    }
}

// float is ensured to have 6 digits precision, 9 digits is unreliable
// double is ensured to have 15 digits precision, 17 digits is unreliable
int main(int argc, char *argv[])
{
    testConvert();
    // float f = strtof("-1.17549e-38f", NULL);
    // std::cout << std::fixed << std::setprecision(5) << f << std::endl;
    // double d = strtod("-1.17549e-38", NULL);
    // std::cout << d << std::endl;

    if (argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " <value>" << std::endl;
        return 1;
    }

    try
    {
        CompositeScalar scalar = ScalarConverter::convert(argv[1]);
        if (scalar.getCharAsString().length() == 1)
            std::cout << "char: " << "'" << scalar.getCharAsString() << "'"
                      << std::endl;
        else
            std::cout << "char: " << scalar.getCharAsString() << std::endl;
        std::cout << "int: " << scalar.getIntAsString() << std::endl;
        std::cout << "float: " << scalar.getFloatAsString() << std::endl;
        std::cout << "double: " << scalar.getDoubleAsString() << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
    }
    return 0;
}
