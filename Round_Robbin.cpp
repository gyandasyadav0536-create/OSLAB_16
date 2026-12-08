#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

struct Process {
    int id, at, bt, rt, ct, tat, wt;
};

bool compArrival(Process p1, Process p2) {
    return p1.at < p2.at;
}

bool compID(Process p1, Process p2) {
    return p1.id < p2.id;
}

int main() {
    int n, quantum;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter time quantum: ";
    cin >> quantum;

    vector<Process> p(n);
    for(int i = 0; i < n; i++) {
        p[i].id = i + 1;
        cout << "Enter Arrival Time and Burst Time for Process " << i + 1 << ": ";
        cin >> p[i].at >> p[i].bt;
        p[i].rt = p[i].bt;
    }

    sort(p.begin(), p.end(), compArrival);

    queue<int> q;
    int currentTime = 0;
    int completed = 0;
    vector<bool> inQueue(n, false);

    if (p[0].at > 0) {
        currentTime = p[0].at;
    }
    
    q.push(0);
    inQueue[0] = true;
    int idx = 1;

    while (completed < n) {
        int i = q.front();
        q.pop();

        if (p[i].rt > quantum) {
            p[i].rt -= quantum;
            currentTime += quantum;
        } else {
            currentTime += p[i].rt;
            p[i].rt = 0;
            p[i].ct = currentTime;
            p[i].tat = p[i].ct - p[i].at;
            p[i].wt = p[i].tat - p[i].bt;
            completed++;
        }

        while (idx < n && p[idx].at <= currentTime) {
            if (!inQueue[idx]) {
                q.push(idx);
                inQueue[idx] = true;
            }
            idx++;
        }

        if (p[i].rt > 0) {
            q.push(i);
        }

        if (q.empty() && completed < n) {
            if (idx < n) {
                currentTime = max(currentTime, p[idx].at);
                q.push(idx);
                inQueue[idx] = true;
                idx++;
            }
        }
    }

    sort(p.begin(), p.end(), compID);

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    for(int i = 0; i < n; i++) {
        cout << p[i].id << "\t" << p[i].at << "\t" << p[i].bt << "\t"
             << p[i].ct << "\t" << p[i].tat << "\t" << p[i].wt << "\n";
    }

    return 0;
}