#include <cctype>
#include <string>
#include <iostream>
#include "Person.h"
#include <stdexcept>



void Person::setName(const std::string& name){
     
    if(name.empty()){
        this->name="[Name]";
        
    } 
else{
    for(int i=0; i<name.length(); i++ ){
    if(i==0 || isspace(name[i-1])){
        std::toupper(name[i]);
    }
    this->name=name;
   
}
}

}
    void Person::setEgn(const std::string& egn){

        if(egn.empty()){
            this->egn="[EGN]";
            
        }
else{
    if(egn.length()!=10){
        std::cout<<egn.length();
        throw std::out_of_range("The length must be 10 letters!");
    }
    int i=0;
    while(i!=egn.length()){
        
        if(!isdigit(egn[i])){ 
            throw std::invalid_argument("Not a digit! Try again!");
        }
        i++;
    }
    this->egn=egn;
}
    }

void Person::setBirth(const std::string& birthday){

    if(birthday.empty()){
        this->birth.parseDate("01.01.2026");
    }
    else{
    this->birth.parseDate(birthday);
    }
    
    
}



Person::Person(){
    
    setName("");
    setEgn("");
    setBirth("");
    

}


Person::Person(const std::string& name,const std::string& egn, const std::string& birthday){
    setName(name);
    setEgn(egn);
    setBirth(birthday);
}



 std::string Person::getBirthday()const {

              return birth.DateFormat();  
}

const std::string& Person::getName() const{

    return name;

}

const std::string& Person::getEgn() const{
    return egn;
}

 void Person::print(std::ostream& os) {
       os<< "-----------------Student------------------------\n"<<"\nName: "<< getName()<<"\nEGN: "<< getEgn()<<"\nBirthday: "<< getBirthday();
}

 std::ostream& operator<<(std::ostream& os, Person& person){
    person.print(os);
    return os;
}

 