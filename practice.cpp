#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <queue>
#include <climits>
#include <algorithm>
#include <iomanip>
#include <cctype>

using namespace std;

// Node abong weights er jonno struct
struct Edge {
    int destinationNode;
    int fare; // Taka
    int time; // Minutes
};

// Global variables
unordered_map<string, int> locationToId;
unordered_map<int, string> idToLocation;
unordered_map<string, string> lowerToCanonical; // Case-insensitive input helper
int nodeCounter = 0;
vector<vector<Edge>> adj;

// Helper: Trim leading & trailing whitespace
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// Helper: Convert string to lowercase
string toLowerStr(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return tolower(c);
    });
    return s;
}

// Location add korar function
void addLocation(string name) {
    if (locationToId.find(name) == locationToId.end()) {
        locationToId[name] = nodeCounter;
        idToLocation[nodeCounter] = name;
        lowerToCanonical[toLowerStr(name)] = name;
        nodeCounter++;
        adj.push_back(vector<Edge>());
    }
}

// Route add korar function (Undirected: Dui dik thekei jawa jay)
void addRoute(string u, string v, int fare, int time) {
    if (locationToId.find(u) == locationToId.end()) addLocation(u);
    if (locationToId.find(v) == locationToId.end()) addLocation(v);

    int idU = locationToId[u];
    int idV = locationToId[v];
    
    // Undirected graph dhore kaj kora hoyeche (Ek rastay asha-jawa jay)
    adj[idU].push_back({idV, fare, time});
    adj[idV].push_back({idU, fare, time});
}

// User-friendly input resolver (Case-insensitive & alias support)
string resolveLocationName(string input) {
    string cleaned = trim(input);
    string lower = toLowerStr(cleaned);

    // Direct case-insensitive match
    if (lowerToCanonical.find(lower) != lowerToCanonical.end()) {
        return lowerToCanonical[lower];
    }

    // Common abbreviations / aliases in Rajshahi
    if (lower == "vu" || lower == "varendra" || lower == "kharkhari") return "Kharkhari (VU)";
    if (lower == "ruet" || lower == "kazla") return "Kazla";
    if (lower == "ru" || lower == "binodpur" || lower == "varsity") return "Binodpur";
    if (lower == "shaheb bazar" || lower == "saheb bazar" || lower == "zero point") return "Zero Point";
    if (lower == "new market" || lower == "newmarket" || lower == "rani bazar") return "New Market";
    if (lower == "rmch" || lower == "medical" || lower == "laxmipur") return "Laxmipur";
    if (lower == "airport" || lower == "biman chattar") return "Biman Chattar";
    if (lower == "stadium" || lower == "terokhadia") return "Terokhadia";
    if (lower == "station" || lower == "shiroil" || lower == "railgate") return "Railgate";
    if (lower == "padma" || lower == "boro kuthi" || lower == "padma garden") return "Padma Garden";

    return "";
}

// Dijkstra's Algorithm implementation
void findOptimalRoute(string startNode, string endNode, int priority) {
    string resolvedStart = resolveLocationName(startNode);
    string resolvedEnd = resolveLocationName(endNode);

    if (resolvedStart.empty() || resolvedEnd.empty()) {
        cout << "\n[!] Error: Invalid Location Name! Please check spelling from the available list.\n";
        return;
    }

    int startId = locationToId[resolvedStart];
    int endId = locationToId[resolvedEnd];

    if (startId == endId) {
        cout << "\n[i] You are already at your destination (" << resolvedStart << ")!\n";
        return;
    }

    // Min-heap Priority Queue: stores {cost, nodeId}
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    
    vector<int> minCost(nodeCounter, INT_MAX);
    vector<int> parent(nodeCounter, -1);

    minCost[startId] = 0;
    pq.push({0, startId});

    while (!pq.empty()) {
        int currentCost = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (currentCost > minCost[u]) continue;
        if (u == endId) break; 

        for (const auto& edge : adj[u]) {
            int v = edge.destinationNode;
            
            // Priority onujayi edge weight select (1 = Fare, 2 = Time)
            int weight = (priority == 1) ? edge.fare : edge.time;

            if (minCost[u] + weight < minCost[v]) {
                minCost[v] = minCost[u] + weight;
                parent[v] = u;
                pq.push({minCost[v], v});
            }
        }
    }

    // Output Print
    cout << "\n============================================================\n";
    if (minCost[endId] == INT_MAX) {
        cout << "No route found between " << resolvedStart << " and " << resolvedEnd << ".\n";
        cout << "============================================================\n";
        return;
    }

    cout << "  OPTIMAL ROUTE RESULT (Rajshahi City Auto / Easybike)\n";
    cout << "============================================================\n";
    cout << "Criteria: " << ((priority == 1) ? "Cheapest Fare (Minimum Cost)\n" : "Fastest Time (Minimum Travel Time)\n");
    cout << "Origin:      " << resolvedStart << "\n";
    cout << "Destination: " << resolvedEnd << "\n";
    cout << "------------------------------------------------------------\n";

    // Path Reconstruction
    vector<int> pathIds;
    int curr = endId;
    while (curr != -1) {
        pathIds.push_back(curr);
        curr = parent[curr];
    }
    reverse(pathIds.begin(), pathIds.end()); 

    cout << "Path Overview: ";
    for (size_t i = 0; i < pathIds.size(); i++) {
        cout << idToLocation[pathIds[i]];
        if (i != pathIds.size() - 1) cout << " -> ";
    }
    cout << "\n\n";

    // Detailed Segment-by-segment Breakdown
    cout << "Step-by-Step Travel Details:\n";
    int calculatedTotalFare = 0;
    int calculatedTotalTime = 0;

    for (size_t i = 0; i < pathIds.size() - 1; i++) {
        int u = pathIds[i];
        int v = pathIds[i + 1];
        int segFare = 0, segTime = 0;

        for (const auto& edge : adj[u]) {
            if (edge.destinationNode == v) {
                segFare = edge.fare;
                segTime = edge.time;
                break;
            }
        }

        calculatedTotalFare += segFare;
        calculatedTotalTime += segTime;

        cout << "  " << (i + 1) << ". " 
             << left << setw(18) << idToLocation[u]
             << " -> " << setw(18) << idToLocation[v]
             << " [Fare: " << setw(2) << segFare << " Tk | Time: " << setw(2) << segTime << " mins]\n";
    }

    cout << "------------------------------------------------------------\n";
    cout << ">> Total Auto / Easybike Fare : " << calculatedTotalFare << " Taka\n";
    cout << ">> Estimated Travel Time      : " << calculatedTotalTime << " Minutes\n";
    cout << "============================================================\n";
}

void displayAllLocations() {
    cout << "\n================ AVAILABLE LOCATIONS IN RAJSHAHI ================\n";
    cout << " [1] City Core & Markets : Zero Point, Alupatti, New Market, Bornali Mor\n";
    cout << " [2] Medical & West Zone : Laxmipur, C&B Mor, Court, Kashiadanga\n";
    cout << " [3] Transit Hubs        : Railgate, Bhadra, Naodapara\n";
    cout << " [4] Academic Corridor   : Talaimari, Kazla, Binodpur, Katakhali\n";
    cout << " [5] Northern & Bypass   : Shalbagan, Terokhadia, Amchattar, Biman Chattar\n";
    cout << " [6] Eastern Bypass / VU : Kharkhari (VU), Choddopai\n";
    cout << " [7] Scenic / Riverside  : Padma Garden\n";
    cout << "=================================================================\n";
}

int main() {
    // 1. ALL LOCATIONS REGISTRATION
    addLocation("Railgate");
    addLocation("Bhadra");
    addLocation("Talaimari");
    addLocation("Kazla");
    addLocation("Binodpur");
    addLocation("Katakhali");
    addLocation("Naodapara");
    addLocation("Amchattar");
    addLocation("Biman Chattar");
    addLocation("Kharkhari (VU)");
    addLocation("Choddopai");
    addLocation("Shalbagan");
    addLocation("Terokhadia");
    addLocation("Bornali Mor");
    addLocation("New Market");
    addLocation("Zero Point");
    addLocation("Alupatti");
    addLocation("Laxmipur");
    addLocation("C&B Mor");
    addLocation("Court");
    addLocation("Kashiadanga");
    addLocation("Padma Garden");

    // 2. REALISTIC ROUTES (GOOGLE MAPS & RCC EASYBIKE FARES)
    // City Center & Commercial
    addRoute("Zero Point", "Alupatti", 5, 4);
    addRoute("Talaimari", "Alupatti", 10, 8);
    addRoute("Zero Point", "New Market", 5, 4);
    addRoute("New Market", "Railgate", 5, 6);
    addRoute("New Market", "Bornali Mor", 5, 4);
    addRoute("Railgate", "Bornali Mor", 10, 5);
    addRoute("Bhadra", "Zero Point", 10, 9);
    addRoute("Zero Point", "Padma Garden", 5, 4);

    // Railgate & Bhadra Hubs
    addRoute("Railgate", "Bhadra", 5, 6);
    addRoute("Talaimari", "Bhadra", 5, 6);
    addRoute("Railgate", "Amchattar", 10, 11);
    addRoute("Bhadra", "Naodapara", 15, 12);

    // West Zone, Medical & Court
    addRoute("Bornali Mor", "Laxmipur", 10, 6);
    addRoute("Laxmipur", "Zero Point", 10, 8);
    addRoute("Laxmipur", "C&B Mor", 5, 4);
    addRoute("C&B Mor", "Court", 10, 6);
    addRoute("Laxmipur", "Court", 12, 9);
    addRoute("C&B Mor", "Padma Garden", 10, 6);
    addRoute("Court", "Kashiadanga", 15, 12);

    // Academic Corridor (RU, RUET, VU)
    addRoute("Talaimari", "Kazla", 5, 4);
    addRoute("Kazla", "Binodpur", 5, 4);
    addRoute("Binodpur", "Katakhali", 15, 11);
    addRoute("Binodpur", "Choddopai", 5, 4);
    addRoute("Choddopai", "Kharkhari (VU)", 15, 9);
    addRoute("Talaimari", "Kharkhari (VU)", 25, 16);
    addRoute("Katakhali", "Kharkhari (VU)", 20, 13);

    // Northern Hubs & Bypass
    addRoute("Railgate", "Shalbagan", 10, 8);
    addRoute("Bhadra", "Shalbagan", 10, 8);
    addRoute("Shalbagan", "Naodapara", 10, 7);
    addRoute("Naodapara", "Amchattar", 10, 5);
    addRoute("Amchattar", "Biman Chattar", 10, 5);
    addRoute("Biman Chattar", "Naodapara", 10, 6);
    addRoute("Amchattar", "Kharkhari (VU)", 15, 9);
    addRoute("Naodapara", "Kharkhari (VU)", 15, 10);

    // Stadium & Residential
    addRoute("Bornali Mor", "Terokhadia", 10, 6);
    addRoute("Terokhadia", "Shalbagan", 10, 7);

    // 3. USER INTERFACE & QUERY EXECUTION
    cout << "=================================================================\n";
    cout << "        SMART RAJSHAHI AUTO-RICKSHAW & EASYBIKE FINDER          \n";
    cout << "             (Dijkstra Optimal Route Algorithm)                 \n";
    cout << "=================================================================\n";

    displayAllLocations();

    char continueChoice = 'y';
    while (continueChoice == 'y' || continueChoice == 'Y') {
        string source, destination;
        int priority;

        cout << "\nEnter your current location : ";
        getline(cin >> ws, source);
        
        cout << "Enter your destination      : ";
        getline(cin >> ws, destination);
        
        cout << "\nChoose Optimization Priority:\n";
        cout << "  1. Cheapest Route (Lowest Fare in Taka)\n";
        cout << "  2. Fastest Route  (Minimum Travel Time)\n";
        cout << "Enter choice (1 or 2): ";
        while (!(cin >> priority) || (priority != 1 && priority != 2)) {
            cout << "Invalid choice! Please enter 1 (Cheapest) or 2 (Fastest): ";
            cin.clear();
            cin.ignore(INT_MAX, '\n');
        }

        findOptimalRoute(source, destination, priority);

        cout << "\nWould you like to search another route? (y/n): ";
        cin >> continueChoice;
        cout << "\n";
    }

    cout << "Thank you for using Rajshahi Smart Route Finder!\n";
    return 0;
}