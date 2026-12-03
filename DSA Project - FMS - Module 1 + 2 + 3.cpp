#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int CalculatePriorityScore(string status, int delayMinutes)
{

    if (status == "Scheduled" || status == "scheduled")
    {
        return 100 + delayMinutes;
    }
    else if (status == "Delayed" || status == "delayed")
    {
        return 200 + delayMinutes;
    }
    else if (status == "Emergency" || status == "emergency")
    {
        return 300 + delayMinutes;
    }
    else
    {
        cout << "Invalid status!" << endl;
        return -1; 
    }
}

struct Node
{
    Node *left;
    Node *right;
    Node *p;

    int flightID;
    string Source;
    string Destination;
    string Airline;
    string departureTime;
    string arrivalTime;
    float flightDuration;
    int ticketPrice;
    string Status;
    bool hasSpecialNeeds;
    int delayMinutes;
    int PriorityScore;
    int DelayHours;
    int HoursEarly;

    Node() {}

    Node(int flightID, string source, string destination, string airline,
         string depTime, string arrTime, int tPrice, string status, bool specialNeeds, int delay)
    {
        this->flightID = flightID;
        this->Source = source;
        this->Destination = destination;
        this->Airline = airline;
        this->departureTime = depTime;
        this->arrivalTime = arrTime;
        this->ticketPrice = tPrice;
        if ((status == "Scheduled" || status == "scheduled") && delay > 0)
        {
            status = "Delayed";
        }
        this->Status = status;
        this->hasSpecialNeeds = specialNeeds;
        this->delayMinutes = delay;
        this->PriorityScore = CalculatePriorityScore(status, delay);
        this->HoursEarly = 0;
        this->DelayHours = 0;
        this->flightDuration = 0;

        left = nullptr;
        right = nullptr;
        p = nullptr;
    }

    Node(int flightID, string source, string destination, string airline, string depTime, string arrTime, float duration, int tPrice, string status, int delay)
    {
        this->flightID = flightID;
        this->Source = source;
        this->Destination = destination;
        this->Airline = airline;
        this->departureTime = depTime;
        this->arrivalTime = arrTime;
        this->flightDuration = duration;
        this->ticketPrice = tPrice;
        if ((status == "Scheduled" || status == "scheduled") && delay > 0)
            status = "Delayed";
        this->Status = status;
        this->hasSpecialNeeds = false;
        this->delayMinutes = delay;
        this->PriorityScore = CalculatePriorityScore(status, delay);
        this->HoursEarly = 0;
        this->DelayHours = 0;
        left = nullptr;
        right = nullptr;
        p = nullptr;
    }
};

class MaxHeap
{

public:
    void Heapify(Node A[], int i, int heapSize);

    void BuildHeap(Node A[], int n, int &heapSize);
    void HeapSort(Node A[], int n);
    int HeapMaximum(Node A[]);
    Node HeapExtractMaximum(Node A[], int &heapsize);
    void HeapIncreasePriority(Node A[], int i, int flightID, string status, int delMin, int &PriorityScore);
    void MaxHeapInsert(Node A[], int flightID, string source, string destination, string airline, string depTime, string arrTime, float dur, int price, string status, int delMin, int &heapsize);
    void DisplayHeap(Node A[], int heapsize);
    int FindFlightIndex(Node A[], int heapsize, int flightID);
    bool hasHigherPriority(const Node &a, const Node &b);
    void HeapIncreasePriority(Node A[], int i);
    bool IsValidHeap(Node A[], int heapsize);
    void ShowHeapArray(Node A[], int heapsize);
};

float timeToFloat(string t)
{
    return stoi(t.substr(0, 2)) + stoi(t.substr(3, 2)) / 100.0f;
}

class FlightBST : public MaxHeap
{

public:
    Node *root;

    FlightBST()
    {
        root = nullptr;
    }


    ~FlightBST() 
    {
         destroy(root); 
    }


    void destroy(Node *x) //left then right then parent so we don't loose parent first um yea (postorder)

    {
        if (x != nullptr) 
        {
             destroy(x->left); 
             destroy(x->right); 
             delete x; 
        }
    }

    void insert(int flightID, string source, string destination, string airline, string depTime, string arrTime, int tPrice, string status, bool hasSpecialNeeds)
    {

        if (search(flightID) != nullptr)
        {
            cout << "Flight already exists!" << endl;
            return;
        }

        Node *z = new Node(flightID, source, destination, airline, depTime, arrTime, tPrice, status, hasSpecialNeeds, 0);

        int d = (stoi(arrTime.substr(0, 2)) * 60 + stoi(arrTime.substr(3, 2))) - (stoi(depTime.substr(0, 2)) * 60 + stoi(depTime.substr(3, 2)));
        if (d < 0)
            d += 1440;
        z->flightDuration = d / 60.0f;

        Node *y = nullptr;
        Node *x = root;

        // Follow the FlightBST path until an empty child position is found.
        while (x != nullptr)
        {
            y = x;

            if (z->flightID < x->flightID)
                x = x->left;
            else
                x = x->right;
        }

        z->p = y;

        if (y == nullptr)
            root = z;
        else if (z->flightID < y->flightID)
            y->left = z;
        else
            y->right = z;
    }

    Node *search(int flightID)
    {
        Node *x = root;

        while (x != nullptr && x->flightID != flightID)
        {
            if (flightID < x->flightID)
                x = x->left;
            else
                x = x->right;
        }

        return x;
    }

    Node *minimum(Node *x)
    {
        // Keep moving left while a left child exists.
        if (x == nullptr)
            return nullptr;

        while (x->left != nullptr)
        {
            x = x->left;
        }

        return x;
    }

    void transplant(Node *u, Node *v)
    {
        // If u is the root, make v the new root.
        if (u == root)
        {
            root = v;
        }
        else if (u == u->p->left)
        {
            u->p->left = v;
        }
        else
        {
            u->p->right = v;
        }

        if (v != nullptr)
        {
            v->p = u->p;
        }
    }

    void deleteNode(Node *A, int flightID, int heapsize)
    {
        Node *z = search(flightID);
        int f = FindFlightIndex(A, heapsize, flightID);

        if (z == nullptr)
        {
            cout << "flightID not found.\n";
            return;
        }

        // int DelBchoice;

        if (f != 0)
        {
            cout << "Flight cannot be deleted as it is on the Departure Board!" << endl;
            // cout << "Would you like to Delete Flight From Departure Board? " <<endl;
            // cout << "1.Yes\n";
            // cout << "2.No\n";
            // cout << "Enter Bchoice: ";
            // if(DelBchoice == 1)
            // {

            // }
            return;
        }

        // CASE 1: z has no left child.
        // Replace z with its right child.
        if (z->left == nullptr)
        {
            transplant(z, z->right);
        }

        // CASE 2: z has a left child but no right child.
        else if (z->right == nullptr)
        {
            transplant(z, z->left);
        }

        // CASE 3 and CASE 4: z has both children.
        else
        {
            // Find the inorder successor.
            Node *y = minimum(z->right);

            // CASE 3: Successor is z's direct right child.
            if (y == z->right)
            {
                transplant(z, y);

                y->left = z->left;
                y->left->p = y;
            }

            // CASE 4: Successor is deeper inside z's right subtree.
            else
            {
                // Replace y with y's right child.
                transplant(y, y->right);

                // Attach z's original right subtree to y.
                y->right = z->right;
                y->right->p = y;

                // Replace z with y.
                transplant(z, y);

                // Attach z's original left subtree to y.
                y->left = z->left;
                y->left->p = y;
            }
        }

        delete z; // Free the memory for the removed node.
        cout << "\nFlight deleted successfully.\n";
    }

    float FlightDur(Node *A, int flightID, float arrTime, float depTime, int delayMinutes)
    {
        // Node* flightNode = search(flightID);

        if (A->Status == "Cancelled")
        {
            cout << "Flight is Cancelled.\n";
            return 0;       
        }

        int depHours = depTime;                      // since deptime is float and deep hrs is only int so it only extracts the digits before the point
        int depMinutes = (depTime - depHours) * 100; // this takes the digists after the decimal and miltiplies by 100 to get inutes!!! yayyyyy

        int arrHours = arrTime;
        int arrMinutes = (arrTime - arrHours) * 100;

        int totalDepMinutes = depHours * 60 + depMinutes + delayMinutes;
        int totalArrMinutes = arrHours * 60 + arrMinutes + delayMinutes;
        int duration;

        if (A->DelayHours == 0)
        {
            duration = (totalArrMinutes - totalDepMinutes) - (A->HoursEarly * 60);
        }
        else
        {
            duration = (totalArrMinutes - totalDepMinutes) + (A->DelayHours * 60);
        }

        if (duration < 0)
        {
            duration = duration + (24 * 60);
        }

        int hours = duration / 60;
        int minutes = duration % 60;

        cout << "Flight Duration: " << hours << " hours " << minutes << " minutes";
        return duration;
    }

    void FlightETA(Node *A, int flightID, float arrTime, float depTime, int delayMinutes)
    {
        // Node* flightNode = search(flightID);

        if (A->Status == "Cancelled")
        {
            return ;        
        }

        int depHours = depTime;                      // since deptime is float and deep hrs is only int so it only extracts the digits before the point
        int depMinutes = (depTime - depHours) * 100; // this takes the digists after the decimal and miltiplies by 100 to get inutes!!! yayyyyy

        int arrHours = arrTime;
        int arrMinutes = (arrTime - arrHours) * 100;

        int totalDepMinutes = depHours * 60 + depMinutes;
        int totalArrMinutes = arrHours * 60 + arrMinutes;
        int duration;

        if (A->DelayHours == 0)
        {
            duration = (totalArrMinutes - totalDepMinutes) - (A->HoursEarly * 60);
        }
        else
        {
            duration = (totalArrMinutes - totalDepMinutes) + (A->DelayHours * 60);
        }

        if (duration < 0)
        {
            duration = duration + (24 * 60);
        }

        int eta = totalDepMinutes + duration + delayMinutes;

        if (eta >= 1440)
        {
            eta = eta % 1440;
        }


        int ehours = eta / 60;
        int eminutes = eta % 60;

        cout << "\nEstimated Time of Arrival (ETA): " << (ehours < 10 ? "0" : "") << ehours << ":" << (eminutes < 10 ? "0" : "") << eminutes;


        if (eta > totalArrMinutes)
        {
            cout << "\nFlight is delayed.\n";
        }
        else if (eta < totalArrMinutes)
        {
            cout << "\nFlight is early.\n";
        }
        else
        {
            cout << "\nFlight is on time.\n";
        }
    }

    void display(Node *A, int flightId, string source, string destination, float depTime, float arrTime)
    {
        cout << "Flight ID: " << flightId << endl;
        cout << "Source: " << source << endl;
        cout << "Destination: " << destination << endl;
        cout << "Airline: " << A->Airline << endl;
        cout << "Ticket Price: " << A->ticketPrice << " PKR" << endl;
        cout << "Status: " << A->Status << endl;
        cout << "Departure Time: " << A->departureTime << endl;
        cout << "Arrival Time: " << A->arrivalTime << endl;
        FlightDur(A, flightId, arrTime, depTime, 0);
        FlightETA(A, flightId, arrTime, depTime, 0);
        cout << endl;
    }

    void inorder(Node *x)
    {
        if (x != nullptr)
        {
            inorder(x->left);

            display(x, x->flightID, x->Source, x->Destination,
                    timeToFloat(x->departureTime), timeToFloat(x->arrivalTime));

            inorder(x->right);
        }
    }

    bool specialNeeds(int flightId, bool specialNeeds)
    {
        if (specialNeeds)
        {
            cout << "Airline personnel of Flight " << flightId << " have been notified.\n";

            return true;
        }
        else
        {
            cout << "Thank you for providing the information.\n";

            return false;
        }
    }

    void BSTsaveToFile(Node *x, ofstream &out)
    {
        if (x != nullptr)
        {

            out << x->flightID << ","
                << x->Source << ","
                << x->Destination << ","
                << x->Airline << ",";
            out << x->departureTime << ",";
            out << x->arrivalTime << ",";
            out << x->flightDuration << ","
                << x->ticketPrice << ","
                << x->Status << ","
                << x->delayMinutes << ","
                << x->PriorityScore << ",";
            if (x->hasSpecialNeeds)
                out << "present";
            else
                out << "absent";

            out << endl;

            BSTsaveToFile(x->left, out);
            BSTsaveToFile(x->right, out);
        }
    }

    void BSTsaveRecords()
    {
        ofstream out("flights.txt");

        if (!out)
        {
            cout << "Error opening file.\n";
            return;
        }

        BSTsaveToFile(root, out);

        out.close();

        cout << "Flight records saved successfully.\n";
    }

    void BSTloadRecords()
    {
        ifstream in("flights.txt");

        if (!in)
        {
            cout << "Error opening file.\n";
            return;
        }

        string id, source, destination, airline, dep, arr, dur, price, status, delay, score, special;

        while (getline(in, id, ','))
        {

            getline(in, source, ',');
            getline(in, destination, ',');
            getline(in, airline, ',');
            getline(in, dep, ',');
            getline(in, arr, ',');
            getline(in, dur, ',');
            getline(in, price, ',');
            getline(in, status, ',');
            getline(in, delay, ',');
            getline(in, score, ',');
            getline(in, special);

            bool hasSpecialNeeds = (special == "present");

            if (search(stoi(id)) != nullptr)
                continue;

            insert(stoi(id), source, destination, airline, dep, arr, stoi(price), status, hasSpecialNeeds);

            Node *n = search(stoi(id));
            if (n != nullptr)
            {
                n->flightDuration = stof(dur);
                n->delayMinutes = stoi(delay);
                n->PriorityScore = CalculatePriorityScore(n->Status, n->delayMinutes);
            }
        }

        in.close();

        cout << "Flight records loaded successfully.\n";
    }

    void UpdateStatus(Node *A, int flightID, string newStatus, int DelayHours, int HoursEarly)
    {
        Node *flightNode = search(flightID);

        if (flightNode != nullptr)
        {
            flightNode->Status = newStatus;
            cout << "Flight status updated successfully.\n";

            flightNode->DelayHours = DelayHours;
            flightNode->HoursEarly = HoursEarly;

            FlightDur(A, flightID, timeToFloat(flightNode->arrivalTime), timeToFloat(flightNode->departureTime), 0);
            FlightETA(A, flightID, timeToFloat(flightNode->arrivalTime), timeToFloat(flightNode->departureTime), 0);
        }
        else
        {
            cout << "Flight not found.\n";
        }
    }
};

void UpdateBSTFlight(FlightBST &tree, int flightId, Node f)
{
    Node *t = tree.search(flightId);

    if (t != nullptr)
    {
        t->Status = f.Status;
        t->PriorityScore = f.PriorityScore;
        t->delayMinutes = f.delayMinutes;
    }
}

bool MaxHeap::hasHigherPriority(const Node &a, const Node &b)
{
    if (a.PriorityScore != b.PriorityScore)
    {
        return a.PriorityScore > b.PriorityScore;
    }
    else if (a.departureTime != b.departureTime)
    {   
        return a.departureTime < b.departureTime;
    }
    else
    {
        return a.flightID < b.flightID;
    }
}

void MaxHeap::Heapify(Node A[], int i, int heapSize)
{
    // TODO 1: Find the left child and right child of index i.
    int Left = 2 * i;
    int Right = (2 * i) + 1;

    // TODO 2: Assume the current node i is the largest.
    int Largest = i;

    // TODO 3: If the left child exists and is greater than A[i],
    //         update the index of the largest value.
    if (Left <= heapSize && hasHigherPriority(A[Left], A[Largest]))
    {
        Largest = Left;
    }

    // TODO 4: If the right child exists and is greater than
    //         the value at the current largest index,
    //         update the index of the largest value.
    if (Right <= heapSize && hasHigherPriority(A[Right], A[Largest]))
    {
        Largest = Right;
    }

    // TODO 5: If the largest index is not i:
    //         a) Exchange A[i] and A[largest].
    //         b) Call Heapify() again for the affected subtree.
    if (Largest != i)
    {
        Node temp = A[i];
        A[i] = A[Largest];
        A[Largest] = temp;

        Heapify(A, Largest, heapSize);
    }
}

void MaxHeap::BuildHeap(Node A[], int n, int &heapSize)
{
    // TODO 6: Set heapSize equal to n.
    heapSize = n;

    // TODO 7: Start i from n/2 and move backwards to 1.
    //         Call Heapify(A, i, heapSize) for each i.
    for (int i = n / 2; i >= 1; i--)
    {
        Heapify(A, i, heapSize);
    }
}

void MaxHeap::HeapSort(Node A[], int n)
{
    int heapSize;

    // TODO 8: Call BuildHeap().
    BuildHeap(A, n, heapSize);

    // TODO 9: Run a loop from i = n down to 2.
    //         a) Exchange A[1] and A[i].
    //         b) Decrease heapSize by 1.
    //         c) Call Heapify(A, 1, heapSize).
    for (int i = n; i >= 2; i--)
    {
        Node temp = A[1];
        A[1] = A[i];
        A[i] = temp;

        heapSize--;

        Heapify(A, 1, heapSize);
    }
}

int MaxHeap::HeapMaximum(Node A[])
{
    // TODO 11: Return the maximum value in the heap.
    return A[1].PriorityScore;
}

Node MaxHeap::HeapExtractMaximum(Node A[], int &heapsize)
{
    if (heapsize < 1)
    {
        cout << "No Flight available for takeoff!" << endl;
        return Node();
    }
    else
    {
        Node max = A[1];
        A[1] = A[heapsize];
        heapsize--;
        Heapify(A, 1, heapsize);
        return max;
    }
}


// same as the fucntion above but only No priority score bcs its changing the correct one that i already calculated!!!!!
void MaxHeap::HeapIncreasePriority(Node A[], int i)
{
    int Parent = i / 2;

    while (i > 1 && hasHigherPriority(A[i], A[Parent]))
    {
        Node temp = A[i];
        A[i] = A[Parent];
        A[Parent] = temp;
        i = Parent;
        Parent = i / 2;
    }
}
// int id, string src, string dest, string air, float dep, float arr, float dur, int price, string status, int delay
void MaxHeap::MaxHeapInsert(Node A[], int flightID, string source, string destination, string airline, string depTime, string arrTime, float dur, int price, string status, int delMin, int &heapsize)
{
    heapsize++;
    A[heapsize] = Node(flightID, source, destination, airline, depTime, arrTime, price, status, false, delMin);
    A[heapsize].flightDuration = dur;
    // HeapIncreasePriority(A, heapsize, flightID, status, delMin, PriorityScore);
    HeapIncreasePriority(A, heapsize);
}

void MaxHeap::DisplayHeap(Node A[], int heapsize)
{
    if (heapsize == 0)
    {
        cout << "Runway is empty!" << endl;
    }
    else
    {
        Node B[101];

        for (int i = 1; i <= heapsize; i++)
        {
            B[i] = A[i];
        }

        HeapSort(B, heapsize);

        cout << "======Registered Flights======\n";

        int count = 1;

        for (int i = heapsize; i >= 1; i--)
        {
            if(B[i].hasSpecialNeeds == true)
            {
                cout << "***SPECIAL NEEDS ALERT***\n";
            }
            cout << "\nFlight " << count << ":" << endl;
            cout << "Flight ID:         " << B[i].flightID << endl;
            cout << "Source:            " << B[i].Source << endl;
            cout << "Destination:       " << B[i].Destination << endl;
            cout << "Airline:           " << B[i].Airline << endl;
            cout << "Departure Time:    " << B[i].departureTime << endl;
            cout << "Arrival Time:      " << B[i].arrivalTime << endl;
            cout << "Flight Duration:   " << B[i].flightDuration << endl;
            cout << "Ticket Price:      " << B[i].ticketPrice << endl;
            cout << "Status:            " << B[i].Status << endl;
            cout << "Delay Minutes:     " << B[i].delayMinutes << endl;
            cout << "Priority Score:    " << B[i].PriorityScore << endl;

            if (B[i].Status == "Emergency")
            {
                cout << "Flight is in Emergency!\n";
            }

            count++;
        }

        cout << endl;
    }
}

void loadQueue(Node A[], int &heapSize)
{
    ifstream in("priority_flights.txt");
    if (!in)
    {
        cout << "No saved file found. Starting with an empty queue.\n";
        return;
    }

    heapSize = 0;
    string id, src, dest, air, dep, arr, dur, price, stat, delay, score;

    while (heapSize < 100 && getline(in, id, ','))
    {
        getline(in, src, ',');
        getline(in, dest, ',');
        getline(in, air, ',');
        getline(in, dep, ',');
        getline(in, arr, ',');
        getline(in, dur, ',');
        getline(in, price, ',');
        getline(in, stat, ',');
        getline(in, delay, ',');
        getline(in, score);

        heapSize++;
        A[heapSize] = Node(stoi(id), src, dest, air, dep, arr, stof(dur), stoi(price), stat, stoi(delay));
    }
    in.close();
}

void saveQueue(Node A[], int heapSize)
{
    ofstream out("priority_flights.txt");
    if (!out)
    {
        cout << "Error opening file for saving.\n";
        return;
    }

    for (int i = 1; i <= heapSize; i++)
    {
        out << A[i].flightID << ","
            << A[i].Source << ","
            << A[i].Destination << ","
            << A[i].Airline << ","
            << A[i].departureTime << ","
            << A[i].arrivalTime << ","
            << A[i].flightDuration << ","
            << A[i].ticketPrice << ","
            << A[i].Status << ","
            << A[i].delayMinutes << ","
            << A[i].PriorityScore << "\n";
    }

    out.close();
}

int MaxHeap::FindFlightIndex(Node A[], int heapsize, int flightID)
{
    for (int i = 1; i <= heapsize; i++)
    {
        if (A[i].flightID == flightID)
        {
            return i;
        }
    }
    return 0;
}

bool MaxHeap::IsValidHeap(Node A[], int heapsize)
{
    for (int i = 2; i <= heapsize; i++)
    {
        // A[i/2] is the parent of A[i]
        if (hasHigherPriority(A[i], A[i / 2]))
            return false; 
    }
    return true;
}

void MaxHeap::ShowHeapArray(Node A[], int heapsize)
{
    cout << "\n======HEAP ARRAY======\n"
         << endl;
    for (int i = 1; i <= heapsize; i++)
    {
        cout << "A[" << i << "] = Flight " << A[i].flightID << "  \nPriority Score: " << A[i].PriorityScore << " " << endl;
    }
    cout << "Heap property valid: " << (IsValidHeap(A, heapsize) ? "yep :)" : "no :(") << endl;
}


struct Edge
    {
        int destination;
        int flightID;
    };


class AirportGraph
{
private:
    static const int maxAirport = 100;
    static const int maxEdge = 100;

    

    string airports[maxAirport];
    Edge adj[maxAirport][maxEdge];
    int edgeCount[maxAirport];
    int airportCount;

    int getAirportIndex(const string &name) const
    {
        for (int i = 0; i < airportCount; i++)
            if (airports[i] == name)
                return i;
        return -1;
    }

    void addAirport(const string &name)
    {
        if (getAirportIndex(name) == -1 && airportCount < maxAirport)
        {
            airports[airportCount] = name;
            edgeCount[airportCount] = 0;
            airportCount++;
        }
    }

    void collectBSTAirports(Node *current)
    {
        if (current == nullptr)
            return;
        addAirport(current->Source);
        addAirport(current->Destination);
        collectBSTAirports(current->left);
        collectBSTAirports(current->right);
    }

    void addEdge(int from, int to, int flightID)
    {
        if (from < 0 || to < 0 || edgeCount[from] >= maxEdge)
            return;

        // Insert in ascending Flight ID order.
        int position = edgeCount[from];
        while (position > 0 && adj[from][position - 1].flightID > flightID)
        {
            adj[from][position] = adj[from][position - 1];
            position--;
        }
        adj[from][position].destination = to;
        adj[from][position].flightID = flightID;
        edgeCount[from]++;
    }

    int getFare(FlightBST &tree, int flightID) const
    {
        Node *flight = tree.search(flightID);
        return (flight == nullptr) ? 0 : flight->ticketPrice;
    }

    void printRoute(int routeAirports[], int airportNum,
                    int routeFlights[], int flightNum, int totalFare) const
    {
        cout << "Airports: ";
        for (int i = 0; i < airportNum; i++)
        {
            cout << airports[routeAirports[i]];
            if (i < airportNum - 1) cout << " -> ";
        }

        cout << "\nFlight IDs: ";
        for (int i = 0; i < flightNum; i++)
        {
            cout << routeFlights[i];
            if (i < flightNum - 1) cout << " -> ";
        }

        cout << "\nNumber of legs: " << flightNum;
        cout << "\nTotal fare: " << totalFare << " PKR\n";
    }

    void dfsRoutes(FlightBST &tree, int current, int destination,
                   int pathAirports[], int pathFlights[], int airportNum,
                   int flightNum, bool visited[], int totalFare,
                   int &routeCount, int &lowestFare,
                   int lowestAirports[], int &lowestAirportLength,
                   int lowestFlights[], int &lowestFlightLength)
    {
        if (current == destination)
        {
            routeCount++;
            cout << "\nRoute " << routeCount << ":\n";
            printRoute(pathAirports, airportNum, pathFlights,
                       flightNum, totalFare);

            if (totalFare < lowestFare)
            {
                lowestFare = totalFare;
                lowestAirportLength = airportNum;
                lowestFlightLength = flightNum;
                for (int i = 0; i < airportNum; i++)
                    lowestAirports[i] = pathAirports[i];
                for (int i = 0; i < flightNum; i++)
                    lowestFlights[i] = pathFlights[i];
            }
            return;
        }

        if (flightNum >= 4)
            return;

        for (int i = 0; i < edgeCount[current]; i++)
        {
            Edge e = adj[current][i];
            if (visited[e.destination])
                continue;

            Node *flight = tree.search(e.flightID);
            if (flight == nullptr)
                continue;

            visited[e.destination] = true;
            pathAirports[airportNum] = e.destination;
            pathFlights[flightNum] = e.flightID;

            dfsRoutes(tree, e.destination, destination,
                      pathAirports, pathFlights, airportNum + 1,
                      flightNum + 1, visited,
                      totalFare + flight->ticketPrice,
                      routeCount, lowestFare,
                      lowestAirports, lowestAirportLength,
                      lowestFlights, lowestFlightLength);

            visited[e.destination] = false;
        }
    }

public:
    AirportGraph()
    {
        airportCount = 0;
        for (int i = 0; i < maxAirport; i++)
            edgeCount[i] = 0;
    }

    void build(FlightBST &tree, Node A[], int heapSize)
    {
        airportCount = 0;
        for (int i = 0; i < maxAirport; i++)
            edgeCount[i] = 0;

        collectBSTAirports(tree.root);

        int validEdges = 0;
        for (int i = 1; i <= heapSize; i++)
        {
            Node *flight = tree.search(A[i].flightID);
            if (flight == nullptr)
            {
                cout << "Skipping heap entry: Flight ID " << A[i].flightID
                     << " does not exist in BST.\n";
                continue;
            }

            addAirport(flight->Source);
            addAirport(flight->Destination);
            int from = getAirportIndex(flight->Source);
            int to = getAirportIndex(flight->Destination);
            addEdge(from, to, flight->flightID);
            validEdges++;
        }

        cout << "\nAirport graph built successfully. Airports: "
             << airportCount << ", Edges: " << validEdges << "\n";
    }

    void displayNetwork(FlightBST &tree) const
    {
        cout << "\n========== AIRPORT NETWORK ==========\n";
        if (airportCount == 0)
        {
            cout << "No airports in the network.\n";
            return;
        }

        for (int i = 0; i < airportCount; i++)
        {
            cout << "\n" << airports[i] << ":\n";
            if (edgeCount[i] == 0)
            {
                cout << "  No outgoing flights.\n";
                continue;
            }

            for (int j = 0; j < edgeCount[i]; j++)
            {
                int id = adj[i][j].flightID;
                Node *flight = tree.search(id);
                if (flight != nullptr)
                    cout << "  Flight " << id << " -> "
                         << airports[adj[i][j].destination] << "\n";
            }
        }
        cout << "\nTotal airports: " << airportCount << "\n";
        int totalEdges = 0;
        for (int i = 0; i < airportCount; i++)
            totalEdges += edgeCount[i];
        cout << "Total edges: " << totalEdges << "\n";
    }

    void reachableAirports(const string &source) const
    {
        int start = getAirportIndex(source);
        if (start == -1)
        {
            cout << "Airport not found.\n";
            return;
        }

        bool visited[maxAirport] = {false};
        int q[maxAirport];
        int front = 0, rear = 0;
        visited[start] = true;
        q[rear++] = start;

        cout << "\nAirports reachable from " << source << ":\n";
        bool found = false;

        while (front < rear)
        {
            int current = q[front++];
            for (int i = 0; i < edgeCount[current]; i++)
            {
                int next = adj[current][i].destination;
                if (!visited[next])
                {
                    visited[next] = true;
                    q[rear++] = next;
                    cout << airports[next] << "\n";
                    found = true;
                }
            }
        }

        if (!found)
            cout << "No other airports are reachable.\n";
    }

    void fewestLegRoute(FlightBST &tree, const string &source,
                        const string &destination) const
    {
        int start = getAirportIndex(source);
        int finish = getAirportIndex(destination);
        if (start == -1 || finish == -1)
        {
            cout << "Airport not found.\n";
            return;
        }

        int parent[maxAirport];
        int d[maxAirport];
        int parentFlight[maxAirport];
        int q[maxAirport];
        for (int i = 0; i < airportCount; i++)
        {
            parent[i] = -1;
            d[i] = -1;
            parentFlight[i] = -1;
        }

        int front = 0, rear = 0;
        d[start] = 0;
        q[rear++] = start;

        while (front < rear)
        {
            int current = q[front++];
            for (int i = 0; i < edgeCount[current]; i++)
            {
                Edge e = adj[current][i];
                if (d[e.destination] == -1)
                {
                    parent[e.destination] = current;
                    d[e.destination] = d[current] + 1;
                    parentFlight[e.destination] = e.flightID;
                    q[rear++] = e.destination;
                }
            }
        }

        if (d[finish] == -1)
        {
            cout << "No route available from " << source
                 << " to " << destination << ".\n";
            return;
        }

        // Build backwards, then print arrays in reverse index order.
        int routeAirports[maxAirport];
        int routeFlights[maxAirport];
        int airportNum = 0, flightNum = 0;
        int current = finish;

        while (current != start)
        {
            routeAirports[airportNum++] = current;
            routeFlights[flightNum++] = parentFlight[current];
            current = parent[current];
        }
        routeAirports[airportNum++] = start;

        int totalFare = 0;
        for (int i = 0; i < flightNum; i++)
            totalFare += getFare(tree, routeFlights[i]);

        cout << "\n========== FEWEST-LEG ROUTE ==========\n";
        cout << "Airports: ";
        for (int i = airportNum - 1; i >= 0; i--)
        {
            cout << airports[routeAirports[i]];
            if (i > 0) cout << " -> ";
        }
        cout << "\nFlight IDs: ";
        for (int i = flightNum - 1; i >= 0; i--)
        {
            cout << routeFlights[i];
            if (i > 0) cout << " -> ";
        }
        cout << "\nNumber of legs: " << d[finish];
        cout << "\nTotal fare: " << totalFare << " PKR\n";
    }

    void allRoutes(FlightBST &tree, const string &source,
                   const string &destination)
    {
        int start = getAirportIndex(source);
        int finish = getAirportIndex(destination);
        if (start == -1 || finish == -1)
        {
            cout << "Airport not found.\n";
            return;
        }

        bool visited[maxAirport] = {false};
        int pathAirports[maxAirport];
        int pathFlights[5];
        int lowestAirports[maxAirport];
        int lowestFlights[5];
        int lowestAirportLength = 0, lowestFlightLength = 0;
        int routeCount = 0;
        int lowestFare = 2147483647;

        visited[start] = true;
        pathAirports[0] = start;
        cout << "\n========== ALL ROUTES ==========\n";

        dfsRoutes(tree, start, finish, pathAirports, pathFlights,
                  1, 0, visited, 0, routeCount, lowestFare,
                  lowestAirports, lowestAirportLength,
                  lowestFlights, lowestFlightLength);

        if (routeCount == 0)
        {
            cout << "No route available from " << source
                 << " to " << destination << ".\n";
            return;
        }

        cout << "\n========== LOWEST-FARE ROUTE ==========\n";
        printRoute(lowestAirports, lowestAirportLength,
                   lowestFlights, lowestFlightLength, lowestFare);
        cout << "*** LOWEST FARE: " << lowestFare << " PKR ***\n";
        cout << "Total routes found: " << routeCount << "\n";
    }
};

// Remove a flight from the heap while preserving the max-heap property.
void removeFlightFromHeap(MaxHeap &heap, Node A[], int &heapSize, int flightID)
{
    int index = heap.FindFlightIndex(A, heapSize, flightID);

    if (index == 0)
        return;

    A[index] = A[heapSize];
    heapSize--;

    if (index <= heapSize)
    {
        if (index > 1 && heap.hasHigherPriority(A[index], A[index / 2]))
            heap.HeapIncreasePriority(A, index);
        else
            heap.Heapify(A, index, heapSize);
    }
}


int main()
{
    FlightBST tree;
    tree.BSTloadRecords();

    //  cout << "\nChecking loaded flights:\n";
    // tree.inorder(tree.root);
    int Choice;
    int Bchoice;
    int flightId;
    string source;
    string destination;
    string airline;
    string depTime;
    string arrTime;
    int tPrice;
    string status;
    string specialNeeds;
    bool hasSpecialNeeds;
    int heapSize = 0;

    MaxHeap heap;
    AirportGraph graph;

    int delMin, Hchoice, n;
    // string specialNeeds;
    // bool hasSpecialNeeds;
    Node A[101];
    int index;

    loadQueue(A, heapSize);
    heap.BuildHeap(A, heapSize, heapSize);
    graph.build(tree, A, heapSize);

    do
    {

        cout << "\n================ FLIGHT MANAGEMENT SYSTEM ================\n ";
        cout << "Which System would you like to enter?" << endl;
        cout << "1. Flight Database\n";
        cout << "2. Runway Command\n";
        cout << "3. Airport Network (Module 3)\n";
        cout << "4. Exit\n";
        cout << "==========================================================\n";

        cout << "Enter your Choice: ";
        cin >> Choice;

        if (Choice == 1)
        {

            do
            {
                cout << "\n========== FLIGHT DATABASE ==========\n";
                cout << "1. Add New Flight\n";
                cout << "2. Search Flight\n";
                cout << "3. Delete Flight\n";
                cout << "4. Display All Flights (Ascending)\n";
                cout << "5. Calculate Flight Duration and ETA\n";
                cout << "6. Check if Flight has Special Needs\n";
                cout << "7. Save Flights to File\n";
                cout << "8. Load Flights from File\n";
                cout << "9. Update Status\n";
                cout << "0. Exit\n";
                cout << "==============================================\n";

                cout << "Enter your Choice: ";
                cin >> Bchoice;

                switch (Bchoice)
                {
                case 1:
                {
                    cout << "\nEnter flight ID: ";
                    cin >> flightId;


                    if (tree.search(flightId) != nullptr)
                    {
                        cout << "Flight already exists!\n";
                        break;
                    }

                    cout << "Enter source of flight: ";
                    cin >> source;

                    cout << "Enter destination of flight: ";
                    cin >> destination;

                    cout << "Enter airline of flight: ";
                    cin >> airline;

                    cout << "Enter departure time of flight: ";
                    cin >> depTime;

                    cout << "Enter arrival time of flight: ";
                    cin >> arrTime;

                    if (depTime.length() != 5 || depTime[2] != ':' || arrTime.length() != 5 || arrTime[2] != ':')
                    {
                        cout << "Please enter times in the correct format (HH:MM)!\n";
                        break;
                    }

                    cout << "Enter price of ticket: ";
                    cin >> tPrice;

                    cout << "\nAre there any people with disabilities or special needs on the flight? (present/absent): ";
                    cin >> specialNeeds;

                    // Make sure the user enters present or absent.
                    while (specialNeeds != "present" && specialNeeds != "absent")
                    {
                        cout << "Invalid input! Please enter present or absent: ";
                        cin >> specialNeeds;
                    }

                    hasSpecialNeeds = (specialNeeds == "present");

                    hasSpecialNeeds = tree.specialNeeds(
                        flightId,
                        hasSpecialNeeds);

                    tree.insert(flightId, source, destination, airline, depTime, arrTime, tPrice, "Scheduled", hasSpecialNeeds);

                    cout << "Flight Inserted Successfully!";

                    // cout << "\nChecking all flights after insertion:\n";
                    //  tree.inorder(tree.root);

                    break;
                }

                case 2:
                {
                    cout << "\nEnter Flight ID to search: ";
                    cin >> flightId;

                    Node *result = tree.search(flightId);

                    if (result != nullptr)
                    {
                        cout << "\nFlight found!\n";

                        if (result->hasSpecialNeeds)
                        {
                            cout << "\n*** SPECIAL NEEDS ***\n";
                            cout << "This flight has people with disabilities or special needs.\n";
                        }

                        cout << "\nFlight Record:\n";

                        tree.display(result, result->flightID, result->Source, result->Destination,
                                     timeToFloat(result->departureTime), timeToFloat(result->arrivalTime));
                    }
                    else
                    {
                        cout << "\nFlight not found.\n";
                    }

                    break;
                }

                case 3:
                {
                    cout << "\nEnter Flight ID to delete: ";
                    cin >> flightId;

                    Node *result = tree.search(flightId);

                    if (result != nullptr)
                    {
                        removeFlightFromHeap(heap, A, heapSize, flightId);
                        tree.deleteNode(A, flightId, heapSize);
                        graph.build(tree, A, heapSize);
                    }
                    else
                    {
                        cout << "\nFlight not found.\n";
                    }

                    break;
                }

                case 4:
                {
                    cout << "\nAll Flights (Ascending):\n";

                    tree.inorder(tree.root);

                    cout << endl;

                    break;
                }

                case 5:
                {
                    cout << "\nEnter Flight ID to calculate duration and ETA: ";
                    cin >> flightId;

                    Node *result = tree.search(flightId);

                    if (result != nullptr)
                    {
                        tree.FlightDur(result, flightId, timeToFloat(result->arrivalTime), timeToFloat(result->departureTime), 0);
                        tree.FlightETA(result, flightId, timeToFloat(result->arrivalTime), timeToFloat(result->departureTime), 0);
                    }
                    else
                    {
                        cout << "\nFlight not found.\n";
                    }

                    break;
                }

                case 6:
                {
                    cout << "\n========== SURPRISE FEATURE ==========\n";

                    cout << "Enter Flight ID: ";
                    cin >> flightId;

                    Node *result = tree.search(flightId);

                    if (result != nullptr)
                    {
                        if (result->hasSpecialNeeds)
                        {
                            cout << "\n*** SPECIAL NEEDS ALERT ***\n";

                            tree.specialNeeds(
                                result->flightID,
                                result->hasSpecialNeeds);
                        }
                        else
                        {
                            cout << "\nNo passengers with special needs on this flight.\n";
                        }
                    }
                    else
                    {
                        cout << "\nFlight not found.\n";
                    }

                    cout << "======================================\n";

                    break;
                }

                case 7:
                {
                    tree.BSTsaveRecords();

                    break;
                }

                case 8:
                {
                    tree.BSTloadRecords();
                    graph.build(tree, A, heapSize);

                    break;
                }

                case 9:
                {
                    cout << "\nEnter Flight ID to update status: ";
                    cin >> flightId;

                    Node *result = tree.search(flightId);

                    if (heap.FindFlightIndex(A, heapSize, flightId) != 0)
                    {
                        cout << "Flight is on the Departure Board. Use Runway Command to change it.\n";
                        break;
                    }

                    if (result == nullptr)
                    {

                        cout << "Flight Doesn't Exist!";
                        break;
                    }

                    cout << "Select Status:\n";
                    cout << "1. Scheduled\n";
                    cout << "2. Delayed\n";
                    cout << "3. Cancelled\n";
                    cout << "4. Early\n";
                    cout << "Enter your choice:" << endl;
                    int statusBchoice;
                    int hoursD = 0;
                    int hoursE = 0;
                    cin >> statusBchoice;

                    switch (statusBchoice)
                    {
                    case 1:
                    {
                        tree.UpdateStatus(result, flightId, "Scheduled", hoursD, hoursE);
                        break;
                    }
                    case 2:
                    {
                        cout << "Enter hours of Delay:  ";
                        cin >> hoursD;

                        if (hoursD < 1) 
                        {
                             cout << "Delay must be at least 1 hour.\n"; 
                             break; 
                        }

                        tree.UpdateStatus(result, flightId, "Delayed", hoursD, hoursE);
                        break;
                    }
                    case 3:
                    {
                        removeFlightFromHeap(heap, A, heapSize, flightId);
                        tree.deleteNode(A, flightId, heapSize);
                        graph.build(tree, A, heapSize);
                        break;
                    }
                    case 4:
                    {
                        cout << "How many hours ahead of time is the flight?";
                        cin >> hoursE;

                        if (hoursE < 1) 
                        {
                             cout << "Flight must be atleast an hour early.\n"; 
                             break; 
                        }
                        tree.UpdateStatus(result, flightId, "Early", hoursD, hoursE);
                        break;
                    }
                    default:
                    {
                        cout << "\nInvalid status.\n";
                    }
                    }

                    break;
                }

                case 0:
                {
                    tree.BSTsaveRecords();

                    cout << "\nExited Successfully!\n";

                    break;
                }

                default:
                {
                    cout << "\nInvalid Choice! Please enter a number between 0 and 9.\n";

                    break;
                }
                }

            } while (Bchoice != 0);
        }

        else if (Choice == 2)
        {

            do
            {
                cout << "\n\n========== RUNWAY COMMAND ==========" << endl;
                cout << "1. Register Flight" << endl;
                cout << "2. View Next Flight" << endl;
                cout << "3. Clear Flight for Takeoff" << endl;
                cout << "4. Declare Emergency" << endl;
                cout << "5. Report Flight Delay" << endl;
                cout << "6. Display Departure Board" << endl;
                cout << "7. Show Heap Array" << endl;
                cout << "0. Exit" << endl;

                cout << "\nEnter your Choice: ";
                cin >> Hchoice;

                switch (Hchoice)
                {

                case 1:
                {

                    if (heapSize >= 100)
                    {
                        cout << "Runway is full!" << endl;
                        break;
                    }

                    cout << "Enter Flight ID to Insert: " << endl;
                    cin >> flightId;

                    Node *f = tree.search(flightId);

                    if (f == nullptr)
                    {
                        cout << "There are no flights in the Flight Database!" << endl;
                        break;
                    }

                    if (heap.FindFlightIndex(A, heapSize, flightId) != 0)
                    {
                        cout << "This flight is already on the Runway!" << endl;
                        break;
                    }

                    cout << "Enter Status (Scheduled/Delayed): ";
                    cin >> status;
                    if (status != "Scheduled" && status != "scheduled" && status != "Delayed" && status != "delayed")
                    {
                        cout << "Invalid Status!" << endl;
                        break;
                    }
                    else if (status == "Delayed" || status == "delayed")
                    {
                        cout << "Enter Delay Minutes: ";
                        cin >> delMin;
                        if (delMin < 1 || delMin > 99)
                        {
                            cout << "Invalid Delay Minutes(1-99 only)!" << endl;
                            break;
                        }
                    }
                    else
                    {
                        delMin = 0;
                    }

                    heap.MaxHeapInsert(A, flightId, f->Source, f->Destination, f->Airline, f->departureTime, f->arrivalTime, f->flightDuration, f->ticketPrice, status, delMin, heapSize);
                    int n = heapSize;

                    UpdateBSTFlight(tree, flightId, A[heap.FindFlightIndex(A, heapSize, flightId)]);
                    graph.build(tree, A, heapSize);

                    cout << "New flight inserted!" << endl;

                    cout << "Priority Score of New Flight " << flightId << " :" << CalculatePriorityScore(status, delMin) << endl;

                    break;
                }

                case 2:
                {
                    if (heapSize == 0)
                    {
                        cout << "No Registered Flights yet!" << endl;
                    }
                    else
                    {
                        cout << "Highest Priority Flight ID: " << A[1].flightID << endl;
                        cout << "Priority Score: " << heap.HeapMaximum(A) << endl;
                        cout << "Source: " << A[1].Source << endl;
                        cout << "Destination: " << A[1].Destination << endl;
                        cout << "Status: " << A[1].Status << endl;
                    }

                    break;
                }

                case 3:
                {

                    if (heapSize == 0)
                    {
                        cout << "No Registered Flights yet!" << endl;
                    }
                    else
                    {
                        Node flight = heap.HeapExtractMaximum(A, heapSize);
                        graph.build(tree, A, heapSize);
                        cout << "Clear for Takeoff: " << endl;
                        cout << "Flight ID:         " << flight.flightID << endl;
                        cout << "Priority Score:    " << flight.PriorityScore << endl;
                        cout << "Source:            " << flight.Source << endl;
                        cout << "Destination:       " << flight.Destination << endl;
                        cout << "Airline:           " << flight.Airline << endl;
                        cout << "Departure Time:    " << flight.departureTime << endl;
                        cout << "Arrival Time:      " << flight.arrivalTime << endl;
                        cout << "Flight Duration:   " << flight.flightDuration << endl;
                        cout << "Ticket Price:      " << flight.ticketPrice << endl;
                        cout << "Status:            " << flight.Status << endl;
                        cout << "Delay Minutes:     " << flight.delayMinutes << endl;

                        n = heapSize;
                    }

                    break;
                }
                case 4:
                {
                    cout << "Enter Flight ID: ";
                    cin >> flightId;

                    int index = heap.FindFlightIndex(A, heapSize, flightId);

                    if (index == 0)
                    {
                        cout << "Flight Not Found!" << endl;
                    }
                    else
                    {
                        if (A[index].Status == "Emergency" || A[index].Status == "emergency")
                        {
                            cout << "Flight already has Emergency status!" << endl;
                            break;
                        }
                        else
                        {
                            A[index].Status = "Emergency";
                            A[index].PriorityScore = CalculatePriorityScore(A[index].Status, A[index].delayMinutes);
                            UpdateBSTFlight(tree, flightId, A[index]);
                            heap.HeapIncreasePriority(A, index);

                            cout << "Flight ID " << flightId << " has been declared as an Emergency Flight!" << endl;
                        }
                    }

                    break;
                }

                case 5:
                {
                    if (heapSize == 0)
                    {
                        cout << "No such Registered Flight yet!" << endl;
                    }
                    else
                    {
                        cout << "Enter Flight ID: ";
                        cin >> flightId;
                        cout << "Enter delay minutes: ";
                        cin >> delMin;

                        index = heap.FindFlightIndex(A, heapSize, flightId);

                        if (index == 0)
                        {
                            cout << "Flight not Found!" << endl;
                        }
                        else
                        {
                            if (delMin < 1 || delMin > 99)
                            {
                                cout << "Invalid delay minutes!(1-99)" << endl;
                            }
                            else
                            {
                                A[index].delayMinutes = A[index].delayMinutes + delMin;

                                if (A[index].delayMinutes > 99)
                                {
                                    A[index].delayMinutes = 99;
                                    cout << "Delay Minutes Capped" << endl;
                                }

                                if (A[index].Status == "Delayed" || A[index].Status == "delayed")
                                {
                                    A[index].Status = "Delayed";
                                }
                                else if (A[index].Status == "Emergency" || A[index].Status == "emergency")
                                {
                                    A[index].Status = "Emergency";
                                }
                                else
                                {
                                    A[index].Status = "Delayed";
                                }

                                tree.FlightDur(&A[index], flightId, timeToFloat(A[index].arrivalTime), timeToFloat(A[index].departureTime), delMin);
                                tree.FlightETA(&A[index], flightId, timeToFloat(A[index].arrivalTime), timeToFloat(A[index].departureTime), delMin);
                                A[index].PriorityScore = CalculatePriorityScore(A[index].Status, A[index].delayMinutes);
                                UpdateBSTFlight(tree, flightId, A[index]);
                                heap.HeapIncreasePriority(A, index);

                                cout << "Flight ID " << flightId << " has been delayed by " << delMin << " minutes!" << endl;
                            }
                        }
                    }
                    break;
                }

                case 6:
                {
                    if (heapSize == 0)
                    {
                        cout << "No Flights yet!" << endl;
                    }
                    else
                    {

                        heap.DisplayHeap(A, heapSize);

                        cout << endl;
                    }
                    break;
                }
                case 7:
                {
                    if (heapSize == 0)
                    {
                        cout << "Heap is Empty!" << endl;
                    }
                    else
                    {
                        heap.ShowHeapArray(A, heapSize);
                    }
                    break;
                }
                case 0:
                {
                    cout << "Exiting Runway..." << endl;
                    saveQueue(A, heapSize);
                    break;
                }

                default:
                {
                    cout << "Invalid Choice! Try again." << endl;
                }
                }

            } while (Hchoice != 0);
        }


        else if (Choice == 3)
        {
            int graphChoice;

            do
            {
                cout << "\n========== AIRPORT NETWORK ==========\n";
                cout << "1. Display Network\n";
                cout << "2. Reachable Airports (BFS)\n";
                cout << "3. Fewest-Leg Route (BFS)\n";
                cout << "4. All Routes (DFS)\n";
                cout << "0. Back to Main Menu\n";
                cout << "Enter your choice: ";
                cin >> graphChoice;

                if (graphChoice == 1)
                {
                    graph.displayNetwork(tree);
                }
                else if (graphChoice == 2)
                {
                    cout << "Enter source airport: ";
                    cin >> source;
                    graph.reachableAirports(source);
                }
                else if (graphChoice == 3)
                {
                    cout << "Enter source airport: ";
                    cin >> source;
                    cout << "Enter destination airport: ";
                    cin >> destination;
                    graph.fewestLegRoute(tree, source, destination);
                }
                else if (graphChoice == 4)
                {
                    cout << "Enter source airport: ";
                    cin >> source;
                    cout << "Enter destination airport: ";
                    cin >> destination;
                    graph.allRoutes(tree, source, destination);
                }
                else if (graphChoice != 0)
                {
                    cout << "Invalid choice.\n";
                }

            } while (graphChoice != 0);
        }

        tree.BSTsaveRecords();
        saveQueue(A, heapSize);

    } while (Choice != 4);

    return 0;
}
