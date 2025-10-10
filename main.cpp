#include <iostream>
#include <queue>
#include <vector>
#include <iomanip>
#include <stdlib.h>
#include <time.h>

using namespace std;

// Customer struct stores when they arrived and how long they need for service
struct Customer
{
    int arrivalTime;
    int serviceTime;
};

// Generate random number of arrivals per minute based on probabilities
int getArrivals()
{
    float r = rand() / float(RAND_MAX);
    if (r <= 0.80)
    {
        return 0; // 80% chance no one arrives
    }
    else if (r <= 0.95)
    {
        return 1; // 15% chance 1 customer
    }
    else if (r <= 0.98)
    {
        return 2; // 3% chance 2 customers
    }
    else if (r <= 0.99)
    {
        return 3; // 1% chance 3 customers
    }
    else
    {
        return 4; // 1% chance 4 customers
    }
}

// Generate service time (in minutes) for each customer based on distribution
int getServiceTime()
{
    float r = rand() / float(RAND_MAX);
    if (r <= 0.30)
    {
        return 1;
    }
    else if (r <= 0.60)
    {
        return 2;
    }
    else if (r <= 0.80)
    {
        return 3;
    }
    else if (r <= 0.90)
    {
        return 4;
    }
    else if (r <= 0.95)
    {
        return 5;
    }
    else
    {
        return 6;
    }
}

// Main simulation function
void simulateBank(int simulationTime, int noOfTellers, int noOfExpressWindows)
{
    queue<Customer> mainQueue;                  // Regular customers
    queue<Customer> expressQueue;               // Customers with serviceTime = 1
    vector<int> tellerTimeLeft(noOfTellers, 0); // Time left for each teller
    int expressTimeLeft = 0;                    // Time left for express teller (if any)

    // Performance tracking variables
    int totalCustomersServed = 0;
    int totalWaitTime = 0;
    int maxWaitTime = 0;
    int mainLineTime = 0;
    int expressLineTime = 0;

    // Simulation loop: one iteration = one minute
    for (int currentTime = 0; currentTime < simulationTime; ++currentTime)
    {

        // New arrivals for current time
        int arrivals = getArrivals();
        for (int i = 0; i < arrivals; ++i)
        {
            Customer c;
            c.arrivalTime = currentTime;
            c.serviceTime = getServiceTime();

            // If express window exists and this is a 1-minute customer
            if (noOfExpressWindows == 1 && c.serviceTime == 1)
            {
                // If express queue busy and main is empty we assign to main
                if (!expressQueue.empty() && mainQueue.empty())
                    mainQueue.push(c);
                else
                    expressQueue.push(c);
            }
            else
            {
                mainQueue.push(c);
            }
        }

        // Process express window
        if (noOfExpressWindows == 1)
        {
            if (expressTimeLeft > 0)
                expressTimeLeft--; // Express teller is busy

            // Express teller free
            if (expressTimeLeft == 0 && !expressQueue.empty())
            {
                Customer c = expressQueue.front();
                expressQueue.pop();
                int waitTime = currentTime - c.arrivalTime;
                totalWaitTime += waitTime;
                maxWaitTime = max(maxWaitTime, waitTime);
                expressTimeLeft = c.serviceTime;
                totalCustomersServed++;
            }
        }

        // Process all regular tellers
        for (int t = 0; t < noOfTellers; ++t)
        {
            if (tellerTimeLeft[t] > 0)
            {
                tellerTimeLeft[t]--; // Teller currently busy
            }

            // If teller free, serve next waiting customer
            if (tellerTimeLeft[t] == 0 && !mainQueue.empty())
            {
                Customer c = mainQueue.front();
                mainQueue.pop();
                int waitTime = currentTime - c.arrivalTime;
                totalWaitTime += waitTime;
                maxWaitTime = max(maxWaitTime, waitTime);
                tellerTimeLeft[t] = c.serviceTime;
                totalCustomersServed++;
            }
        }

        // Track line existence time
        if (!mainQueue.empty())
            mainLineTime++;
        if (noOfExpressWindows == 1 && !expressQueue.empty())
            expressLineTime++;
    }

    /*
    --------------------------------------------------------------------------------------------------------------------------
    Results Assumptions:
    - We are not considering customers still waiting in the queue after the end of the simulation time.
    - Only served customers are included in the analysis.
    - Customers are counted as "served" when they start service.
    - If the service time extends beyond the simulation period, they are still included in totalCustomersServed.
    - This is standard in queue-based simulations focusing on wait times, not on service completion after the simulation ends.
    --------------------------------------------------------------------------------------------------------------------------
    */

    float averageWaitingTime = totalCustomersServed ? float(totalWaitTime) / totalCustomersServed : 0.0;
    float mainLinePercentage = float(mainLineTime) / simulationTime * 100;
    float expressLinePercentage = noOfExpressWindows == 1 ? float(expressLineTime) / simulationTime * 100 : 0.0;
    cout << fixed << setprecision(2);
    cout << "------------------ Simulation Summary ------------------\n";
    cout << "Number of tellers: " << noOfTellers << endl;
    cout << "Total customers served: " << totalCustomersServed << endl;
    cout << "Average waiting time: " << averageWaitingTime << " minutes\n";
    cout << "Maximum waiting time: " << maxWaitTime << " minutes\n";
    cout << "Percent of time there was a line in MAIN line: " << mainLinePercentage << "%\n";
    if (noOfExpressWindows == 1)
    {
        cout << "Percent of time there was a line in EXPRESS line: " << expressLinePercentage << "%\n";
    }
    else
    {
        cout << "No express window used in this simulation.\n";
    }

    cout << "--------------------------------------------------------\n";
    cout << "End of current simulation. \n";
}

int main()
{
    for (int sim = 1; sim <= 6; ++sim)
    {
        cout << "\n========================================================\n";
        cout << "\nSimulation Number # : " << sim << endl;

        int simulationTime, noOfTellers, noOfExpressWindows;
        cout << "Enter total simulation time (minutes) or -1 to exit: ";
        cin >> simulationTime;
        if (simulationTime == -1)
        {
            break;
        }
        cout << "Enter number of regular tellers: ";
        cin >> noOfTellers;
        cout << "Enter number of express windows (0 or 1): ";
        cin >> noOfExpressWindows;

        // Validate express window input
        while (noOfExpressWindows < 0 || noOfExpressWindows > 1)
        {
            cout << "Invalid Entry. Enter number of express windows (0 or 1): ";
            cin >> noOfExpressWindows;
        }

        // Random seed based on system clock
        int seed = clock() % 100;
        cout << "Seed: " << seed << endl;
        srand(seed);

        // Run the simulation
        simulateBank(simulationTime, noOfTellers, noOfExpressWindows);
    }

    cout << "\nEnd of all simulations.\n";
    return 0;
}