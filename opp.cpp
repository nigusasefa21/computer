// ============================================================
// CPU Scheduling Simulator - SJF Algorithm (Non-Preemptive)
// ============================================================

#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <cctype>
#include <cstdlib>

using namespace std;

// Helper function for int to string (C++98 compatible)
string intToString(int n) {
    stringstream ss;
    ss << n;
    return ss.str();
}

class Process {
public:
    int id, arrivalTime, burstTime, completionTime, turnaroundTime, waitingTime;
    Process(int i=0, int a=0, int b=0) : id(i), arrivalTime(a), burstTime(b),
        completionTime(0), turnaroundTime(0), waitingTime(0) {}
    void calculateTimes() {
        turnaroundTime = completionTime - arrivalTime;
        waitingTime = turnaroundTime - burstTime;
        if (waitingTime < 0) waitingTime = 0;
    }
    bool operator<(const Process& other) const {
        return (arrivalTime == other.arrivalTime) ? id < other.id : arrivalTime < other.arrivalTime;
    }
};

struct GanttEntry { int processId, startTime, endTime; };

class InputValidator {
public:
    static int getValidNumber(const string& prompt, int min, int max) {
        int value;
        while (true) {
            cout << prompt;
            string input;
            getline(cin, input);

            if (input.empty()) {
                cout << "Error: Input cannot be empty.\n";
                continue;
            }

            bool allDigits = true;
            for (size_t i = 0; i < input.length(); i++) {
                if (!isdigit(input[i])) {
                    allDigits = false;
                    break;
                }
            }

            if (!allDigits) {
                cout << "Error: Invalid input! Please enter a positive number.\n";
                continue;
            }

            stringstream ss(input);
            if (!(ss >> value)) {
                cout << "Error: Invalid number format.\n";
                continue;
            }

            if (value < min || value > max) {
                cout << "Error: Please enter a number between " << min << " and " << max << ".\n";
                continue;
            }

            return value;
        }
    }

    static bool isUnique(const vector<Process>& p, int id) {
        for (size_t i = 0; i < p.size(); i++)
            if (p[i].id == id) return false;
        return true;
    }
};

class Scheduler {
    vector<Process> processes;
    vector<GanttEntry> ganttChart;
    float avgWaitingTime, avgTurnaroundTime;
public:
    Scheduler(const vector<Process>& p) : processes(p), avgWaitingTime(0), avgTurnaroundTime(0) {}

    void calculateSJF() {
        if (processes.empty()) {
            cout << "Error: No processes to schedule!\n";
            return;
        }

        vector<Process> temp = processes;
        sort(temp.begin(), temp.end());
        vector<bool> completed(temp.size(), false);
        int currentTime = 0, completedCount = 0;

        while (completedCount < (int)temp.size()) {
            int idx = -1, minBurst = 10000;

            for (size_t i = 0; i < temp.size(); i++) {
                if (!completed[i] && temp[i].arrivalTime <= currentTime && temp[i].burstTime < minBurst) {
                    minBurst = temp[i].burstTime;
                    idx = i;
                }
            }

            if (idx != -1) {
                if (currentTime < temp[idx].arrivalTime) {
                    GanttEntry idle;
                    idle.processId = -1;
                    idle.startTime = currentTime;
                    idle.endTime = temp[idx].arrivalTime;
                    ganttChart.push_back(idle);
                    currentTime = temp[idx].arrivalTime;
                }

                GanttEntry entry;
                entry.processId = temp[idx].id;
                entry.startTime = currentTime;
                entry.endTime = currentTime + temp[idx].burstTime;
                ganttChart.push_back(entry);

                currentTime += temp[idx].burstTime;
                temp[idx].completionTime = currentTime;
                temp[idx].calculateTimes();
                completed[idx] = true;
                completedCount++;
            } else {
                int nextArrival = 10000;
                for (size_t i = 0; i < temp.size(); i++) {
                    if (!completed[i] && temp[i].arrivalTime < nextArrival) {
                        nextArrival = temp[i].arrivalTime;
                    }
                }

                if (nextArrival > currentTime) {
                    GanttEntry idle;
                    idle.processId = -1;
                    idle.startTime = currentTime;
                    idle.endTime = nextArrival;
                    ganttChart.push_back(idle);
                    currentTime = nextArrival;
                }
            }
        }

        for (size_t i = 0; i < processes.size(); i++) {
            for (size_t j = 0; j < temp.size(); j++) {
                if (processes[i].id == temp[j].id) {
                    processes[i].completionTime = temp[j].completionTime;
                    processes[i].turnaroundTime = temp[j].turnaroundTime;
                    processes[i].waitingTime = temp[j].waitingTime;
                    break;
                }
            }
        }

        calculateAverages();
    }

    void calculateAverages() {
        float totalWaiting = 0, totalTurnaround = 0;
        for (size_t i = 0; i < processes.size(); i++) {
            totalWaiting += processes[i].waitingTime;
            totalTurnaround += processes[i].turnaroundTime;
        }

        if (!processes.empty()) {
            avgWaitingTime = totalWaiting / processes.size();
            avgTurnaroundTime = totalTurnaround / processes.size();
        }
    }

    void displayResults() const {
        cout << "\n===========================================================\n";
        cout << "            SJF SCHEDULING RESULTS                   \n";
        cout << "===========================================================\n\n";

        cout << "+-----+---------+-------+------------+------------+--------+\n";
        cout << "| PID | Arrival | Burst | Completion | Turnaround | Waiting|\n";
        cout << "+-----+---------+-------+------------+------------+--------+\n";

        for (size_t i = 0; i < processes.size(); i++) {
            const Process& p = processes[i];
            cout << "| P" << setw(2) << p.id << " |"
                 << setw(8) << p.arrivalTime << " |"
                 << setw(6) << p.burstTime << " |"
                 << setw(11) << p.completionTime << " |"
                 << setw(11) << p.turnaroundTime << " |"
                 << setw(7) << p.waitingTime << " |\n";
        }
        cout << "+-----+---------+-------+------------+------------+--------+\n";

        cout << "\nPERFORMANCE METRICS:\n";
        cout << "  * Average Waiting Time: " << fixed << setprecision(2) << avgWaitingTime << " units\n";
        cout << "  * Average Turnaround Time: " << avgTurnaroundTime << " units\n";
        cout << "  * Total Processes: " << processes.size() << "\n";

        displayGanttChart();
    }

    void displayGanttChart() const {
        if (ganttChart.empty()) {
            cout << "\nNo Gantt chart available.\n";
            return;
        }

        cout << "\nGANTT CHART:\n";
        cout << "+";

        for (size_t i = 0; i < ganttChart.size(); i++) {
            int length = ganttChart[i].endTime - ganttChart[i].startTime;
            for (int j = 0; j < length * 2 + 1; j++) cout << "-";
            cout << "+";
        }
        cout << "\n|";

        for (size_t i = 0; i < ganttChart.size(); i++) {
            const GanttEntry& entry = ganttChart[i];
            int length = entry.endTime - entry.startTime;
            int spaces = length * 2 + 1;

            string label;
            if (entry.processId == -1) {
                label = "IDLE";
            } else {
                label = "P" + intToString(entry.processId);
            }

            int padding = (spaces - (int)label.length()) / 2;
            cout << setw(padding + (int)label.length()) << label << "|";
        }

        cout << "\n+";

        for (size_t i = 0; i < ganttChart.size(); i++) {
            int length = ganttChart[i].endTime - ganttChart[i].startTime;
            for (int j = 0; j < length * 2 + 1; j++) cout << "-";
            cout << "+";
        }
        cout << "\n ";

        int currentTime = 0;
        for (size_t i = 0; i < ganttChart.size(); i++) {
            const GanttEntry& entry = ganttChart[i];
            int length = entry.endTime - entry.startTime;
            cout << setw(length * 2 + 1) << currentTime;
            currentTime = entry.endTime;
        }
        cout << setw(3) << currentTime << "\n";
    }

    const vector<Process>& getProcesses() const { return processes; }
    const vector<GanttEntry>& getGanttChart() const { return ganttChart; }
    float getAvgWaitingTime() const { return avgWaitingTime; }
    float getAvgTurnaroundTime() const { return avgTurnaroundTime; }

    int getTotalCompletionTime() const {
        if (processes.empty()) return 0;
        int maxTime = 0;
        for (size_t i = 0; i < processes.size(); i++) {
            if (processes[i].completionTime > maxTime)
                maxTime = processes[i].completionTime;
        }
        return maxTime;
    }
};

string generateCSS() {
    string css;
    css += "* {\n";
    css += "    margin: 0;\n";
    css += "    padding: 0;\n";
    css += "    box-sizing: border-box;\n";
    css += "    font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;\n";
    css += "}\n";
    css += "\n";
    css += "body {\n";
    css += "    background: linear-gradient(135deg, #1a1a2e 0%, #16213e 100%);\n";
    css += "    color: #fff;\n";
    css += "    min-height: 100vh;\n";
    css += "    padding: 20px;\n";
    css += "}\n";
    css += "\n";
    css += ".container {\n";
    css += "    max-width: 1400px;\n";
    css += "    margin: 0 auto;\n";
    css += "    background: rgba(255, 255, 255, 0.05);\n";
    css += "    border-radius: 20px;\n";
    css += "    overflow: hidden;\n";
    css += "    border: 1px solid rgba(255, 255, 255, 0.1);\n";
    css += "    box-shadow: 0 20px 50px rgba(0, 0, 0, 0.3);\n";
    css += "}\n";
    css += "\n";
    css += ".header {\n";
    css += "    background: linear-gradient(135deg, #0f3460, #1a1a2e);\n";
    css += "    padding: 40px;\n";
    css += "    text-align: center;\n";
    css += "}\n";
    css += "\n";
    css += ".title {\n";
    css += "    font-size: 3rem;\n";
    css += "    font-weight: 800;\n";
    css += "    background: linear-gradient(135deg, #00b4d8, #90e0ef);\n";
    css += "    -webkit-background-clip: text;\n";
    css += "    -webkit-text-fill-color: transparent;\n";
    css += "    margin-bottom: 10px;\n";
    css += "}\n";
    css += "\n";
    css += ".subtitle {\n";
    css += "    color: #90e0ef;\n";
    css += "    font-size: 1.2rem;\n";
    css += "    margin-bottom: 20px;\n";
    css += "}\n";
    css += "\n";
    css += ".input-section {\n";
    css += "    padding: 30px;\n";
    css += "    background: rgba(255, 255, 255, 0.03);\n";
    css += "    border-radius: 15px;\n";
    css += "    margin: 20px;\n";
    css += "    border: 1px solid rgba(255, 255, 255, 0.1);\n";
    css += "}\n";
    css += "\n";
    css += ".form-group {\n";
    css += "    display: flex;\n";
    css += "    flex-direction: column;\n";
    css += "    margin: 15px 0;\n";
    css += "}\n";
    css += "\n";
    css += ".form-group label {\n";
    css += "    color: #90e0ef;\n";
    css += "    margin-bottom: 8px;\n";
    css += "    font-weight: 600;\n";
    css += "}\n";
    css += "\n";
    css += ".form-control {\n";
    css += "    padding: 12px 15px;\n";
    css += "    background: rgba(255, 255, 255, 0.05);\n";
    css += "    border: 1px solid rgba(255, 255, 255, 0.1);\n";
    css += "    border-radius: 8px;\n";
    css += "    color: white;\n";
    css += "    font-size: 1rem;\n";
    css += "    width: 100%;\n";
    css += "}\n";
    css += "\n";
    css += ".btn {\n";
    css += "    padding: 12px 25px;\n";
    css += "    background: linear-gradient(135deg, #00b4d8, #0096c7);\n";
    css += "    border: none;\n";
    css += "    border-radius: 8px;\n";
    css += "    color: white;\n";
    css += "    font-weight: 600;\n";
    css += "    cursor: pointer;\n";
    css += "    font-size: 1rem;\n";
    css += "}\n";
    css += "\n";
    css += ".btn:hover {\n";
    css += "    transform: translateY(-2px);\n";
    css += "    box-shadow: 0 10px 20px rgba(0, 180, 216, 0.3);\n";
    css += "}\n";
    css += "\n";
    css += ".btn-danger {\n";
    css += "    background: linear-gradient(135deg, #ef476f, #d90429);\n";
    css += "}\n";
    css += "\n";
    css += ".btn-success {\n";
    css += "    background: linear-gradient(135deg, #06d6a0, #049a5f);\n";
    css += "}\n";
    css += "\n";
    css += ".process-table, .results-table {\n";
    css += "    width: 100%;\n";
    css += "    border-collapse: collapse;\n";
    css += "    background: rgba(255, 255, 255, 0.03);\n";
    css += "    margin: 20px 0;\n";
    css += "}\n";
    css += "\n";
    css += ".process-table th, .results-table th {\n";
    css += "    background: rgba(0, 180, 216, 0.1);\n";
    css += "    padding: 15px;\n";
    css += "    text-align: left;\n";
    css += "    color: #90e0ef;\n";
    css += "}\n";
    css += "\n";
    css += ".process-table td, .results-table td {\n";
    css += "    padding: 12px 15px;\n";
    css += "    border-bottom: 1px solid rgba(255, 255, 255, 0.05);\n";
    css += "    color: #fff;\n";
    css += "}\n";
    css += "\n";
    css += ".stats-grid {\n";
    css += "    display: grid;\n";
    css += "    grid-template-columns: repeat(auto-fit, minmax(250px, 1fr));\n";
    css += "    gap: 20px;\n";
    css += "    padding: 30px;\n";
    css += "}\n";
    css += "\n";
    css += ".stat-card {\n";
    css += "    background: rgba(255, 255, 255, 0.05);\n";
    css += "    border-radius: 15px;\n";
    css += "    padding: 25px;\n";
    css += "    text-align: center;\n";
    css += "    border: 1px solid rgba(255, 255, 255, 0.1);\n";
    css += "}\n";
    css += "\n";
    css += ".stat-value {\n";
    css += "    font-size: 2.5rem;\n";
    css += "    font-weight: 700;\n";
    css += "    color: #fff;\n";
    css += "    margin: 10px 0;\n";
    css += "}\n";
    css += "\n";
    css += ".stat-label {\n";
    css += "    color: #90e0ef;\n";
    css += "    font-size: 0.9rem;\n";
    css += "    text-transform: uppercase;\n";
    css += "    letter-spacing: 1px;\n";
    css += "}\n";
    css += "\n";
    css += ".gantt-chart {\n";
    css += "    display: flex;\n";
    css += "    height: 80px;\n";
    css += "    background: rgba(0, 0, 0, 0.2);\n";
    css += "    border-radius: 10px;\n";
    css += "    padding: 10px;\n";
    css += "    align-items: center;\n";
    css += "    overflow-x: auto;\n";
    css += "}\n";
    css += "\n";
    css += ".gantt-block {\n";
    css += "    height: 60px;\n";
    css += "    border-radius: 8px;\n";
    css += "    display: flex;\n";
    css += "    flex-direction: column;\n";
    css += "    align-items: center;\n";
    css += "    justify-content: center;\n";
    css += "    color: white;\n";
    css += "    margin: 0 2px;\n";
    css += "    min-width: 50px;\n";
    css += "    flex-shrink: 0;\n";
    css += "    font-weight: 600;\n";
    css += "}\n";
    css += "\n";
    css += "@media (max-width: 768px) {\n";
    css += "    .container { margin: 10px; }\n";
    css += "    .header { padding: 20px; }\n";
    css += "    .title { font-size: 2rem; }\n";
    css += "    .stats-grid { grid-template-columns: 1fr; padding: 15px; }\n";
    css += "}\n";

    return css;
}

string getProcessColor(int id) {
    string colors[] = {"#FF6B6B","#4ECDC4","#FFD166","#06D6A0","#118AB2",
                      "#EF476F","#073B4C","#7209B7","#3A86FF","#FB5607",
                      "#8338EC","#FF006E"};
    if (id == -1) return "#64748B";
    return colors[id % 12];
}

void generateInteractiveHTMLReport(const Scheduler& scheduler) {
    ofstream htmlFile("interactive_scheduler.html");
    if (!htmlFile) {
        cout << "Error creating HTML file!\n";
        return;
    }

    time_t now = time(0);
    tm* localTime = localtime(&now);
    char timeBuffer[80];
    strftime(timeBuffer, sizeof(timeBuffer), "%B %d, %Y at %I:%M %p", localTime);

    const vector<Process>& processes = scheduler.getProcesses();
    const vector<GanttEntry>& gantt = scheduler.getGanttChart();
    float avgWaiting = scheduler.getAvgWaitingTime();
    float avgTurnaround = scheduler.getAvgTurnaroundTime();
    int totalTime = scheduler.getTotalCompletionTime();

    htmlFile << "<!DOCTYPE html>" << endl;
    htmlFile << "<html lang='en'>" << endl;
    htmlFile << "<head>" << endl;
    htmlFile << "    <meta charset='UTF-8'>" << endl;
    htmlFile << "    <meta name='viewport' content='width=device-width, initial-scale=1.0'>" << endl;
    htmlFile << "    <title>Interactive SJF Scheduler</title>" << endl;
    htmlFile << "    <link rel='stylesheet' href='https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.0.0/css/all.min.css'>" << endl;
    htmlFile << "    <style>" << generateCSS() << "</style>" << endl;
    htmlFile << "</head>" << endl;
    htmlFile << "<body>" << endl;
    htmlFile << "<div class='container'>" << endl;
    htmlFile << "    <div class='header'>" << endl;
    htmlFile << "        <h1 class='title'><i class='fas fa-microchip'></i> Interactive SJF Scheduler</h1>" << endl;
    htmlFile << "        <p class='subtitle'>Add processes and calculate scheduling</p>" << endl;
    htmlFile << "    </div>" << endl;
    htmlFile << "    <div class='input-section'>" << endl;
    htmlFile << "        <h2><i class='fas fa-plus-circle'></i> Add New Processes</h2>" << endl;
    htmlFile << "        <div class='form-group'>" << endl;
    htmlFile << "            <label><i class='fas fa-hashtag'></i> Process ID (1-99)</label>" << endl;
    htmlFile << "            <input type='number' id='processId' class='form-control' min='1' max='99'>" << endl;
    htmlFile << "        </div>" << endl;
    htmlFile << "        <div class='form-group'>" << endl;
    htmlFile << "            <label><i class='fas fa-sign-in-alt'></i> Arrival Time (0-100)</label>" << endl;
    htmlFile << "            <input type='number' id='arrivalTime' class='form-control' min='0' max='100'>" << endl;
    htmlFile << "        </div>" << endl;
    htmlFile << "        <div class='form-group'>" << endl;
    htmlFile << "            <label><i class='fas fa-bolt'></i> Burst Time (1-100)</label>" << endl;
    htmlFile << "            <input type='number' id='burstTime' class='form-control' min='1' max='100'>" << endl;
    htmlFile << "        </div>" << endl;
    htmlFile << "        <div style='display:flex;gap:15px;margin:20px 0;'>" << endl;
    htmlFile << "            <button class='btn' onclick='addProcess()'><i class='fas fa-plus'></i> Add Process</button>" << endl;
    htmlFile << "            <button class='btn btn-success' onclick='calculateSJF()'><i class='fas fa-calculator'></i> Calculate SJF</button>" << endl;
    htmlFile << "            <button class='btn btn-danger' onclick='clearAll()'><i class='fas fa-trash'></i> Clear All</button>" << endl;
    htmlFile << "        </div>" << endl;
    htmlFile << "        <div>" << endl;
    htmlFile << "            <h3><i class='fas fa-list'></i> Current Processes</h3>" << endl;
    htmlFile << "            <table class='process-table'>" << endl;
    htmlFile << "                <thead>" << endl;
    htmlFile << "                    <tr>" << endl;
    htmlFile << "                        <th>Process ID</th>" << endl;
    htmlFile << "                        <th>Arrival Time</th>" << endl;
    htmlFile << "                        <th>Burst Time</th>" << endl;
    htmlFile << "                        <th>Action</th>" << endl;
    htmlFile << "                    </tr>" << endl;
    htmlFile << "                </thead>" << endl;
    htmlFile << "                <tbody id='processTableBody'>" << endl;

    for (size_t i = 0; i < processes.size(); i++) {
        htmlFile << "                    <tr id='row-" << processes[i].id << "'>" << endl;
        htmlFile << "                        <td>P" << processes[i].id << "</td>" << endl;
        htmlFile << "                        <td>" << processes[i].arrivalTime << "</td>" << endl;
        htmlFile << "                        <td>" << processes[i].burstTime << "</td>" << endl;
        htmlFile << "                        <td><button class='btn btn-danger' onclick='removeProcess(" << processes[i].id << ")'><i class='fas fa-times'></i> Remove</button></td>" << endl;
        htmlFile << "                    </tr>" << endl;
    }

    htmlFile << "                </tbody>" << endl;
    htmlFile << "            </table>" << endl;
    htmlFile << "        </div>" << endl;
    htmlFile << "    </div>" << endl;

    if (!processes.empty()) {
        htmlFile << "    <div id='resultsSection'>" << endl;
    } else {
        htmlFile << "    <div id='resultsSection' style='display:none;'>" << endl;
    }

    htmlFile << "        <div class='stats-grid'>" << endl;
    htmlFile << "            <div class='stat-card'>" << endl;
    htmlFile << "                <div class='stat-value' id='avgWaiting'>" << fixed << setprecision(2) << avgWaiting << "</div>" << endl;
    htmlFile << "                <div class='stat-label'>Average Waiting Time</div>" << endl;
    htmlFile << "            </div>" << endl;
    htmlFile << "            <div class='stat-card'>" << endl;
    htmlFile << "                <div class='stat-value' id='avgTurnaround'>" << avgTurnaround << "</div>" << endl;
    htmlFile << "                <div class='stat-label'>Average Turnaround</div>" << endl;
    htmlFile << "            </div>" << endl;
    htmlFile << "            <div class='stat-card'>" << endl;
    htmlFile << "                <div class='stat-value' id='totalProcesses'>" << processes.size() << "</div>" << endl;
    htmlFile << "                <div class='stat-label'>Processes Scheduled</div>" << endl;
    htmlFile << "            </div>" << endl;
    htmlFile << "            <div class='stat-card'>" << endl;
    htmlFile << "                <div class='stat-value' id='totalTime'>" << totalTime << "</div>" << endl;
    htmlFile << "                <div class='stat-label'>Total Duration</div>" << endl;
    htmlFile << "            </div>" << endl;
    htmlFile << "        </div>" << endl;
    htmlFile << "        <div style='padding:30px;'>" << endl;
    htmlFile << "            <h2><i class='fas fa-table'></i> Scheduling Results</h2>" << endl;
    htmlFile << "            <table class='results-table'>" << endl;
    htmlFile << "                <thead>" << endl;
    htmlFile << "                    <tr>" << endl;
    htmlFile << "                        <th>Process</th>" << endl;
    htmlFile << "                        <th>Arrival</th>" << endl;
    htmlFile << "                        <th>Burst</th>" << endl;
    htmlFile << "                        <th>Completion</th>" << endl;
    htmlFile << "                        <th>Turnaround</th>" << endl;
    htmlFile << "                        <th>Waiting</th>" << endl;
    htmlFile << "                    </tr>" << endl;
    htmlFile << "                </thead>" << endl;
    htmlFile << "                <tbody id='resultsTableBody'>" << endl;

    for (size_t i = 0; i < processes.size(); i++) {
        const Process& p = processes[i];
        htmlFile << "                    <tr>" << endl;
        htmlFile << "                        <td>P" << p.id << "</td>" << endl;
        htmlFile << "                        <td>" << p.arrivalTime << "</td>" << endl;
        htmlFile << "                        <td>" << p.burstTime << "</td>" << endl;
        htmlFile << "                        <td>" << p.completionTime << "</td>" << endl;
        htmlFile << "                        <td>" << p.turnaroundTime << "</td>" << endl;
        htmlFile << "                        <td>" << p.waitingTime << "</td>" << endl;
        htmlFile << "                    </tr>" << endl;
    }

    htmlFile << "                </tbody>" << endl;
    htmlFile << "            </table>" << endl;
    htmlFile << "        </div>" << endl;
    htmlFile << "        <div style='padding:30px;'>" << endl;
    htmlFile << "            <h2><i class='fas fa-chart-bar'></i> Gantt Chart</h2>" << endl;
    htmlFile << "            <div class='gantt-chart' id='ganttChart'>" << endl;

    for (size_t i = 0; i < gantt.size(); i++) {
        const GanttEntry& entry = gantt[i];
        int duration = entry.endTime - entry.startTime;
        string label;
        if (entry.processId == -1) {
            label = "IDLE";
        } else {
            label = "P" + intToString(entry.processId);
        }
        string color = getProcessColor(entry.processId);

        htmlFile << "                <div class='gantt-block' style='background:" << color << ";width:"
                 << (duration * 60 > 50 ? duration * 60 : 50) << "px;' title='" << label << " (" << entry.startTime
                 << "-" << entry.endTime << ")'><strong>" << label << "</strong><br><small>"
                 << entry.startTime << "-" << entry.endTime << "</small></div>" << endl;
    }

    htmlFile << "            </div>" << endl;
    htmlFile << "        </div>" << endl;
    htmlFile << "    </div>" << endl;
    htmlFile << "    <div style='text-align:center;padding:30px;color:#90e0ef;border-top:1px solid rgba(255,255,255,0.1);'>" << endl;
    htmlFile << "        <p><i class='fas fa-university'></i> Operating Systems Project | SJF Simulator</p>" << endl;
    htmlFile << "        <p><i class='fas fa-calendar'></i> Generated: " << timeBuffer << "</p>" << endl;
    htmlFile << "    </div>" << endl;
    htmlFile << "</div>" << endl;

    // JavaScript
    htmlFile << "<script>" << endl;
    htmlFile << "let processes = [" << endl;
    for (size_t i = 0; i < processes.size(); i++) {
        htmlFile << "    {id:" << processes[i].id << ",arrival:" << processes[i].arrivalTime
                 << ",burst:" << processes[i].burstTime << ",completion:" << processes[i].completionTime
                 << ",turnaround:" << processes[i].turnaroundTime << ",waiting:" << processes[i].waitingTime << "}";
        if (i < processes.size()-1) htmlFile << ",";
        htmlFile << endl;
    }
    htmlFile << "];" << endl;

    htmlFile << "function getProcessColor(id) {" << endl;
    htmlFile << "    var colors = ['#FF6B6B','#4ECDC4','#FFD166','#06D6A0','#118AB2','#EF476F','#073B4C','#7209B7','#3A86FF','#FB5607','#8338EC','#FF006E'];" << endl;
    htmlFile << "    if (id === -1) return '#64748B';" << endl;
    htmlFile << "    return colors[id % 12];" << endl;
    htmlFile << "}" << endl;

    htmlFile << "function validateInput(id, arrival, burst) {" << endl;
    htmlFile << "    if (id < 1 || id > 99) { alert('Process ID must be 1-99'); return false; }" << endl;
    htmlFile << "    if (arrival < 0 || arrival > 100) { alert('Arrival time must be 0-100'); return false; }" << endl;
    htmlFile << "    if (burst < 1 || burst > 100) { alert('Burst time must be 1-100'); return false; }" << endl;
    htmlFile << "    for (var i = 0; i < processes.length; i++) {" << endl;
    htmlFile << "        if (processes[i].id === id) { alert('Process ID ' + id + ' already exists!'); return false; }" << endl;
    htmlFile << "    }" << endl;
    htmlFile << "    return true;" << endl;
    htmlFile << "}" << endl;

    htmlFile << "function calculateSJF() {" << endl;
    htmlFile << "    if (processes.length === 0) { alert('Please add at least one process!'); return; }" << endl;
    htmlFile << "    var temp = processes.slice().sort(function(a, b) {" << endl;
    htmlFile << "        return (a.arrival === b.arrival) ? a.id - b.id : a.arrival - b.arrival;" << endl;
    htmlFile << "    });" << endl;
    htmlFile << "    var completed = new Array(temp.length).fill(false);" << endl;
    htmlFile << "    var currentTime = 0, completedCount = 0;" << endl;
    htmlFile << "    var gantt = [], results = [];" << endl;
    htmlFile << "    " << endl;
    htmlFile << "    while (completedCount < temp.length) {" << endl;
    htmlFile << "        var idx = -1, minBurst = 10000;" << endl;
    htmlFile << "        for (var i = 0; i < temp.length; i++) {" << endl;
    htmlFile << "            if (!completed[i] && temp[i].arrival <= currentTime && temp[i].burst < minBurst) {" << endl;
    htmlFile << "                minBurst = temp[i].burst;" << endl;
    htmlFile << "                idx = i;" << endl;
    htmlFile << "            }" << endl;
    htmlFile << "        }" << endl;
    htmlFile << "        " << endl;
    htmlFile << "        if (idx !== -1) {" << endl;
    htmlFile << "            if (currentTime < temp[idx].arrival) {" << endl;
    htmlFile << "                gantt.push({processId: -1, start: currentTime, end: temp[idx].arrival});" << endl;
    htmlFile << "                currentTime = temp[idx].arrival;" << endl;
    htmlFile << "            }" << endl;
    htmlFile << "            var startTime = currentTime;" << endl;
    htmlFile << "            currentTime += temp[idx].burst;" << endl;
    htmlFile << "            gantt.push({processId: temp[idx].id, start: startTime, end: currentTime});" << endl;
    htmlFile << "            " << endl;
    htmlFile << "            var turnaround = currentTime - temp[idx].arrival;" << endl;
    htmlFile << "            var waiting = (turnaround - temp[idx].burst > 0) ? turnaround - temp[idx].burst : 0;" << endl;
    htmlFile << "            results.push({" << endl;
    htmlFile << "                id: temp[idx].id," << endl;
    htmlFile << "                arrival: temp[idx].arrival," << endl;
    htmlFile << "                burst: temp[idx].burst," << endl;
    htmlFile << "                completion: currentTime," << endl;
    htmlFile << "                turnaround: turnaround," << endl;
    htmlFile << "                waiting: waiting" << endl;
    htmlFile << "            });" << endl;
    htmlFile << "            completed[idx] = true;" << endl;
    htmlFile << "            completedCount++;" << endl;
    htmlFile << "        } else {" << endl;
    htmlFile << "            var nextArrival = 10000;" << endl;
    htmlFile << "            for (var i = 0; i < temp.length; i++) {" << endl;
    htmlFile << "                if (!completed[i] && temp[i].arrival < nextArrival) nextArrival = temp[i].arrival;" << endl;
    htmlFile << "            }" << endl;
    htmlFile << "            if (nextArrival > currentTime) {" << endl;
    htmlFile << "                gantt.push({processId: -1, start: currentTime, end: nextArrival});" << endl;
    htmlFile << "                currentTime = nextArrival;" << endl;
    htmlFile << "            }" << endl;
    htmlFile << "        }" << endl;
    htmlFile << "    }" << endl;
    htmlFile << "    " << endl;
    htmlFile << "    results.sort(function(a, b) { return a.id - b.id; });" << endl;
    htmlFile << "    var totalWaiting = 0, totalTurnaround = 0;" << endl;
    htmlFile << "    for (var i = 0; i < results.length; i++) {" << endl;
    htmlFile << "        totalWaiting += results[i].waiting;" << endl;
    htmlFile << "        totalTurnaround += results[i].turnaround;" << endl;
    htmlFile << "    }" << endl;
    htmlFile << "    var avgWaiting = (totalWaiting / results.length).toFixed(2);" << endl;
    htmlFile << "    var avgTurnaround = (totalTurnaround / results.length).toFixed(2);" << endl;
    htmlFile << "    " << endl;
    htmlFile << "    document.getElementById('avgWaiting').textContent = avgWaiting;" << endl;
    htmlFile << "    document.getElementById('avgTurnaround').textContent = avgTurnaround;" << endl;
    htmlFile << "    document.getElementById('totalProcesses').textContent = results.length;" << endl;
    htmlFile << "    document.getElementById('totalTime').textContent = currentTime;" << endl;
    htmlFile << "    " << endl;
    htmlFile << "    var resultsBody = document.getElementById('resultsTableBody');" << endl;
    htmlFile << "    resultsBody.innerHTML = '';" << endl;
    htmlFile << "    for (var i = 0; i < results.length; i++) {" << endl;
    htmlFile << "        var p = results[i];" << endl;
    htmlFile << "        resultsBody.innerHTML += '<tr><td>P' + p.id + '</td><td>' + p.arrival + '</td><td>' + p.burst + '</td><td>' + p.completion + '</td><td>' + p.turnaround + '</td><td>' + p.waiting + '</td></tr>';" << endl;
    htmlFile << "    }" << endl;
    htmlFile << "    " << endl;
    htmlFile << "    var ganttChart = document.getElementById('ganttChart');" << endl;
    htmlFile << "    ganttChart.innerHTML = '';" << endl;
    htmlFile << "    for (var i = 0; i < gantt.length; i++) {" << endl;
    htmlFile << "        var entry = gantt[i];" << endl;
    htmlFile << "        var duration = entry.end - entry.start;" << endl;
    htmlFile << "        var label = (entry.processId === -1) ? 'IDLE' : 'P' + entry.processId;" << endl;
    htmlFile << "        var color = getProcessColor(entry.processId);" << endl;
    htmlFile << "        var width = (duration * 60 > 50) ? duration * 60 : 50;" << endl;
    htmlFile << "        ganttChart.innerHTML += '<div class=\"gantt-block\" style=\"background:' + color + ';width:' + width + 'px;\" title=\"' + label + ' (' + entry.start + '-' + entry.end + ')\"><strong>' + label + '</strong><br><small>' + entry.start + '-' + entry.end + '</small></div>';" << endl;
    htmlFile << "    }" << endl;
    htmlFile << "    " << endl;
    htmlFile << "    document.getElementById('resultsSection').style.display = 'block';" << endl;
    htmlFile << "}" << endl;

    htmlFile << "function addProcess() {" << endl;
    htmlFile << "    var pid = parseInt(document.getElementById('processId').value);" << endl;
    htmlFile << "    var arrival = parseInt(document.getElementById('arrivalTime').value);" << endl;
    htmlFile << "    var burst = parseInt(document.getElementById('burstTime').value);" << endl;
    htmlFile << "    if (isNaN(pid) || isNaN(arrival) || isNaN(burst)) { alert('Please fill all fields!'); return; }" << endl;
    htmlFile << "    if (!validateInput(pid, arrival, burst)) return;" << endl;
    htmlFile << "    processes.push({id: pid, arrival: arrival, burst: burst});" << endl;
    htmlFile << "    var tableBody = document.getElementById('processTableBody');" << endl;
    htmlFile << "    tableBody.innerHTML += '<tr id=\"row-' + pid + '\"><td>P' + pid + '</td><td>' + arrival + '</td><td>' + burst + '</td><td><button class=\"btn btn-danger\" onclick=\"removeProcess(' + pid + ')\"><i class=\"fas fa-times\"></i> Remove</button></td></tr>';" << endl;
    htmlFile << "    document.getElementById('processId').value = '';" << endl;
    htmlFile << "    document.getElementById('arrivalTime').value = '';" << endl;
    htmlFile << "    document.getElementById('burstTime').value = '';" << endl;
    htmlFile << "}" << endl;

    htmlFile << "function removeProcess(pid) {" << endl;
    htmlFile << "    var newProcesses = [];" << endl;
    htmlFile << "    for (var i = 0; i < processes.length; i++) {" << endl;
    htmlFile << "        if (processes[i].id !== pid) newProcesses.push(processes[i]);" << endl;
    htmlFile << "    }" << endl;
    htmlFile << "    processes = newProcesses;" << endl;
    htmlFile << "    var row = document.getElementById('row-' + pid);" << endl;
    htmlFile << "    if (row) row.parentNode.removeChild(row);" << endl;
    htmlFile << "    if (processes.length === 0) {" << endl;
    htmlFile << "        document.getElementById('resultsSection').style.display = 'none';" << endl;
    htmlFile << "    } else {" << endl;
        htmlFile << "        calculateSJF();" << endl;
    htmlFile << "    }" << endl;
    htmlFile << "}" << endl;

    htmlFile << "function clearAll() {" << endl;
    htmlFile << "    if (confirm('Clear all processes?')) {" << endl;
    htmlFile << "        processes = [];" << endl;
    htmlFile << "        document.getElementById('processTableBody').innerHTML = '';" << endl;
    htmlFile << "        document.getElementById('resultsSection').style.display = 'none';" << endl;
    htmlFile << "        document.getElementById('processId').value = '';" << endl;
    htmlFile << "        document.getElementById('arrivalTime').value = '';" << endl;
    htmlFile << "        document.getElementById('burstTime').value = '';" << endl;
    htmlFile << "    }" << endl;
    htmlFile << "}" << endl;

    if (!processes.empty()) {
        htmlFile << "setTimeout(function() { calculateSJF(); }, 100);" << endl;
    }

    htmlFile << "</script>" << endl;
    htmlFile << "</body>" << endl;
    htmlFile << "</html>" << endl;

    htmlFile.close();
    cout << "\nInteractive Web App Generated: interactive_scheduler.html\n";
}

int main() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif

    cout << "===========================================================\n";
    cout << "      INTERACTIVE SJF SCHEDULING SIMULATOR       \n";
    cout << "===========================================================\n\n";

    char choice;
    cout << "Enter processes now? (y/n): ";
    cin >> choice;
    cin.ignore();

    vector<Process> processes;

    if (choice == 'y' || choice == 'Y') {
        int n = InputValidator::getValidNumber("Number of processes (1-20): ", 1, 20);

        for (int i = 1; i <= n; i++) {
            cout << "\nProcess " << i << ":\n";
            int pid;
            while (true) {
                pid = InputValidator::getValidNumber("  Process ID (1-99): ", 1, 99);
                if (InputValidator::isUnique(processes, pid)) break;
                cout << "  Error: ID " << pid << " already exists! Try different.\n";
            }
            int a = InputValidator::getValidNumber("  Arrival time (0-100): ", 0, 100);
            int b = InputValidator::getValidNumber("  Burst time (1-100): ", 1, 100);
            processes.push_back(Process(pid, a, b));
        }

        cout << "\nCalculating SJF...\n";
        Scheduler scheduler(processes);
        scheduler.calculateSJF();
        scheduler.displayResults();

        cout << "\nGenerating web app...\n";
        generateInteractiveHTMLReport(scheduler);
    } else {
        Scheduler scheduler(processes);
        cout << "\nGenerating web app...\n";
        generateInteractiveHTMLReport(scheduler);
        cout << "\nNo processes entered in console.\n";
        cout << "   You can add processes in the web interface.\n";
    }

    cout << "\n===========================================================\n";
    cout << "                 WEB APP READY                    \n";
    cout << "===========================================================\n";
    cout << "  Open: interactive_scheduler.html                   \n";
    cout << "  Features:                                          \n";
    cout << "  * Add/remove processes via web form               \n";
    cout << "  * Real-time SJF calculation                       \n";
    cout << "  * Interactive Gantt chart                        \n";
    cout << "  * No server needed - works offline!              \n";
    cout << "===========================================================\n";
    cout << "\nPress Enter to exit...";
    cin.get();

    return 0;
}
