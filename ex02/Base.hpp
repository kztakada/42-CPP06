#ifndef BASE_HPP
#define BASE_HPP

class Base {
   public:
    virtual ~Base();

   private:
};

Base* generate(void);
void identify(Base* p);
void identify(Base& p);

#endif /* BASE_HPP */