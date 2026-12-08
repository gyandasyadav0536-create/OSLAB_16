#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    int AT[n], BT[n], FT[n], TAT[n], WT[n];
    float avgWT = 0, avgTAT = 0;

    // Input Arrival Time and Burst Time
    for (int i = 0; i < n; i++) {
        cout << "Enter AT & BT of P" << i + 1 << ": ";
        cin >> AT[i] >> BT[i];
    }

    // Finish Time calculation
    FT[0] = AT[0] + BT[0];
    for (int i = 1; i < n; i++) {
        if (AT[i] > FT[i - 1]) {
            FT[i] = AT[i] + BT[i];  // CPU idle time considered
        } else {
            FT[i] = FT[i - 1] + BT[i];
        }
    }

    // Turnaround Time and Waiting Time
    for (int i = 0; i < n; i++) {
        TAT[i] = FT[i] - AT[i];
        WT[i] = TAT[i] - BT[i];
        avgWT += WT[i];
        avgTAT += TAT[i];
    }

    // Output
    cout << "\nP\tAT\tBT\tFT\tTAT\tWT\n";
    for (int i = 0; i < n; i++) {
        cout << "P" << i + 1 << "\t" << AT[i] << "\t" << BT[i] << "\t"
             << FT[i] << "\t" << TAT[i] << "\t" << WT[i] << endl;
    }

    cout << "\nAverage WT = " << avgWT / n;
    cout << "\nAverage TAT = " << avgTAT / n << endl;

    return 0;
}
