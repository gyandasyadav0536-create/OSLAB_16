#include <iostream>
using namespace std;

int main()
{
    // STUDENT DETAILS
    cout << "====================================\n";
    cout << "          STUDENT DETAILS           \n";
    cout << "====================================\n";
    cout << "Name     : Dharamdas Yadav\n";
    cout << "Roll No. : 2500320100450\n";
    cout << "Class    : CSE-16\n";
    cout << "====================================\n\n";

    int nb, np;
    int block[20];
    int process[20];
    int n, f, pages[50], frame[10];
    int next = 0, faults = 0;              // next = frame holding the oldest page

    cout << "Enter number of pages: ";
    cin >> n;
    cout << "Enter reference string: ";
    for (int i = 0; i < n; i++) cin >> pages[i];
    cout << "Enter number of frames: ";
    cin >> f;

    for (int i = 0; i < f; i++) frame[i] = -1;   // -1 = empty frame

    // table heading: Page  F1  F2  F3 ...  Status
    cout << "\nPage\t";
    for (int i = 0; i < f; i++) cout << "F" << i + 1 << "\t";
    cout << "Status\n";

    for (int i = 0; i < n; i++)            // take each page one by one
    {
        bool hit = false;
        for (int j = 0; j < f; j++)        // is the page already in a frame?
            if (frame[j] == pages[i]) hit = true;

        if (!hit)                          // page fault
        {
            frame[next] = pages[i];        // replace the oldest page
            next = (next + 1) % f;         // next oldest frame (circular)
            faults++;
        }

        cout << pages[i] << "\t";          // print the page and all frames
        for (int j = 0; j < f; j++)
            if (frame[j] == -1) cout << "-\t";
            else cout << frame[j] << "\t";
        cout << (hit ? "Hit" : "Fault") << "\n";
    }

    int hits = n - faults;                 // every request is either a hit or a fault
    cout << "\nPage Faults = " << faults << "\n";
    cout << "Page Hits   = " << hits << "\n";
    cout << "Page Fault % = " << faults * 100.0 / n << "%\n";
    cout << "Page Hit %   = " << hits * 100.0 / n << "%\n";
    return 0;
}
