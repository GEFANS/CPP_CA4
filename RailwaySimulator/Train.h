
#ifndef TRAIN_H
#define TRAIN_H

#include <iostream>
#include <string>
using namespace std;

enum BerthType
{
    LOWER,
    MIDDLE,
    UPPER,
    SIDE_LOWER,
    SIDE_UPPER
};

enum QuotaType
{
    GENERAL,
    TATKAL,
    LADIES,
    SENIOR_CITIZEN
};

enum BookingStatus
{
    CONFIRMED,
    WAITING,
    REJECTED,
    CANCELLED
};

class Train
{
private:
    int trainNumber;
    string trainName;
    string source;
    string destination;

public:
    Train();

    Train(int number, string name,
          string src, string dest);

    void displayTrain() const;

    int getTrainNumber() const;
    string getTrainName() const;
};

#endif
