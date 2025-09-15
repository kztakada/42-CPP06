#ifndef SCALARCONVERTER_HPP
#define SCALARCONVERTER_HPP

#include <string>

#include "CompositeScalar.hpp"

// static class
class ScalarConverter {
   public:
    static CompositeScalar convert(const std::string &literal);

    class ConversionException : public std::exception {
       public:
        ConversionException(const std::string &message);
        virtual ~ConversionException() throw();
        virtual const char *what() const throw();

       private:
        std::string _message;
    };

   private:
    ScalarConverter();                                         // = delete;
    ~ScalarConverter();                                        // = delete;
    ScalarConverter(ScalarConverter const &other);             // = delete;
    ScalarConverter &operator=(ScalarConverter const &other);  // = delete;

    static CompositeScalar stringToSingleScalar(const std::string &literal);
    static bool isCharLiteral(const std::string &literal);
    static bool isIntLiteral(const std::string &literal, int *out);
    static bool isFloatLiteral(const std::string &literal, float *out);
    static bool isDoubleLiteral(const std::string &literal, double *out);
};

#endif /* SCALARCONVERTER_HPP */