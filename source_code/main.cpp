#include <iostream>
using namespace std;

// Function to input and validate water usage data
void inputWaterUsage(double usage[5][7]) {
    for (int zone = 0; zone < 5; zone++) {
        cout << "\nEnter water usage for Zone " << zone + 1 << endl;
        for (int day = 0; day < 7; day++) {
            do {
                cout << " Day " << day + 1 << ": ";
                cin >> usage[zone][day];

                if (usage[zone][day] < 0 || usage[zone][day] > 10000) {
                    cout << " Invalid input! Enter value between 0 and 10000.\n";
                }
            } while (usage[zone][day] < 0 || usage[zone][day] > 10000);
        }
    }
}

// Function to calculate total weekly usage of a zone
double calculateWeeklyTotal(double usage[5][7], int zone) {
    double total = 0;
    for (int day = 0; day < 7; day++) {
        total += usage[zone][day];
    }
    return total;
}

// Function to detect possible leakage
bool detectLeakage(double zoneUsage[7]) {
    for (int i = 0; i < 5; i++) {
        if (zoneUsage[i] < zoneUsage[i + 1] &&
            zoneUsage[i + 1] < zoneUsage[i + 2]) {
            return true;
        }
    }
    return false;
}

int main() {
    double waterUsage[5][7];
    double weeklyTotal[5];
    double averageDaily[5];

    inputWaterUsage(waterUsage);

    int maxZone = 0;

    cout << "\n========== FINAL RESULTS ==========\n";

    for (int zone = 0; zone < 5; zone++) {
        weeklyTotal[zone] = calculateWeeklyTotal(waterUsage, zone);
        averageDaily[zone] = weeklyTotal[zone] / 7;

        cout << "\nZone " << zone + 1 << endl;
        cout << " Total Weekly Water Usage: " << weeklyTotal[zone] << " cubic meters\n";
        cout << " Average Daily Water Usage: " << averageDaily[zone] << " cubic meters\n";

        if (detectLeakage(waterUsage[zone])) {
            cout << " ? Possible Leakage Detected\n";
        }

        if (averageDaily[zone] > 8000) {
            cout << " ?? Overuse Alert\n";
        }

        if (weeklyTotal[zone] > weeklyTotal[maxZone]) {
            maxZone = zone;
        }
    }

    cout << "\nZone with Maximum Water Consumption: Zone "
         << maxZone + 1 << endl;

    return 0;
}
