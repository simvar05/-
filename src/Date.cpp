#include <string>
#include <iostream>
#include <stdexcept>
#include "Date.h"


Date::Date(): daysOfTheMonth{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}{
    setDate(1,1,2026);
}

bool leapYear( const int y){

     
    if((y%4==0 && y%100!=0)||(y%400==0)){

      return false;
    }
    return true;
}

  bool Date::ValidDate(const int d, const int m, const int y) const{

    
    if(m<1 || m>12){return false;}
    if(d<1 || d>daysOfTheMonth[m-1]){throw std::out_of_range("The day is out of range! Try again!");}
    if((y<1) || (y>2027)){throw std::out_of_range("The year is out of range! Try again!");}

    return true;
}

bool Date::ValidDate(const int d, const int m, const int y){
    if(m<1 || m>12){return false;}
    if(d<1 || d>daysOfTheMonth[m-1]){throw std::out_of_range("The day is out of range! Try again!");}
    if((y<1) || (y>2027)){throw std::out_of_range("The year is out of range! Try again!");}

    return true;
}


Date::Date(const int d, const int m, const int y) : daysOfTheMonth{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}{

    
    if(leapYear(y)){

        int& feb=daysOfTheMonth[1];
        feb+=1;
    }
    
    if(ValidDate(d,m,y)){
        this->d=d;
        this->m=m;
        this->y=y;
    }

  

}

Date::~Date(){};


void Date::setDate(const int d, const int m, const int y){
    
      
    if(leapYear(y)){

        int& feb=daysOfTheMonth[1];
        feb+=1;
    }

    
     if(ValidDate(d,m,y)){
        this->m=m;
        this->d=d;
        this->y=y;
     }

    
}

void Date::parseDate(const std::string& date){
try{
    int day=stoi(date.substr(0,2));
    int month=stoi(date.substr(3,2));
    int year=stoi(date.substr(6,4));

    if(ValidDate(day,month,year)){
         setDate(day,month,year);
    }
    else{
        setDate(1,1,2026);
       }
    }
    catch(std::exception& e){
          setDate(1, 1, 2026);
    }
}

      std::string Date::DateFormat()const {

        std::string dateStr;
        if(!ValidDate(getDay(), getMonth(), getYear())){
            return "Invalid Date";
            
        }
        
            
            std::string d=std::to_string(getDay());
            std::string m=std::to_string(getMonth());
            std::string y=std::to_string(getYear());
            (getDay()<10)? dateStr+="0"+ d: dateStr+=d;
            dateStr+=".";
            (getMonth()<10)? dateStr+="0" + m: dateStr+=m;
            dateStr+=".";
            dateStr+=y;
            
        

        return dateStr;
    }

    std::string Date::DateFormat(){
        std::string dateStr;
        if(ValidDate(d, m, y)){

            
            std::string d=std::to_string(getDay());
            std::string m=std::to_string(getMonth());
            std::string y=std::to_string(getYear());
            (getDay()>0 && getDay()<10)? dateStr+="0"+ d: dateStr+=d;
            dateStr+=".";
            (getMonth()>0 && getMonth()<10)? dateStr+="0" + m: dateStr+=m;
            dateStr+=".";
            dateStr+=y;
            dateStr+="\n";
            
        }
        else{
            dateStr="Invalid Date\n";
        }

        return dateStr;
    }

    std::ostream& operator<<(std::ostream& os,Date& date){

        os<<date.DateFormat();
        return os;
    }

    int Date::getDay() const{
        return d;
    }

     int Date::getMonth() const{
        return m;
     }

     int Date::getYear() const{
        return y;
     }



