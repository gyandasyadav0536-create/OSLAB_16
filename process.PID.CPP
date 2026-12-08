#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdlib>

using namespace std;

int main()
{
    
    cout << "Before fork: Only ONE process. PID = "
         << getpid() << endl;

    int pid = fork();

  
    if (pid < 0)
    {
        cout << "Error: Process could not be created." << endl;
        return 1;
    }
    else if (pid == 0)
    {
        cout << "Child: I am created. My PID = "
             << getpid()
             << ", My Parent PID = "
             << getppid() << endl;

        cout << "Child: I am terminating now." << endl;
    }
   
    else
    {
        cout << "Parent: I created a child process with PID = "
             << pid << endl;

     
        wait(NULL);

        cout << "Parent: Child has terminated." << endl;
    }

    return 0;
}