#pragma once

#include <string>
#include <iostream>
#include "Date.h"
#include <fstream>



class Person{

    protected:
     std::string name;
     std::string egn;
    Date birth;

    public:
    Person();
    Person(const std::string& name, const std::string& egn, const std::string& birth);

    virtual ~Person()=default;

    const std::string& getName() const;
    const std::string& getEgn() const;
     std::string getBirthday()const;
    

    void setName(const std::string& name); 
   void setEgn(const std::string& egn);
    void setBirth(const std::string& birth);

    virtual void print(std::ostream& os) const ;
    friend std::ostream& operator<<(std::ostream& os,const Person& person);
};