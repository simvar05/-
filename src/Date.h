#pragma once

#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>


class Date{

    private:
    int d;
    int m;
    int y;
    int daysOfTheMonth[12];

    public:
    Date();
    Date(const int d, const int m,const int y);
    ~Date();
     int getDay() const;
     int getMonth() const;
     int getYear() const;

    void setDate(const int d, const int m, const int y);
    void parseDate(const std::string& dateFormat);
     bool ValidDate(const int d, const int m, const int y) const;
     bool ValidDate(const int d, const int m, const int y);
      std::string DateFormat() const;
      std::string DateFormat();

    
    friend std::ostream& operator<<(std::ostream& os,Date& date);
    
};