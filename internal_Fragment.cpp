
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

    // TAKE INPUT
    cout << "Enter number of memory blocks: ";
    cin >> nb;

    cout << "Enter size of each block: ";
    for (int i = 0; i < nb; i++)
        cin >> block[i];

    cout << "Enter number of processes: ";
    cin >> np;

    cout << "Enter size of each process: ";
    for (int i = 0; i < np; i++)
        cin >> process[i];

    // RUN THREE MEMORY ALLOCATION ALGORITHMS
    for (int choice = 1; choice <= 3; choice++)
    {
        bool used[20] = {false};
        int total = 0;

        if (choice == 1)
            cout << "\n----- FIRST FIT -----\n";

        if (choice == 2)
            cout << "\n----- BEST FIT -----\n";

        if (choice == 3)
            cout << "\n----- WORST FIT -----\n";

        cout << "Process\tSize\tBlock\tBlock Size\tInternal Fragmentation\n";

        for (int i = 0; i < np; i++)
        {
            int chosen = -1;

            for (int j = 0; j < nb; j++)
            {
                if (used[j] == true || block[j] < process[i])
                    continue;

                // FIRST FIT
                if (choice == 1)
                {
                    chosen = j;
                    break;
                }

                // BEST FIT
                else if (choice == 2)
                {
                    if (chosen == -1 || block[j] < block[chosen])
                        chosen = j;
                }

                // WORST FIT
                else
                {
                    if (chosen == -1 || block[j] > block[chosen])
                        chosen = j;
                }
            }

            // MEMORY ALLOCATION
            if (chosen != -1)
            {
                used[chosen] = true;

                int fragment = block[chosen] - process[i];
                total = total + fragment;

                cout << "P" << i + 1 << "\t"
                     << process[i] << "\t"
                     << chosen + 1 << "\t"
                     << block[chosen] << "\t\t"
                     << fragment << "\n";
            }
            else
            {
                cout << "P" << i + 1 << "\t"
                     << process[i]
                     << "\t-\t-\t\tNot Allocated\n";
            }
        }

        cout << "Total Internal Fragmentation = "
             << total << "\n";
    }

    return 0;
}
