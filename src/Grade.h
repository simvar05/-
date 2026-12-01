#pragma once


#include <string>
#include <iostream>
#include "Date.h"


class Grade{

    private:
    int value;
    std::string subject;
    Date dateSub;
    std::string type;

    public:
    Grade();
    Grade(int value, const std::string& subject, const std::string& dateSub, const std::string& type);
    ~Grade();

    int getValue() const;
    void setValue(int value);
    const std::string getSubject() const;
    void setSubject(const std::string& subject);
     const std::string getDate()const;
    void setDate(const std::string& date);
    void setType(const std::string& type);
    const std::string getType() const;
    
    
};