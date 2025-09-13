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

const char *INVALID_LITERAL = "Error: invalid literal";
const char *EMPTY_LITERAL = "Error: empty literal";
const char *INT_OVERFLOW = "Error: integer overflow";
const char *FLOAT_OVERFLOW = "Error: float overflow";
const char *DOUBLE_OVERFLOW = "Error: double overflow";

void testConvert() {
    {
        CompositeScalar scalar = ScalarConverter::convert("a");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "a");
        assert(scalar.getIntAsString() == "97");
        assert(scalar.getFloatAsString() == "97.0f");
        assert(scalar.getDoubleAsString() == "97.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert(" ");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == " ");
        assert(scalar.getIntAsString() == "32");
        assert(scalar.getFloatAsString() == "32.0f");
        assert(scalar.getDoubleAsString() == "32.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("*");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "*");
        assert(scalar.getIntAsString() == "42");
        assert(scalar.getFloatAsString() == "42.0f");
        assert(scalar.getDoubleAsString() == "42.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("0");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "0");
        assert(scalar.getFloatAsString() == "0.0f");
        assert(scalar.getDoubleAsString() == "0.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("31");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "31");
        assert(scalar.getFloatAsString() == "31.0f");
        assert(scalar.getDoubleAsString() == "31.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("32");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == " ");
        assert(scalar.getIntAsString() == "32");
        assert(scalar.getFloatAsString() == "32.0f");
        assert(scalar.getDoubleAsString() == "32.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("42");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "*");
        assert(scalar.getIntAsString() == "42");
        assert(scalar.getFloatAsString() == "42.0f");
        assert(scalar.getDoubleAsString() == "42.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("126");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "~");
        assert(scalar.getIntAsString() == "126");
        assert(scalar.getFloatAsString() == "126.0f");
        assert(scalar.getDoubleAsString() == "126.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("127");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "127");
        assert(scalar.getFloatAsString() == "127.0f");
        assert(scalar.getDoubleAsString() == "127.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-1");
        assert(scalar.getType() == TYPE_MULTIPLE);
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
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == ss.str());
        assert(scalar.getFloatAsString() == ss.str() + ".0f");
        assert(scalar.getDoubleAsString() == ss.str() + ".0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-129");
        assert(scalar.getType() == TYPE_MULTIPLE);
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
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "31");
        assert(scalar.getFloatAsString() == "31.0f");
        assert(scalar.getDoubleAsString() == "31.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("32.0f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == " ");
        assert(scalar.getIntAsString() == "32");
        assert(scalar.getFloatAsString() == "32.0f");
        assert(scalar.getDoubleAsString() == "32.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("42.0f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "*");
        assert(scalar.getIntAsString() == "42");
        assert(scalar.getFloatAsString() == "42.0f");
        assert(scalar.getDoubleAsString() == "42.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("126.0f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "~");
        assert(scalar.getIntAsString() == "126");
        assert(scalar.getFloatAsString() == "126.0f");
        assert(scalar.getDoubleAsString() == "126.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("127.0f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "127");
        assert(scalar.getFloatAsString() == "127.0f");
        assert(scalar.getDoubleAsString() == "127.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-1.0f");
        assert(scalar.getType() == TYPE_MULTIPLE);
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
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "-129");
        assert(scalar.getFloatAsString() == "-129.0f");
        assert(scalar.getDoubleAsString() == "-129.0");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("3.14f");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "3");
        assert(scalar.getFloatAsString() == "3.14f");
        assert(scalar.getDoubleAsString() == "3.14");
    }
    {
        std::stringstream ss;
        ss << FLT_MAX << "f";
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        std::stringstream sf;
        sf << static_cast<float>(FLT_MAX);
        assert(scalar.getFloatAsString() == sf.str() + "f");
        sf.str("");
        sf << static_cast<double>(FLT_MAX);
        assert(scalar.getDoubleAsString() == sf.str());
    }
    {
        std::stringstream ss;
        ss << FLT_MIN * 10 << "f";  // -1.17549e-37f
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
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
        ss << -FLT_MAX << "f";
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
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
        ss << -FLT_MIN * 10 << "f";  // -1.17549e-37f
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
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
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "2");
        assert(scalar.getFloatAsString() == "2.71828f");
        assert(scalar.getDoubleAsString() == "2.71828");
    }
    {
        std::stringstream ss;
        ss << DBL_MAX;
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_DOUBLE);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "impossible");
        assert(scalar.getDoubleAsString() == ss.str());
    }
    {
        std::stringstream ss;
        ss << DBL_MIN * 10;  // 2.22507e-307
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "Non displayable");
        assert(scalar.getIntAsString() == "0");
        assert(scalar.getFloatAsString() == "0.0f");
        assert(scalar.getDoubleAsString() == ss.str());
    }
    {
        std::stringstream ss;
        ss << -DBL_MAX;
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_DOUBLE);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "impossible");
        assert(scalar.getDoubleAsString() == ss.str());
    }
    {
        std::stringstream ss;
        ss << -DBL_MIN * 10;  // -2.22507e-307
        CompositeScalar scalar = ScalarConverter::convert(ss.str());
        assert(scalar.getType() == TYPE_MULTIPLE);
        if (CHAR_MIN < 0)
            assert(scalar.getCharAsString() == "Non displayable");
        else
            assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "0");
        assert(scalar.getFloatAsString() == "0.0f");
        assert(scalar.getDoubleAsString() == ss.str());
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("nan");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "nanf");
        assert(scalar.getDoubleAsString() == "nan");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("nanf");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "nanf");
        assert(scalar.getDoubleAsString() == "nan");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("inff");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "inff");
        assert(scalar.getDoubleAsString() == "inf");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("+inff");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "inff");
        assert(scalar.getDoubleAsString() == "inf");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-inff");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "-inff");
        assert(scalar.getDoubleAsString() == "-inf");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("inf");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "inff");
        assert(scalar.getDoubleAsString() == "inf");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("+inf");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "inff");
        assert(scalar.getDoubleAsString() == "inf");
    }
    {
        CompositeScalar scalar = ScalarConverter::convert("-inf");
        assert(scalar.getType() == TYPE_MULTIPLE);
        assert(scalar.getCharAsString() == "impossible");
        assert(scalar.getIntAsString() == "impossible");
        assert(scalar.getFloatAsString() == "-inff");
        assert(scalar.getDoubleAsString() == "-inf");
    }
    {
        try {
            CompositeScalar scalar = ScalarConverter::convert("ab");
            assert(false);  // should not reach here
        } catch (const std::exception &e) {
            assert(std::string(e.what()) == INVALID_LITERAL);
        }
    }
    {
        try {
            CompositeScalar scalar = ScalarConverter::convert("1.2.3");
            assert(false);  // should not reach here
        } catch (const std::exception &e) {
            assert(std::string(e.what()) == INVALID_LITERAL);
        }
    }
    {
        try {
            CompositeScalar scalar = ScalarConverter::convert("");
            assert(false);  // should not reach here
        } catch (const std::exception &e) {
            assert(std::string(e.what()) == EMPTY_LITERAL);
        }
    }
    {
        try {
            std::stringstream ss;
            ss << INT_MAX + 1ULL;
            CompositeScalar scalar = ScalarConverter::convert(ss.str());
            assert(false);  // should not reach here
        } catch (const std::exception &e) {
            assert(std::string(e.what()) == INT_OVERFLOW);
        }
    }
    {
        try {
            std::stringstream ss;
            ss << INT_MIN - 1ULL;
            CompositeScalar scalar = ScalarConverter::convert(ss.str());
            assert(false);  // should not reach here
        } catch (const std::exception &e) {
            assert(std::string(e.what()) == INT_OVERFLOW);
        }
    }
    {
        try {
            std::stringstream ss;
            ss << "1.402398e+39";
            ss << "f";
            CompositeScalar scalar = ScalarConverter::convert(ss.str());
            assert(false);  // should not reach here
        } catch (const std::exception &e) {
            assert(std::string(e.what()) == FLOAT_OVERFLOW);
        }
    }
    {
        try {
            std::stringstream ss;
            ss << FLT_MIN;
            ss << "f";
            CompositeScalar scalar = ScalarConverter::convert(ss.str());
            assert(false);  // should not reach here
        } catch (const std::exception &e) {
            assert(std::string(e.what()) == FLOAT_OVERFLOW);
        }
    }
    {
        try {
            std::stringstream ss;
            ss << "1.7976931348623157e+309";

            CompositeScalar scalar = ScalarConverter::convert(ss.str());
            assert(false);  // should not reach here
        } catch (const std::exception &e) {
            assert(std::string(e.what()) == DOUBLE_OVERFLOW);
        }
    }
    {
        try {
            std::stringstream ss;
            ss << DBL_MIN;
            CompositeScalar scalar = ScalarConverter::convert(ss.str());
            assert(false);  // should not reach here
        } catch (const std::exception &e) {
            assert(std::string(e.what()) == DOUBLE_OVERFLOW);
        }
    }
}

int main(int argc, char *argv[]) {
    testConvert();
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <value>" << std::endl;
        return 1;
    }

    try {
        CompositeScalar scalar = ScalarConverter::convert(argv[1]);
        if (scalar.getCharAsString().length() == 1)
            std::cout << "char: " << "'" << scalar.getCharAsString() << "'"
                      << std::endl;
        else
            std::cout << "char: " << scalar.getCharAsString() << std::endl;
        std::cout << "int: " << scalar.getIntAsString() << std::endl;
        std::cout << "float: " << scalar.getFloatAsString() << std::endl;
        std::cout << "double: " << scalar.getDoubleAsString() << std::endl;
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
    }
    return 0;
}
