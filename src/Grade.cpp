#include <iostream>
#include <string>
#include "Grade.h"
#include <stdexcept>


void Grade::setValue(int grade){
    if(!grade){
       this->value=2;
    }
else{
    (grade<2 || grade>6)? throw std::out_of_range("The value of the grade is invalid!"): this->value=grade; 
}
}

void Grade::setDate(const std::string& date){

    if(date.empty()){
        dateSub.parseDate("01.01.2026");
    }
    else{
    dateSub.parseDate(date);
    }
}

void Grade::setSubject(const std::string& subject){
    if(subject.empty()){
        this->subject="None";
    }
    else{
    this->subject=subject;
}
}

void Grade::setType(const std::string& type){
    if(type.empty()){
        this->type="None";
    }
    else{
    if(type=="Exam" || type=="Project" || type=="Test"){
          this->type=type;
        }
        else{
            throw std::invalid_argument("Invalid input!");
        }
    }

}

Grade::Grade(){
    setValue(0);
    setDate("");
    setSubject("");
    setType("");

}

Grade::Grade(int value, const std::string& subject, const std::string& dateSub, const std::string& type){

    setValue(value);
    setDate(dateSub);
    setSubject(subject);
    setType(type);
}
Grade::~Grade(){};

int Grade::getValue() const{
return value;
}

const std::string Grade::getSubject() const{
    return subject;
}

const std::string Grade::getDate() const{
    return dateSub.DateFormat();
}

const std::string Grade::getType() const{
    return type;
}