#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <algorithm>
#include <fstream>

// =====================================================
// PASSENGER CLASS
// =====================================================
// Passenger()
// Passenger(string n, int a, char g)
// getName()
// getAge()
// getGender()


// =====================================================
// TRAIN CLASS
// =====================================================
// Train()
// getTrainNumber()
// getTrainName()
// getSource()
// getDestination()
// getJourneyDate()
// getDepartureTime()
// getBaseFare()
// getTotalBerths()
// display()


// =====================================================
// BOOKING CLASS
// =====================================================
// Booking()
// getPNR()
// getTrainNumber()
// getQuota()
// getStatus()
// getBerthNumber()
// getSequenceNumber()
// getFare()
// getPassenger()
// setStatus()
// setBerthNumber()
// display()


// =====================================================
// RAILWAY SYSTEM CLASS
// =====================================================

// FILE HANDLING
// fitText()
// getStatusName()
// getCurrentTimestamp()
// writeRule()
// saveTrainData()
// saveBookings()
// recordCancellation()
// initialiseCancellationFile()
// quotaName()


// FARE CALCULATION
// calculateFare()


// PASSENGER ELIGIBILITY
// validateQuota()


// FIND TRAIN
// findTrainIndex()


// GENERATE PNR
// generatePNR()


// CHECK BERTH OCCUPANCY
// isBerthOccupied()


// FIND AVAILABLE BERTH
// findAvailableBerth()


// COUNT AVAILABLE BERTHS
// countAvailableBerths()


// COUNT WAITLISTED PASSENGERS
// countWaitingList()


// WAITLIST POSITION
// getWaitlistPosition()


// DISPLAY QUOTA AVAILABILITY
// displayQuotaAvailability()


// INITIAL RANDOM CONFIRMED BOOKINGS
// generateInitialBookings()


// INITIAL RANDOM WAITLIST
// generateInitialWaitlist()


// FIND NEXT WAITLISTED PASSENGER
// findNextWaitlistedBooking()


// PROMOTE WAITLISTED PASSENGER
// promoteWaitlistedPassenger()


// INITIALISE TRAINS
// initialiseTrains()


// DISPLAY ALL TRAINS
// displayAllTrains()


// DISPLAY INDIVIDUAL TRAIN
// displayTrainDetails()


// MULTIPLE PASSENGER BOOKING
// bookTicket()


// CHECK PNR
// checkPNR()


// DISPLAY WAITLIST
// displayWaitlist()


// CANCEL PNR
// cancelTicket()


// CONFIRMATION ESTIMATE
// confirmationEstimate()


// DISPLAY ALL BOOKING RECORDS
// displayAllBookings()


// CONSTRUCTOR
// RailwaySystem()


// MAIN MENU
// run()


// =====================================================
// MAIN FUNCTION
// =====================================================
// main()

using namespace std;

// =====================================================
// ENUMERATIONS
// =====================================================

enum Quota
{
    GENERAL,
    LADIES,
    SENIOR,
    TATKAL
};

enum BookingStatus
{
    CONFIRMED,
    WAITLISTED,
    CANCELLED
};

// =====================================================
// PASSENGER CLASS
// =====================================================

class Passenger
{
private:
    string name;
    int age;
    char gender;

public:
    Passenger()
    {
        name = "";
        age = 0;
        gender = 'M';
    }

    Passenger(string n, int a, char g)
    {
        name = n;
        age = a;
        gender = g;
    }

    string getName() const { return name; }
    int getAge() const       { return age; }
    char getGender() const { return gender; }
};

// =====================================================
// TRAIN CLASS
// =====================================================

class Train
{
private:
    int trainNumber;
    string trainName;
    string source;
    string destination;
    string journeyDate;
    string departureTime;
    double baseFare;

    static const int TOTAL_BERTHS = 40;

public:
    Train(int number, string name, string from, string to,
          string date, string time, double fare)
    {
        trainNumber = number;
        trainName = name;
        source = from;
        destination = to;
        journeyDate = date;
        departureTime = time;
        baseFare = fare;
    }

    int getTrainNumber() const { return trainNumber; }
    string getTrainName() const { return trainName; }
    string getSource() const { return source; }
    string getDestination() const { return destination; }
    string getJourneyDate() const { return journeyDate; }
    string getDepartureTime() const { return departureTime; }
    double getBaseFare() const { return baseFare; }

    static int getTotalBerths()
    {
        return TOTAL_BERTHS;
    }

    void display() const
    {
        cout << "\nTrain Number : " << trainNumber;
        cout << "\nTrain Name   : " << trainName;
        cout << "\nFrom         : " << source;
        cout << "\nTo           : " << destination;
        cout << "\nJourney Date : " << journeyDate;
        cout << "\nDeparture    : " << departureTime;
        cout << "\nBase Fare    : Rs. " << baseFare << endl;
    }
};

// =====================================================
// BOOKING CLASS
// Each passenger has an individual record.
// Passengers booked together share the same PNR.
// =====================================================

class Booking
{
private:
    int pnr;
    int trainNumber;
    Passenger passenger;
    Quota quota;
    BookingStatus status;
    int berthNumber;
    double fare;
    int sequenceNumber;

public:
    Booking(int id, int train, Passenger p, Quota q,
            BookingStatus s, int berth, double amount,
            int sequence)
    {
        pnr = id;
        trainNumber = train;
        passenger = p;
        quota = q;
        status = s;
        berthNumber = berth;
        fare = amount;
        sequenceNumber = sequence;
    }

    int getPNR() const { return pnr; }
    int getTrainNumber() const { return trainNumber; }
    Quota getQuota() const { return quota; }
    BookingStatus getStatus() const { return status; }
    int getBerthNumber() const { return berthNumber; }
    int getSequenceNumber() const { return sequenceNumber; }
    double getFare() const { return fare; }
    Passenger getPassenger() const { return passenger; }

    void setStatus(BookingStatus s)
    {
        status = s;
    }

    void setBerthNumber(int berth)
    {
        berthNumber = berth;
    }

    void display() const
    {
        cout << "\nPassenger: " << passenger.getName();
        cout << "\nAge      : " << passenger.getAge();

        cout << "\nQuota    : ";

        if (quota == GENERAL) cout << "General";
        else if (quota == LADIES) cout << "Ladies";
        else if (quota == SENIOR) cout << "Senior Citizen";
        else cout << "Tatkal";

        cout << "\nFare     : Rs. "
        << fixed << setprecision(2) << fare << endl;



        cout << "\nStatus   : ";

        if (status == CONFIRMED) cout << "CONFIRMED";
        else if (status == WAITLISTED) cout << "WAITLISTED";
        else cout << "CANCELLED";

        if (status == CONFIRMED)
            cout << "\nBerth    : " << berthNumber;

        if (status == WAITLISTED)
            cout << "\nWaiting List Position: ";


    }
};

// =====================================================
// RAILWAY BOOKING SYSTEM
// =====================================================

class RailwaySystem
{
private:
    vector<Train> trains;
    vector<Booking> bookings;

    int nextPNR;
    int sequenceCounter;

    int quotaStart[4] = {1, 17, 33, 37};
    int quotaEnd[4]   = {16, 32, 36, 40};


    // -------------------------------------------------
    // FILE HANDLING
    // Saves records in a clean, aligned table format.
    // -------------------------------------------------

    string fitText(string value, int width)
    {
        for (int i = 0; i < (int)value.length(); i++)
        {
            if (value[i] == '\n' || value[i] == '\r' ||
                value[i] == '\t')
            {
                value[i] = ' ';
            }
        }

        if ((int)value.length() > width)
        {
            if (width > 3)
                value = value.substr(0, width - 3) + "...";
            else
                value = value.substr(0, width);
        }

        return value;
    }

    string getStatusName(BookingStatus status)
    {
        if (status == CONFIRMED)
            return "Confirmed";

        if (status == WAITLISTED)
            return "Waitlisted";

        return "Cancelled";
    }

    string getCurrentTimestamp()
    {
        time_t now = time(NULL);
        tm *localTime = localtime(&now);

        char buffer[40];

        if (localTime == NULL)
            return "Unknown";

        strftime(buffer, sizeof(buffer),
                 "%d-%m-%Y %I:%M:%S %p", localTime);

        return string(buffer);
    }

    void writeRule(ofstream &file, int width)
    {
        file << setfill('-') << setw(width) << ""
             << setfill(' ') << "\n";
    }

    // -------------------------------------------------
    // SAVE TRAIN DATA
    // -------------------------------------------------

    void saveTrainData()
    {
        ofstream file("Data/trains.txt");

        if (!file)
        {
            cout << "\nCould not open Data/trains.txt."
                 << "\nCheck that the Data folder exists.\n";
            return;
        }

        const int totalWidth = 105;

        file << "RAILWAY SYSTEM - TRAIN RECORDS\n";
        writeRule(file, totalWidth);

        file << left
             << setw(12) << "Train No."
             << setw(23) << "Train Name"
             << setw(17) << "Source"
             << setw(17) << "Destination"
             << setw(15) << "Journey Date"
             << setw(12) << "Departure"
             << right << setw(9) << "Fare"
             << "\n";

        writeRule(file, totalWidth);

        for (int i = 0; i < (int)trains.size(); i++)
        {
            file << left
                 << setw(12) << trains[i].getTrainNumber()
                 << setw(23) << fitText(trains[i].getTrainName(), 22)
                 << setw(17) << fitText(trains[i].getSource(), 16)
                 << setw(17) << fitText(trains[i].getDestination(), 16)
                 << setw(15) << trains[i].getJourneyDate()
                 << setw(12) << trains[i].getDepartureTime()
                 << right << setw(9)
                 << fixed << setprecision(2)
                 << trains[i].getBaseFare()
                 << "\n";
        }

        writeRule(file, totalWidth);
        file.close();
    }

    // -------------------------------------------------
    // SAVE BOOKING DATA
    // Rewrites the file with the latest booking records.
    // -------------------------------------------------

    void saveBookings()
    {
        ofstream file("Data/bookings.txt");

        if (!file)
        {
            cout << "\nCould not open Data/bookings.txt."
                 << "\nCheck that the Data folder exists.\n";
            return;
        }

        const int totalWidth = 126;

        file << "RAILWAY SYSTEM - BOOKING RECORDS\n";
        writeRule(file, totalWidth);

        file << left
             << setw(10) << "PNR"
             << setw(12) << "Train No."
             << setw(23) << "Passenger"
             << setw(6) << "Age"
             << setw(8) << "Gender"
             << setw(18) << "Quota"
             << setw(13) << "Status"
             << setw(9) << "Berth"
             << right << setw(11) << "Fare"
             << "\n";

        writeRule(file, totalWidth);

        for (int i = 0; i < (int)bookings.size(); i++)
        {
            Booking b = bookings[i];

            string berth = "-";

            if (b.getStatus() == CONFIRMED)
                berth = to_string(b.getBerthNumber());

            file << left
                 << setw(10) << b.getPNR()
                 << setw(12) << b.getTrainNumber()
                 << setw(23) << fitText(
                        b.getPassenger().getName(), 22)
                 << setw(6) << b.getPassenger().getAge()
                 << setw(8) << b.getPassenger().getGender()
                 << setw(18) << quotaName(b.getQuota())
                 << setw(13) << getStatusName(b.getStatus())
                 << setw(9) << berth
                 << right << setw(11)
                 << fixed << setprecision(2)
                 << b.getFare()
                 << "\n";
        }

        writeRule(file, totalWidth);
        file.close();
    }

    // -------------------------------------------------
    // RECORD CANCELLATION
    // Appends cancellation records to preserve history.
    // -------------------------------------------------

        void recordCancellation(const Booking &booking, double refund)
{
    const string fileName = "Data/cancellations.txt";

    // Check whether the file already contains its heading.
    ifstream check(fileName);
    string firstLine;
    bool hasHeader = false;

    if (check)
    {
        getline(check, firstLine);
        hasHeader = (firstLine == "RAILWAY SYSTEM - CANCELLATION HISTORY");
        check.close();
    }

    // Create the heading if it is missing.
    if (!hasHeader)
    {
        ofstream headerFile(fileName, ios::app);

        if (!headerFile)
        {
            cout << "\nCould not open cancellation file.\n";
            return;
        }

        headerFile << "RAILWAY SYSTEM - CANCELLATION HISTORY\n";
        headerFile << string(121, '-') << "\n";

        headerFile << left
                   << setw(10) << "PNR"
                   << setw(12) << "Train No."
                   << setw(23) << "Passenger"
                   << setw(18) << "Quota"
                   << setw(13) << "Old Status"
                   << right
                   << setw(11) << "Fare"
                   << setw(12) << "Refund"
                   << "   Cancellation Time\n";

        headerFile << string(121, '-') << "\n";
        headerFile.close();
    }

    // Append the cancellation record.
    ofstream file(fileName, ios::app);

    if (!file)
    {
        cout << "\nCould not open cancellation file.\n";
        return;
    }

    string passengerName =
        booking.getPassenger().getName().substr(0, 22);

    file << left
         << setw(10) << booking.getPNR()
         << setw(12) << booking.getTrainNumber()
         << setw(23) << passengerName
         << setw(18) << quotaName(booking.getQuota())
         << setw(13) << getStatusName(booking.getStatus())
         << right
         << setw(11) << fixed << setprecision(2)
         << booking.getFare()
         << setw(12) << refund
         << "   " << getCurrentTimestamp()
         << "\n";
}

    // -------------------------------------------------
    // INITIALISE CANCELLATION FILE
    // Creates the heading only when the file is new.
    // -------------------------------------------------

   void initialiseCancellationFile()
{
    const string heading = "RAILWAY SYSTEM - CANCELLATION HISTORY";

    ifstream input("Data/cancellations.txt");

    string firstLine;
    bool hasHeader = false;

    if (input)
    {
        getline(input, firstLine);
        hasHeader = (firstLine == heading);
        input.close();
    }

    if (hasHeader)
        return;

    input.open("Data/cancellations.txt");

    ofstream temp("Data/cancellations_temp.txt");

    if (!temp)
    {
        cout << "\nCould not initialise cancellation file.\n";
        return;
    }

    const int totalWidth = 121;

    temp << heading << "\n";
    temp << string(totalWidth, '-') << "\n";

    temp << left
         << setw(10) << "PNR"
         << setw(12) << "Train No."
         << setw(23) << "Passenger"
         << setw(18) << "Quota"
         << setw(13) << "Old Status"
         << right
         << setw(11) << "Fare"
         << setw(12) << "Refund"
         << "   Cancellation Time\n";

    temp << string(totalWidth, '-') << "\n";

    string line;

    while (getline(input, line))
    {
        if (!line.empty())
            temp << line << "\n";
    }

    input.close();
    temp.close();

    remove("Data/cancellations.txt");
    rename("Data/cancellations_temp.txt",
           "Data/cancellations.txt");
}
    // -------------------------------------------------
    // QUOTA NAME
    // -------------------------------------------------

    string quotaName(Quota q)
    {
        switch (q)
        {
            case GENERAL: return "General";
            case LADIES: return "Ladies";
            case SENIOR: return "Senior Citizen";
            case TATKAL: return "Tatkal";
        }

        return "Unknown";
    }

    // -------------------------------------------------
    // FARE CALCULATION
    // -------------------------------------------------

    double calculateFare(int trainIndex, Quota q)
    {
        double fare = trains[trainIndex].getBaseFare();

        if (q == TATKAL)
            fare += 200;

        return fare;
    }

    // -------------------------------------------------
    // PASSENGER ELIGIBILITY
    // -------------------------------------------------

    bool validateQuota(Passenger p, Quota q)
    {
        if (q == LADIES && p.getGender() != 'F')
        {
            cout << "\nLadies quota is only available "
                 << "for female passengers.\n";
            return false;
        }

        if (q == SENIOR && p.getAge() < 60)
        {
            cout << "\nSenior Citizen quota requires "
                 << "the passenger to be at least 60 years old.\n";
            return false;
        }

        return true;
    }

    // -------------------------------------------------
    // FIND TRAIN
    // -------------------------------------------------

    int findTrainIndex(int trainNumber)
    {
        for (int i = 0; i < (int)trains.size(); i++)
        {
            if (trains[i].getTrainNumber() == trainNumber)
                return i;
        }

        return -1;
    }

    // -------------------------------------------------
    // GENERATE PNR
    // -------------------------------------------------

    int generatePNR()
    {
        return nextPNR++;
    }

    // -------------------------------------------------
    // CHECK BERTH OCCUPANCY
    // -------------------------------------------------

    bool isBerthOccupied(int trainNumber, int berth)
    {
        for (int i = 0; i < (int)bookings.size(); i++)
        {
            if (bookings[i].getTrainNumber() == trainNumber &&
                bookings[i].getBerthNumber() == berth &&
                bookings[i].getStatus() == CONFIRMED)
            {
                return true;
            }
        }

        return false;
    }

    // -------------------------------------------------
    // FIND AVAILABLE BERTH
    // -------------------------------------------------

    int findAvailableBerth(int trainNumber, Quota q)
    {
        int index = (int)q;

        for (int berth = quotaStart[index];
             berth <= quotaEnd[index]; berth++)
        {
            if (!isBerthOccupied(trainNumber, berth))
                return berth;
        }

        return -1;
    }

    // -------------------------------------------------
    // COUNT AVAILABLE BERTHS
    // -------------------------------------------------

    int countAvailableBerths(int trainNumber, Quota q)
    {
        int count = 0;
        int index = (int)q;

        for (int berth = quotaStart[index];
             berth <= quotaEnd[index]; berth++)
        {
            if (!isBerthOccupied(trainNumber, berth))
                count++;
        }

        return count;
    }

    // -------------------------------------------------
    // COUNT WAITLISTED PASSENGERS
    // -------------------------------------------------

    int countWaitingList(int trainNumber, Quota q)
    {
        int count = 0;

        for (int i = 0; i < (int)bookings.size(); i++)
        {
            if (bookings[i].getTrainNumber() == trainNumber &&
                bookings[i].getQuota() == q &&
                bookings[i].getStatus() == WAITLISTED)
            {
                count++;
            }
        }

        return count;
    }

    // -------------------------------------------------
    // WAITLIST POSITION
    // -------------------------------------------------

    int getWaitlistPosition(int index)
    {
        int position = 0;

        int trainNumber = bookings[index].getTrainNumber();
        Quota q = bookings[index].getQuota();
        int sequence = bookings[index].getSequenceNumber();

        for (int i = 0; i < (int)bookings.size(); i++)
        {
            if (bookings[i].getTrainNumber() == trainNumber &&
                bookings[i].getQuota() == q &&
                bookings[i].getStatus() == WAITLISTED &&
                bookings[i].getSequenceNumber() <= sequence)
            {
                position++;
            }
        }

        return position;
    }

    // -------------------------------------------------
    // DISPLAY QUOTA AVAILABILITY
    // -------------------------------------------------

    void displayQuotaAvailability(int trainNumber)
    {
        cout << "\n------------------------------------------";
        cout << "\n             QUOTA AVAILABILITY";
        cout << "\n------------------------------------------\n";

        cout << left
             << setw(20) << "Quota"
             << setw(15) << "Available"
             << setw(15) << "Waiting List" << endl;

        for (int q = 0; q < 4; q++)
        {
            cout << left
                 << setw(20) << quotaName((Quota)q)
                 << setw(15)
                 << countAvailableBerths(trainNumber, (Quota)q)
                 << setw(15)
                 << countWaitingList(trainNumber, (Quota)q)
                 << endl;
        }

        cout << "------------------------------------------\n";
    }

    // -------------------------------------------------
    // INITIAL RANDOM CONFIRMED BOOKINGS
    // -------------------------------------------------

    void generateInitialBookings()
    {
        for (int t = 0; t < (int)trains.size(); t++)
        {
            int trainNumber = trains[t].getTrainNumber();

            for (int q = 0; q < 4; q++)
            {
                int capacity = quotaEnd[q] - quotaStart[q] + 1;
                int occupied = capacity * (40 + rand() % 36) / 100;

                for (int j = 0; j < occupied; j++)
                {
                    int berth = findAvailableBerth(
                        trainNumber, (Quota)q
                    );

                    if (berth == -1)
                        break;

                    Passenger p;

                    if (q == LADIES)
                        p = Passenger("Initial Female Passenger", 25, 'F');
                    else if (q == SENIOR)
                        p = Passenger("Initial Senior Passenger", 65, 'M');
                    else
                        p = Passenger("Initial Passenger", 30, 'M');

                    bookings.push_back(
                        Booking(
                            generatePNR(),
                            trainNumber,
                            p,
                            (Quota)q,
                            CONFIRMED,
                            berth,
                            calculateFare(t, (Quota)q),
                            sequenceCounter++
                        )
                    );
                }
            }
        }
    }

    // -------------------------------------------------
    // INITIAL RANDOM WAITLIST
    // -------------------------------------------------

    void generateInitialWaitlist()
    {
        for (int t = 0; t < (int)trains.size(); t++)
        {
            int trainNumber = trains[t].getTrainNumber();

            for (int q = 0; q < 4; q++)
            {
                int count = 1 + rand() % 2;

                for (int j = 0; j < count; j++)
                {
                    Passenger p;

                    if (q == LADIES)
                        p = Passenger("Initial Female Passenger", 24, 'F');
                    else if (q == SENIOR)
                        p = Passenger("Initial Senior Passenger", 65, 'M');
                    else
                        p = Passenger("Initial Passenger", 28, 'M');

                    bookings.push_back(
                        Booking(
                            generatePNR(),
                            trainNumber,
                            p,
                            (Quota)q,
                            WAITLISTED,
                            -1,
                            calculateFare(t, (Quota)q),
                            sequenceCounter++
                        )
                    );
                }
            }
        }
    }

    // -------------------------------------------------
    // FIND NEXT WAITLISTED PASSENGER
    // -------------------------------------------------

    int findNextWaitlistedBooking(int trainNumber, Quota q)
    {
        int selected = -1;
        int earliest = numeric_limits<int>::max();

        for (int i = 0; i < (int)bookings.size(); i++)
        {
            if (bookings[i].getTrainNumber() == trainNumber &&
                bookings[i].getQuota() == q &&
                bookings[i].getStatus() == WAITLISTED)
            {
                if (bookings[i].getSequenceNumber() < earliest)
                {
                    earliest = bookings[i].getSequenceNumber();
                    selected = i;
                }
            }
        }

        return selected;
    }

    // -------------------------------------------------
    // PROMOTE WAITLISTED PASSENGER
    // -------------------------------------------------

    void promoteWaitlistedPassenger(int trainNumber, Quota q)
    {
        int index = findNextWaitlistedBooking(trainNumber, q);

        if (index == -1)
            return;

        int berth = findAvailableBerth(trainNumber, q);

        if (berth == -1)
            return;

        bookings[index].setStatus(CONFIRMED);
        bookings[index].setBerthNumber(berth);

        cout << "\nWaitlisted passenger promoted!";
        cout << "\nPassenger: "
             << bookings[index].getPassenger().getName();
        cout << "\nPNR: " << bookings[index].getPNR();
        cout << "\nNew berth: " << berth << endl;
    }

    // -------------------------------------------------
    // INITIALISE TRAINS
    // -------------------------------------------------

    void initialiseTrains()
    {
        trains.push_back(Train(12601, "Chennai Express",
            "Bengaluru", "Chennai", "10-12-2026", "18:00", 450));

        trains.push_back(Train(12602, "Kochi Express",
            "Bengaluru", "Kochi", "11-12-2026", "20:30", 550));

        trains.push_back(Train(12603, "Mumbai Express",
            "Bengaluru", "Mumbai", "12-12-2026", "16:45", 700));

        trains.push_back(Train(12604, "Delhi Express",
            "Bengaluru", "New Delhi", "13-12-2026", "21:00", 900));

        trains.push_back(Train(12605, "Hyderabad Express",
            "Bengaluru", "Hyderabad", "14-12-2026", "19:15", 600));
    }

    // -------------------------------------------------
    // DISPLAY ALL TRAINS
    // -------------------------------------------------

    void displayAllTrains()
    {
        cout << "\n==========================================";
        cout << "\n              AVAILABLE TRAINS";
        cout << "\n==========================================";

        for (int i = 0; i < (int)trains.size(); i++)
        {
            trains[i].display();
            displayQuotaAvailability(trains[i].getTrainNumber());
        }
    }

    // -------------------------------------------------
    // DISPLAY INDIVIDUAL TRAIN
    // -------------------------------------------------

    void displayTrainDetails()
    {
        int number;

        cout << "\nEnter Train Number: ";
        cin >> number;

        int index = findTrainIndex(number);

        if (index == -1)
        {
            cout << "\nInvalid train number.\n";
            return;
        }

        trains[index].display();
        displayQuotaAvailability(number);
    }

    // -------------------------------------------------
    // MULTIPLE PASSENGER BOOKING
    // -------------------------------------------------

    void bookTicket()
    {
        int trainNumber;

        cout << "\nEnter Train Number: ";
        cin >> trainNumber;

        int trainIndex = findTrainIndex(trainNumber);

        if (trainIndex == -1)
        {
            cout << "\nInvalid train number.\n";
            return;
        }

        int passengerCount;

        cout << "\nEnter number of passengers (1-4): ";
        cin >> passengerCount;

        if (passengerCount < 1 || passengerCount > 4)
        {
            cout << "\nA PNR can contain a maximum of 4 passengers.\n";
            return;
        }

        cout << "\nSelect Quota";
        cout << "\n1. General";
        cout << "\n2. Ladies";
        cout << "\n3. Senior Citizen";
        cout << "\n4. Tatkal";
        cout << "\nEnter choice: ";

        int choice;
        cin >> choice;

        if (choice < 1 || choice > 4)
        {
            cout << "\nInvalid quota selection.\n";
            return;
        }

        Quota q = (Quota)(choice - 1);

        double fare = calculateFare(trainIndex, q);

        vector<Passenger> passengerList;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Collect passenger details first.

        for (int i = 0; i < passengerCount; i++)
        {
            string name;
            int age;
            char gender;

            cout << "\nPassenger " << i + 1;

            cout << "\nEnter Name: ";
            getline(cin, name);

            cout << "Enter Age: ";
            cin >> age;

            cout << "Enter Gender (M/F): ";
            cin >> gender;

            gender = toupper(gender);

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (name.empty() || age <= 0 ||
                (gender != 'M' && gender != 'F'))
            {
                cout << "\nInvalid passenger details. "
                     << "Booking cancelled.\n";
                return;
            }

            Passenger p(name, age, gender);

            if (!validateQuota(p, q))
            {
                cout << "\nBooking cancelled. Please restart "
                     << "with eligible passenger details.\n";
                return;
            }

            passengerList.push_back(p);
        }

        // Check waiting-list capacity before booking.

        int currentWaiting = countWaitingList(trainNumber, q);

        int availableWaitingSlots = 10 - currentWaiting;

        int passengersNeedingWaitlist = 0;
        int availableBerths = countAvailableBerths(trainNumber, q);

        if (passengerCount > availableBerths)
        {
            passengersNeedingWaitlist =
                passengerCount - availableBerths;
        }

        if (passengersNeedingWaitlist > availableWaitingSlots)
        {
            cout << "\nNot enough waiting-list capacity for "
                 << "this group booking.\n";
            return;
        }

        int pnr = generatePNR();

        cout << "\n==========================================";
        cout << "\n             BOOKING SUMMARY";
        cout << "\n==========================================";

        cout << "\nPNR Number : " << pnr;
        cout << "\nTrain      : " << trains[trainIndex].getTrainName();
        cout << "\nQuota      : " << quotaName(q);
        cout << "\nPassengers : " << passengerCount;
        cout << "\nFare Each  : Rs. " << fare;
        cout << "\nTotal Fare : Rs. "
             << fare * passengerCount;

        // Create a separate booking record for each passenger.
        // All passengers share the same PNR.

        for (int i = 0; i < passengerCount; i++)
        {
            int berth = findAvailableBerth(trainNumber, q);

            BookingStatus status;

            if (berth != -1)
                status = CONFIRMED;
            else
                status = WAITLISTED;

            bookings.push_back(
                Booking(
                    pnr,
                    trainNumber,
                    passengerList[i],
                    q,
                    status,
                    berth,
                    fare,
                    sequenceCounter++
                )
            );

            cout << "\n\nPassenger: "
                 << passengerList[i].getName();

            if (status == CONFIRMED)
            {
                cout << "\nStatus: CONFIRMED";
                cout << "\nBerth: " << berth;
            }
            else
            {
                int index = (int)bookings.size() - 1;

                cout << "\nStatus: WAITLISTED";
                cout << "\nWaiting List Position: "
                     << getWaitlistPosition(index);
            }
        }

        cout << "\n\n==========================================";
        cout << "\nBooking completed!";
        cout << "\nAll passengers share PNR: " << pnr;
        cout << "\n==========================================\n";

        saveBookings();
        displayQuotaAvailability(trainNumber);
    }

    // -------------------------------------------------
    // CHECK PNR
    // Displays every passenger under the PNR.
    // -------------------------------------------------

    void checkPNR()
    {
        int pnr;

        cout << "\nEnter PNR Number: ";
        cin >> pnr;

        bool found = false;

        cout << "\n==========================================";
        cout << "\n               PNR DETAILS";
        cout << "\n==========================================";

        for (int i = 0; i < (int)bookings.size(); i++)
        {
            if (bookings[i].getPNR() == pnr)
            {
                found = true;

                cout << "\n\nPassenger " << i + 1;
                bookings[i].display();

                if (bookings[i].getStatus() == WAITLISTED)
                {
                    cout << getWaitlistPosition(i) << endl;
                }
            }
        }

        if (!found)
            cout << "\nPNR not found.\n";
    }

    // -------------------------------------------------
    // DISPLAY WAITLIST
    // -------------------------------------------------

    void displayWaitlist()
    {
        int trainNumber;

        cout << "\nEnter Train Number: ";
        cin >> trainNumber;

        if (findTrainIndex(trainNumber) == -1)
        {
            cout << "\nInvalid train number.\n";
            return;
        }

        bool found = false;

        cout << "\n==========================================";
        cout << "\n               WAITING LIST";
        cout << "\n==========================================";

        for (int q = 0; q < 4; q++)
        {
            cout << "\n\n" << quotaName((Quota)q) << " Quota";
            cout << "\n------------------------------------------";

            vector<int> indexes;

            for (int i = 0; i < (int)bookings.size(); i++)
            {
                if (bookings[i].getTrainNumber() == trainNumber &&
                    bookings[i].getQuota() == (Quota)q &&
                    bookings[i].getStatus() == WAITLISTED)
                {
                    indexes.push_back(i);
                }
            }

            sort(indexes.begin(), indexes.end(),
                [this](int a, int b)
                {
                    return bookings[a].getSequenceNumber() <
                           bookings[b].getSequenceNumber();
                });

            if (indexes.empty())
            {
                cout << "\nNo passengers waiting.\n";
                continue;
            }

            cout << "\n"
                 << left
                 << setw(12) << "Position"
                 << setw(15) << "PNR"
                 << setw(25) << "Passenger" << endl;

            for (int j = 0; j < (int)indexes.size(); j++)
            {
                int index = indexes[j];
                found = true;

                cout << left
                     << setw(12) << j + 1
                     << setw(15) << bookings[index].getPNR()
                     << setw(25)
                     << bookings[index].getPassenger().getName()
                     << endl;
            }
        }

        if (!found)
            cout << "\nNo passengers are currently waitlisted.\n";
    }

    // -------------------------------------------------
    // CANCEL PNR
    // Cancels all passengers under the same PNR.
    // -------------------------------------------------

    void cancelTicket()
    {
        int pnr;

        cout << "\nEnter PNR Number to Cancel: ";
        cin >> pnr;

        vector<int> indexes;

        for (int i = 0; i < (int)bookings.size(); i++)
        {
            if (bookings[i].getPNR() == pnr &&
                bookings[i].getStatus() != CANCELLED)
            {
                indexes.push_back(i);
            }
        }

        if (indexes.empty())
        {
            cout << "\nNo active booking found for this PNR.\n";
            return;
        }

        double totalFare = 0;

        for (int i = 0; i < (int)indexes.size(); i++)
            totalFare += bookings[indexes[i]].getFare();

        cout << "\nPassengers under this PNR: "
             << indexes.size();

        cout << "\nTotal Fare: Rs. " << totalFare;

        cout << "\n\nSelect Cancellation Time";
        cout << "\n1. More than 48 hours before departure";
        cout << "\n2. Between 12 and 48 hours before departure";
        cout << "\n3. Less than 12 hours before departure";
        cout << "\n4. Tatkal confirmed ticket";
        cout << "\nEnter choice: ";

        int choice;
        cin >> choice;

        if (choice < 1 || choice > 4)
        {
            cout << "\nInvalid choice.\n";
            return;
        }

        double totalRefund = 0;
        int releasedBerths[4] = {0, 0, 0, 0};

        // Record original statuses before changing any booking.
        for (int i = 0; i < (int)indexes.size(); i++)
        {
            int index = indexes[i];
            Booking cancelledBooking = bookings[index];
            double refund = 0;

            if (cancelledBooking.getStatus() == CONFIRMED)
            {
                int quotaIndex = (int)cancelledBooking.getQuota();
                releasedBerths[quotaIndex]++;

                if (cancelledBooking.getQuota() != TATKAL && choice != 4)
                {
                    if (choice == 1)
                        refund = cancelledBooking.getFare() * 0.80;
                    else if (choice == 2)
                        refund = cancelledBooking.getFare() * 0.50;
                }

                totalRefund += refund;
            }

            recordCancellation(cancelledBooking, refund);
            bookings[index].setStatus(CANCELLED);
            bookings[index].setBerthNumber(-1);
        }

        cout << "\nTicket group cancelled successfully.";
        cout << "\nTotal Refund: Rs. "
             << fixed << setprecision(2)
             << totalRefund << endl;

        int trainNumber = bookings[indexes[0]].getTrainNumber();

        // Promote only for berths that were actually confirmed and released.
        for (int q = 0; q < 4; q++)
        {
            for (int j = 0; j < releasedBerths[q]; j++)
            {
                promoteWaitlistedPassenger(trainNumber, (Quota)q);
            }
        }

        saveBookings();
        displayQuotaAvailability(trainNumber);
    }

    // -------------------------------------------------
    // CONFIRMATION ESTIMATE
    // -------------------------------------------------

    void confirmationEstimate()
    {
        int trainNumber;
        int position;
        int choice;

        cout << "\nEnter Train Number: ";
        cin >> trainNumber;

        if (findTrainIndex(trainNumber) == -1)
        {
            cout << "\nInvalid train number.\n";
            return;
        }

        cout << "\nSelect Quota";
        cout << "\n1. General";
        cout << "\n2. Ladies";
        cout << "\n3. Senior Citizen";
        cout << "\n4. Tatkal";
        cout << "\nEnter choice: ";

        cin >> choice;

        if (choice < 1 || choice > 4)
        {
            cout << "\nInvalid quota selection.\n";
            return;
        }

        cout << "\nEnter Waiting List Position: ";
        cin >> position;

        if (position <= 0)
        {
            cout << "\nInvalid position.\n";
            return;
        }

        Quota q = (Quota)(choice - 1);

        int available = countAvailableBerths(trainNumber, q);
        int waiting = countWaitingList(trainNumber, q);

        cout << "\n==========================================";
        cout << "\n          CONFIRMATION ESTIMATE";
        cout << "\n==========================================";

        cout << "\nTrain Number     : " << trainNumber;
        cout << "\nQuota            : " << quotaName(q);
        cout << "\nWaiting Position : " << position;
        cout << "\nAvailable Berths : " << available;
        cout << "\nCurrent Waitlist : " << waiting;

        if (position <= available)
        {
            cout << "\n\nEstimated Chance: Very High";
        }
        else if (position <= available + 2)
        {
            cout << "\n\nEstimated Chance: Moderate";
        }
        else if (position <= available + 5)
        {
            cout << "\n\nEstimated Chance: Low";
        }
        else
        {
            cout << "\n\nEstimated Chance: Very Low";
        }

        cout << "\n\nThis is only a rough estimate.";
        cout << "\nActual confirmation depends on cancellations "
             << "within the same train and quota.\n";
    }

    // -------------------------------------------------
    // DISPLAY ALL BOOKING RECORDS
    // -------------------------------------------------

    void displayAllBookings()
    {
        cout << "\n==========================================";
        cout << "\n               BOOKING RECORDS";
        cout << "\n==========================================";

        if (bookings.empty())
        {
            cout << "\nNo booking records available.\n";
            return;
        }

        for (int i = 0; i < (int)bookings.size(); i++)
        {
            cout << "\n------------------------------------------";
            cout << "\nPNR: " << bookings[i].getPNR();
            bookings[i].display();
        }
    }

public:

    // -------------------------------------------------
    // CONSTRUCTOR
    // -------------------------------------------------

    RailwaySystem()
    {
        nextPNR = 100001;
        sequenceCounter = 1;

        srand((unsigned int)time(NULL));

        initialiseTrains();
        saveTrainData();
        initialiseCancellationFile();

        generateInitialBookings();
        generateInitialWaitlist();
        saveBookings();
    }

    // -------------------------------------------------
    // MAIN MENU
    // -------------------------------------------------

    void run()
    {
        int choice;

        do
        {
            cout << "\n\n==========================================";
            cout << "\n       RAILWAY BOOKING SYSTEM";
            cout << "\n==========================================";

            cout << "\n1. View All Trains and Availability";
            cout << "\n2. View Individual Train Details";
            cout << "\n3. Book Ticket";
            cout << "\n4. Check PNR Status";
            cout << "\n5. View Waiting List";
            cout << "\n6. Cancel Ticket";
            cout << "\n7. Estimate Waiting List Confirmation";
            cout << "\n8. View All Booking Records";
            cout << "\n9. Exit";

            cout << "\n\nEnter your choice: ";
            cin >> choice;

            switch (choice)
            {
                case 1: displayAllTrains(); break;
                case 2: displayTrainDetails(); break;
                case 3: bookTicket(); break;
                case 4: checkPNR(); break;
                case 5: displayWaitlist(); break;
                case 6: cancelTicket(); break;
                case 7: confirmationEstimate(); break;
                case 8: displayAllBookings(); break;

                case 9:
                    cout << "\nThank you for using the system!\n";
                    break;

                default:
                    cout << "\nInvalid choice. Try again.\n";
            }

        } while (choice != 9);
    }
}   ;

// =====================================================
// MAIN FUNCTION
// =====================================================

int main()
{
    RailwaySystem railway;
    railway.run();

    return 0;
}
