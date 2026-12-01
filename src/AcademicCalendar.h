#pragma once

#include <string>
#include <iostream>
#include "Date.h"

class AcademicCalendar{

    private:
    std::string academicPeriod;
    Date startDate;
    Date endDate;

    public:
    AcademicCalendar();
    ~AcademicCalendar();
    AcademicCalendar(const std::string& academicPeriod, const std::string& startDate, const std::string& endDate);
    void setAcademicPeriod(const std::string& academicPeriod);
    void setStartDate(const std::string& startDate);
    void setEndDate(const std::string& endDate);
    const std::string& getAcademicPeriod()const ;
     const std::string getStartDateFormat()const;
     const std::string getEndDateFormat()const;
    const Date& getEndDate() const;
    const Date& getStartDate() const; 
    friend std::ostream& operator<<(std::ostream& os,const AcademicCalendar& academicCalendar);
};

