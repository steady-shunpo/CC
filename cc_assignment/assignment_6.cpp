#include <iostream>
#include <string>
using namespace std;

class AirlineExpertSystem {
public:
    void scheduleFlight(int distance, int passengers, string urgency, string weather) {
        string aircraft;
        string priority;
        string decision;

        if (distance > 3000)
            aircraft = "Long-Haul Aircraft (Boeing 777)";
        else if (distance > 1000)
            aircraft = "Medium-Haul Aircraft (Airbus A320)";
        else
            aircraft = "Short-Haul Aircraft (ATR 72)";

        if (urgency == "high")
            priority = "High Priority - Immediate Scheduling";
        else if (urgency == "medium")
            priority = "Normal Priority";
        else
            priority = "Low Priority - Can be delayed";

        if (passengers > 180)
            aircraft = "High Capacity Aircraft (Boeing 787)";
        else if (passengers < 50)
            aircraft = "Small Aircraft (ATR 72)";

        if (weather == "bad")
            decision = "Delay flight due to bad weather";
        else
            decision = "Flight can be scheduled";

        cout << "\n--- Flight Schedule Decision ---\n";
        cout << "Assigned Aircraft: " << aircraft << endl;
        cout << "Priority Level: " << priority << endl;
        cout << "Final Decision: " << decision << endl;
    }
};

int main() {
    AirlineExpertSystem system;

    int distance, passengers;
    string urgency, weather;

    cout << "Enter Flight Details:\n";
    cout << "Distance (km): ";
    cin >> distance;
    cout << "Number of Passengers: ";
    cin >> passengers;
    cout << "Urgency (low/medium/high): ";
    cin >> urgency;
    cout << "Weather (good/bad): ";
    cin >> weather;

    system.scheduleFlight(distance, passengers, urgency, weather);

    return 0;
}