#include <string>
#include <iostream>
#include <stdexcept>
#include "Date.h"
#include "AcademicCalendar.h"


AcademicCalendar::~AcademicCalendar(){};

AcademicCalendar::AcademicCalendar(){
    setAcademicPeriod("");
    setStartDate("");
    setEndDate("");
    
}

AcademicCalendar::AcademicCalendar(const std::string& academicPeriod, const std::string& startDate, const std::string& endDate){
   setAcademicPeriod(academicPeriod);
   setStartDate(startDate);
   setEndDate(endDate);
}

void AcademicCalendar::setAcademicPeriod(const std::string& academicPeriod){
    if(academicPeriod.empty()){
            this->academicPeriod="Educational Year";
    }
    else{
        this->academicPeriod=academicPeriod;
    }
}

void AcademicCalendar::setStartDate(const std::string& startDate){
    if(startDate.empty()){
        this->startDate.parseDate("24.09.2026");
    }
    else{
        this->startDate.parseDate(startDate);
    }
}

void AcademicCalendar::setEndDate(const std::string& endDate){
    if(endDate.empty()){
        this->endDate.parseDate("30.06.2026");
    }
    else{
        this->endDate.parseDate(endDate);
    }
}

const std::string& AcademicCalendar::getAcademicPeriod() const{
    return academicPeriod;
}

  const std::string AcademicCalendar::getStartDateFormat()const{
          return getStartDate().DateFormat();  
    }
    const std::string AcademicCalendar::getEndDateFormat()const{
          return getEndDate().DateFormat();  
    }

     const Date& AcademicCalendar::getEndDate() const{
        return endDate;
    }
     const Date& AcademicCalendar::getStartDate() const{
        return startDate;
    }

    std::ostream& operator<<(std::ostream& os,const AcademicCalendar& academicCalendar){
         os<<"\n          "<<academicCalendar.getAcademicPeriod()<<"\nStart: "<<academicCalendar.getStartDateFormat()<<" - "<<academicCalendar.getEndDateFormat();
         return os;
    }

