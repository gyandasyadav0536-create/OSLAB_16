#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
using namespace std;

// Function to check whether the system is in a safe state
bool isSafe(vector<int> available,
            vector<vector<int>> allocation,
            vector<vector<int>> need,
            int n, int m,
            vector<int>& safeSequence)
{
    vector<int> work = available;
    vector<bool> finish(n, false);
    int count = 0;

    while (count < n)
    {
        bool found = false;

        for (int i = 0; i < n; i++)
        {
            if (finish[i] == false)
            {
                bool canExecute = true;

                for (int j = 0; j < m; j++)
                {
                    if (need[i][j] > work[j])
                    {
                        canExecute = false;
                        break;
                    }
                }

                if (canExecute)
                {
                    for (int j = 0; j < m; j++)
                        work[j] += allocation[i][j];

                    finish[i] = true;
                    safeSequence.push_back(i);
                    count++;
                    found = true;
                }
            }
        }

        if (found == false)
            return false;
    }

    return true;
}

// Display Allocation, Maximum and Need matrices in one table
void displayAllMatrices(vector<vector<int>> allocation,
                        vector<vector<int>> maxDemand,
                        vector<vector<int>> need,
                        int n, int m)
{
    cout << "\n========== BANKER'S ALGORITHM MATRICES ==========\n";
    cout << left << setw(10) << "Process"
         << setw(18) << "Allocation"
         << setw(18) << "Maximum"
         << "Need\n";

    cout << left << setw(10) << "";
    for (int j = 0; j < m; j++)
        cout << setw(5) << ("A" + to_string(j));
    cout << "   ";
    for (int j = 0; j < m; j++)
        cout << setw(5) << ("A" + to_string(j));
    cout << "   ";
    for (int j = 0; j < m; j++)
        cout << setw(5) << ("A" + to_string(j));
    cout << "\n";

    for (int i = 0; i < n; i++)
    {
        cout << left << setw(10) << ("P" + to_string(i + 1));

        for (int j = 0; j < m; j++)
            cout << setw(5) << allocation[i][j];
        cout << "   ";

        for (int j = 0; j < m; j++)
            cout << setw(5) << maxDemand[i][j];
        cout << "   ";

        for (int j = 0; j < m; j++)
            cout << setw(5) << need[i][j];

        cout << endl;
    }
}

// Display the safe sequence
void displaySequence(vector<int> safeSequence)
{
    cout << "\nSafe Sequence: ";
    for (int i = 0; i < safeSequence.size(); i++)
    {
        cout << "P" << safeSequence[i] + 1;
        if (i != safeSequence.size() - 1)
            cout << " -> ";
    }
    cout << endl;
}

int main()
{
    int n, m;

    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter number of resources: ";
    cin >> m;

    if (n <= 0 || m <= 0)
    {
        cout << "Invalid number of processes or resources.\n";
        return 0;
    }

    vector<int> available(m);
    vector<vector<int>> maxDemand(n, vector<int>(m));
    vector<vector<int>> allocation(n, vector<int>(m));
    vector<vector<int>> need(n, vector<int>(m));

    cout << "\nEnter Available resources:\n";
    for (int j = 0; j < m; j++)
    {
        cin >> available[j];
        if (available[j] < 0)
        {
            cout << "Invalid resource value.\n";
            return 0;
        }
    }

    cout << "\nEnter Maximum matrix:\n";
    for (int i = 0; i < n; i++)
    {
        cout << "Process P" << i + 1 << ": ";
        for (int j = 0; j < m; j++)
        {
            cin >> maxDemand[i][j];
            if (maxDemand[i][j] < 0)
            {
                cout << "Invalid resource value.\n";
                return 0;
            }
        }
    }

    cout << "\nEnter Allocation matrix:\n";
    for (int i = 0; i < n; i++)
    {
        cout << "Process P" << i + 1 << ": ";
        for (int j = 0; j < m; j++)
        {
            cin >> allocation[i][j];

            if (allocation[i][j] < 0 ||
                allocation[i][j] > maxDemand[i][j])
            {
                cout << "Invalid allocation value.\n";
                return 0;
            }

            need[i][j] = maxDemand[i][j] - allocation[i][j];
        }
    }

    // Display all three matrices together
    displayAllMatrices(allocation, maxDemand, need, n, m);

    cout << "\nAvailable Resources: ";
    for (int j = 0; j < m; j++)
        cout << available[j] << " ";
    cout << endl;

    // Check the initial system state
    vector<int> safeSequence;

    if (isSafe(available, allocation, need, n, m, safeSequence))
    {
        cout << "\nInitial System State: SAFE";
        displaySequence(safeSequence);
    }
    else
    {
        cout << "\nInitial System State: UNSAFE";
        cout << "\nResource request cannot be processed.\n";
        return 0;
    }

    // Resource Request Algorithm
    int p;
    cout << "\nEnter requesting process number (1 to " << n << "): ";
    cin >> p;

    if (p < 1 || p > n)
    {
        cout << "Invalid process number.\n";
        return 0;
    }
    p--;

    vector<int> request(m);
    cout << "Enter resource request:\n";
    for (int j = 0; j < m; j++)
    {
        cin >> request[j];
        if (request[j] < 0)
        {
            cout << "Invalid resource request.\n";
            return 0;
        }
    }

    // Check Request <= Need
    for (int j = 0; j < m; j++)
    {
        if (request[j] > need[p][j])
        {
            cout << "\nError: Request exceeds process Need.\n";
            return 0;
        }
    }

    // Check Request <= Available
    for (int j = 0; j < m; j++)
    {
        if (request[j] > available[j])
        {
            cout << "\nResources are not available. Process must wait.\n";
            return 0;
        }
    }

    // Temporarily allocate the requested resources
    for (int j = 0; j < m; j++)
    {
        available[j] -= request[j];
        allocation[p][j] += request[j];
        need[p][j] -= request[j];
    }

    // Check safety after temporary allocation
    safeSequence.clear();

    if (isSafe(available, allocation, need, n, m, safeSequence))
    {
        cout << "\nResource Request GRANTED.";
        cout << "\nSystem remains in a SAFE state.";
        displaySequence(safeSequence);

        displayAllMatrices(allocation, maxDemand, need, n, m);

        cout << "\nUpdated Available Resources: ";
        for (int j = 0; j < m; j++)
            cout << available[j] << " ";
        cout << endl;
    }
    else
    {
        // Roll back the temporary allocation
        for (int j = 0; j < m; j++)
        {
            available[j] += request[j];
            allocation[p][j] -= request[j];
            need[p][j] += request[j];
        }

        cout << "\nResource Request DENIED.";
        cout << "\nGranting the request would make the system UNSAFE.";

        displayAllMatrices(allocation, maxDemand, need, n, m);

        cout << "\nAvailable Resources: ";
        for (int j = 0; j < m; j++)
            cout << available[j] << " ";
        cout << endl;
    }

    return 0;
}


//Dharamdas Yadav
//cse-16
//roll no-2500320100450
//group-2