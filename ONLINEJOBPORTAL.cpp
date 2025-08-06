#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <functional>
#include <conio.h> 
#include <windows.h>

using namespace std;

class Recruiter;
struct Job {
    string title;
    int minExperience = 0;
    string qualification;
    int ageLimit = 0;
};

struct CV {
    string name;
    int age = 0;
    string qualification;
    int experience = 0;
    string skills;
    string contactNumber;
    string city;
    string email;
    string address;
};

template <typename T>
class CustomQueue {
private:
    vector<T> data;
public:
    bool isEmpty() const {
        return data.empty();//const function banaya hai taake wo check kare ke queue empty hai ya nahi? queue me koi changes na kare
    }

    void enqueue(const T& element) {  //passing by reference aur constant data
        data.push_back(element);
    }

    void dequeue() {
        if (!isEmpty()) {
            data.erase(data.begin());
        }
    }

    T front() const {
        if (!isEmpty()) {
            return data.front();
        }
        throw out_of_range("Queue is empty"); 
    }
};

template <typename T>
class CustomLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* head;

public:
    CustomLinkedList() : head(nullptr) {}

    CustomLinkedList(Node* start, Node* end) {
        head = start;
        if (end) {
            end->next = nullptr;
        }
    }

    void pushBack(const T& value) {
        Node* newNode = new Node(value);
        if (!head) {  //agar list khali hai tau sirf add karengy new node aur head me new node ka address ajayega usse phely null na
            head = newNode;
        }
        else {
            Node* temp = head;
            while (temp->next) {//agar list khali nahi tau traverse kiya, jab tak null nhi milta , uskeliye aik temp pointer banaya hai jo current node ko traverse karega
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
    //bina ll ke structure ko use kiye aik generic traversal callback function banaya forEach jo userdefined operation perform karega .
    void forEach(function<void(const T&)> func) const {
        Node* temp = head;
        while (temp) {
            func(temp->data);
            temp = temp->next;
        }
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    void mergeSort() {
        if (head && head->next) {
            Node* middle = findMiddle();
            CustomLinkedList<T> left(head, middle);
            CustomLinkedList<T> right(middle->next, nullptr);

            left.mergeSort();
            right.mergeSort();

            merge(left, right);
        }
    }

    Node* findMiddle() {
        Node* slow = head; //slow at one step
        Node* fast = head->next; //fast at two steps from slow
        while (fast) {
            fast = fast->next;
            if (fast) {
                slow = slow->next; //jab fast last node pr pouchy ga tau matlab slow 
                fast = fast->next;
            }
        }
        return slow;
    }

    void merge(CustomLinkedList<T>& left, CustomLinkedList<T>& right) {
        Node* dummy = new Node(T());
        Node* tail = dummy; //last node ka record

        Node* leftCurr = left.head;
        Node* rightCurr = right.head;

        while (leftCurr && rightCurr) {
            if (leftCurr->data < rightCurr->data) {
                tail->next = leftCurr;
                leftCurr = leftCurr->next;
            }
            else {
                tail->next = rightCurr;
                rightCurr = rightCurr->next;
            }
            tail = tail->next;
        }
        //append
        tail->next = leftCurr ? leftCurr : rightCurr;
        head = dummy->next;
    }
};

class Recruiter {
private:
    CustomLinkedList<pair<string, int>> shortlistedCandidates;//name,experience
    CustomQueue<pair<string, CV>> jobApplications;//job title,cv
    vector<Job> jobPostings;
    unordered_map<string, vector<string>> notifications;//username,notification msg

    struct Interview {
        string candidateName;
        string jobTitle;
        string date;
        string time;
    };

    vector<Interview> scheduledInterviews;

public:
    void viewShortlistedCandidates() const {
        if (shortlistedCandidates.isEmpty()) {
            cout << "No candidates have been shortlisted yet.\n";
        }
        else {
            cout << "Shortlisted Candidates:\n";
            shortlistedCandidates.forEach([](const pair<string, int>& candidate) {//inline function
                cout << "Name: " << candidate.first << ", Experience: " << candidate.second << " years\n";
                });
        }
    }
    void sortShortlistedCandidates() {
        shortlistedCandidates.mergeSort();
    }

    const CustomLinkedList<pair<string, int>>& getShortlistedCandidates() const {
        return shortlistedCandidates;
    }

    void postJob(const string& title, int minExperience, const string& qualification, int ageLimit) {
        Job newJob = { title, minExperience, qualification, ageLimit };
        jobPostings.push_back(newJob);
        cout << "Job posted successfully!\n";
    }
    void apply(const string& jobTitle, const CV& cv) {
        jobApplications.enqueue(make_pair(jobTitle, cv));
        cout << "Application for " << jobTitle << " submitted successfully!\n";
    }

    void processApplications() {
        if (jobApplications.isEmpty()) {
            cout << "No applications available to process.\n";
            return;
        }

        while (!jobApplications.isEmpty()) {
            auto application = jobApplications.front();
            jobApplications.dequeue();
            const string& jobTitle = application.first;
            const CV& cv = application.second;

            auto it = find_if(jobPostings.begin(), jobPostings.end(), [&](const Job& job) {
                return job.title == jobTitle;
                });

            if (it != jobPostings.end()) {
                const Job& job = *it;


                if (cv.qualification == job.qualification &&
                    cv.age <= job.ageLimit &&
                    cv.experience >= job.minExperience) {

                    cout << "Processing application for " << jobTitle << " by " << cv.name << "\n";
                    shortlistedCandidates.pushBack(make_pair(cv.name, cv.experience));
                    addNotification(cv.name, "Congratulations! You have been shortlisted for the job : " + jobTitle);
                }
                else {
                    cout << "Candidate " << cv.name << " does not meet the criteria for the job: " << jobTitle << "\n";
                }
            }
            else {
                cout << "No job posting found for job title: " << jobTitle << "\n";
            }
        }
    }

    void viewAllApplications() const {
        if (jobApplications.isEmpty()) {
            cout << "No applications available.\n";
            return;
        }

        CustomQueue<pair<string, CV>> tempQueue = jobApplications; //aik copy banayi queue taake original queue change na ho, dequeu karahy thy na uper
        cout << "All Job Applications:\n";
        while (!tempQueue.isEmpty()) {
            auto application = tempQueue.front();
            tempQueue.dequeue();
            const CV& cv = application.second;
            cout << "Job Title: " << application.first << "\n";
            cout << "Candidate Name: " << cv.name << "\n";
            cout << "Experience: " << cv.experience << " years\n";
            cout << "Qualification: " << cv.qualification << "\n";
            cout << "Age: " << cv.age << "\n";
            cout << "Skills: " << cv.skills << "\n";
            cout << "City: " << cv.city << "\n";
            cout << "Email: " << cv.email << "\n";
            cout << "Contact: " << cv.contactNumber << "\n";
            cout << "Address: " << cv.address << "\n";
            cout << "-------------------------\n";
        }
    }

    const vector<Job>& getJobPostings() const {
        return jobPostings;
    }

    void addNotification(const string& userName, const string& message) {
        notifications[userName].push_back(message);
    }

    const vector<string>& getNotifications(const string& userName) const {
        auto it = notifications.find(userName);//notification aik map hai jis me username  string ko as a key store kiya hai aur notification ko string
        if (it != notifications.end()) {
            return it->second;//user k notifications ko as a string store karega vector me
        }
        static vector<string> emptyVector;
        return emptyVector;
    }

    void scheduleInterview(const string& candidateName, const string& jobTitle, const string& date, const string& time) {

        bool candidateShortlisted = false;
        shortlistedCandidates.forEach([&](const pair<string, int>& candidate) {
            if (candidate.first == candidateName) {
                candidateShortlisted = true;
            }
            });

        if (candidateShortlisted) {
            Interview newInterview = { candidateName, jobTitle, date, time };
            scheduledInterviews.push_back(newInterview);
            cout << "Interview scheduled successfully for " << candidateName << " on " << date << " at " << time << "\n";

            addNotification(candidateName, "You have a scheduled interview for the job: " + jobTitle + " on " + date + " at " + time);
        }
        else {
            cout << "Candidate " << candidateName << " has not been shortlisted yet. Cannot schedule interview.\n";
        }
    }

    void viewScheduledInterviews() const {
        if (scheduledInterviews.empty()) {
            cout << "No interviews scheduled yet.\n";
            return;
        }
        cout << "Scheduled Interviews:\n";
        for (const auto& interview : scheduledInterviews) {
            cout << "Candidate: " << interview.candidateName
                << ", Job: " << interview.jobTitle
                << ", Date: " << interview.date
                << ", Time: " << interview.time << "\n";
        }
    }

};

class User {
private:
    string username;
    CV cv;

public:
    User(const string& name) : username(name) {}

    string getName() const {
        return username;
    }

    void submitCV() {

        cout << "Enter your name: ";
        cin.ignore();
        getline(cin, cv.name);

        cout << "Enter your age: ";
        cin >> cv.age;
        cin.ignore();
        cout << "Enter your qualification: ";
        getline(cin, cv.qualification);
        cout << "Enter your experience (in years): ";
        cin >> cv.experience;
        cin.ignore();
        cout << "Enter your skills: ";
        getline(cin, cv.skills);
        cout << "Enter your contact number: ";
        getline(cin, cv.contactNumber);
        cout << "Enter your city: ";
        getline(cin, cv.city);
        cout << "Enter your email: ";
        getline(cin, cv.email);
        cout << "Enter your address: ";
        getline(cin, cv.address);

        cout << "CV submitted successfully!\n";
    }
    void displayJobPostings(const vector<Job>& jobPostings) const {
        if (jobPostings.empty()) {
            cout << "No jobs are available at the moment.\n";
            return;
        }

        cout << "Available Job Postings:\n";
        for (const auto& job : jobPostings) {
            cout << "Job Title: " << job.title << "\n";
            cout << "Minimum Experience: " << job.minExperience << " years\n";
            cout << "Qualification: " << job.qualification << "\n";
            cout << "Age Limit: " << job.ageLimit << " years\n";
            cout << "-----------------------------\n";
        }
    }

    void applyForJob(Recruiter& recruiter) {

        displayJobPostings(recruiter.getJobPostings());

        cout << "Enter the job title you want to apply for: ";
        string jobTitle;
        cin.ignore();
        getline(cin, jobTitle);
        recruiter.apply(jobTitle, cv);
    }

    void searchJobByExperience(const vector<Job>& jobPostings) {
        cout << "Enter your experience (in years) to search for jobs: ";
        int userExperience;
        cin >> userExperience;
        cin.ignore();

        bool foundJobs = false;
        cout << "Jobs that match your experience level:\n";
        for (const auto& job : jobPostings) {
            if (userExperience >= job.minExperience) {
                cout << "Job Title: " << job.title << "\n";
                cout << "Minimum Experience: " << job.minExperience << " years\n";
                cout << "Qualification: " << job.qualification << "\n";
                cout << "Age Limit: " << job.ageLimit << " years\n";
                cout << "-----------------------------\n";
                foundJobs = true;
            }
        }

        if (!foundJobs) {
            cout << "No jobs found for your experience level.\n";
        }
    }

    void checkNotifications(Recruiter& recruiter) {
        cout << "Checking notifications...\n";
        const vector<string>& userNotifications = recruiter.getNotifications(username);

        if (userNotifications.empty()) {
            cout << "No new notifications.\n";
        }
        else {
            cout << "Your Notifications:\n";
            for (const string& notification : userNotifications) {
                cout << notification << "\n";
            }
        }
    }
};



class JobPortal {
private:
    vector<User*> users;
    Recruiter recruiter;
    string hrPassword;
    bool hrPasswordSet = false;
    unordered_map<string, string> userPasswords;
    bool recruiterPasswordSet = false;
    string recruiterPassword;

    string getMaskedPassword() {
        string password;
        char ch;
        while ((ch = _getch()) != '\r') {
            if (ch == '\b') {
                if (!password.empty()) {
                    cout << "\b \b";
                    password.pop_back();
                }
            }
            else {
                password.push_back(ch);
                cout << '*';
            }
        }
        cout << endl;
        return password;
    }

public:
    void recruiterDashboard() {
        while (true) {
            cout << "\n=============================================================== RECRUITER DASHBOARD ===============================================================\n";
            cout << "1. Post Job\n";
            cout << "2. View All Applications\n";
            cout << "3. Process Applications\n";
            cout << "4. View Shortlisted Candidates\n";

            cout << "5. Logout\n";
            cout << "Enter your choice: ";
            int choice;
            cin >> choice;

            if (choice == 1) {
                string title;
                int minExperience;
                string qualification;
                int ageLimit;
                cout << "Enter job title: ";
                cin.ignore();
                getline(cin, title);
                cout << "Enter minimum experience: ";
                cin >> minExperience;
                cout << "Enter qualification: ";
                cin.ignore();
                getline(cin, qualification);
                cout << "Enter age limit: ";
                cin >> ageLimit;
                recruiter.postJob(title, minExperience, qualification, ageLimit);
            }
            else if (choice == 3) {
                recruiter.processApplications();
            }
            else if (choice == 4) {
                recruiter.viewShortlistedCandidates();
            }

            else if (choice == 2) {
                recruiter.viewAllApplications();
            }


            else if (choice == 5) {
                break;
            }
            else {
                cout << "Invalid choice. Please try again.\n";
            }
        }
    }
    void hrLogin() {
        if (!hrPasswordSet) {
            cout << "Set HR password: ";
            hrPassword = getMaskedPassword();
            hrPasswordSet = true;
            cout << "HR password set successfully.\n";
        }
        else {
            cout << "Enter HR password: ";
            string password = getMaskedPassword();
            if (password == hrPassword) {
                cout << "HR Manager login successful.\n";
                hrManagerDashboard();
            }
            else {
                cout << "Incorrect password! Try again.\n";
            }
        }
    }

    void hrManagerDashboard() {
        while (true) {
            cout << "\n=============================================================== HR MANAGER DASHBOARD ===============================================================\n";
            cout << "1. View Shortlisted Candidates\n";
            cout << "2. Schedule Interviews\n";
            cout << "3. View Scheduled Interviews\n";
            cout << "4. Logout\n";
            cout << "Enter your choice: ";
            int choice;
            cin >> choice;

            if (choice == 1) {
                recruiter.sortShortlistedCandidates();
                recruiter.viewShortlistedCandidates();
            }
            else if (choice == 2) {

                cout << "Enter the candidate's name: ";
                string candidateName;
                cin.ignore();
                getline(cin, candidateName);

                cout << "Enter the job title: ";
                string jobTitle;
                getline(cin, jobTitle);

                cout << "Enter the interview date (DD/MM/YYYY): ";
                string date;
                getline(cin, date);

                cout << "Enter the interview time (HH:MM): ";
                string time;
                getline(cin, time);

                recruiter.scheduleInterview(candidateName, jobTitle, date, time);
            }
            else if (choice == 3) {
                recruiter.viewScheduledInterviews();
            }
            else if (choice == 4) {
                break;
            }
            else {
                cout << "Invalid choice. Please try again.\n";
            }
        }
    }


    void userDashboard(User* user) {
        while (true) {
            cout << "\n=============================================================== USER DASHBOARD ===============================================================\n";
            cout << "1. Submit CV\n";
            cout << "2. Apply for Job\n";
            cout << "3. Search Jobs by Experience\n";
            cout << "4. Check Notifications\n";
            cout << "5. Logout\n";
            cout << "Enter your choice: ";
            int choice;
            cin >> choice;

            if (choice == 1) {
                user->submitCV();
            }
            else if (choice == 2) {
                user->applyForJob(recruiter);
            }
            else if (choice == 3) {
                user->searchJobByExperience(recruiter.getJobPostings());
            }
            else if (choice == 4) {
                user->checkNotifications(recruiter);
            }
            else if (choice == 5) {
                break;
            }
            else {
                cout << "Invalid choice. Please try again.\n";
            }
        }
    }

    void mainMenu() {
        while (true) {
            cout << "\n=============================================================== JobXpert MAIN MENU ===============================================================\n";
            cout << "1. Recruiter Login\n";
            cout << "2. User Login\n";
            cout << "3. HR Manager Login\n";
            cout << "4. Register User\n";
            cout << "5. Exit\n";
            cout << "Enter your choice: ";
            int choice;
            cin >> choice;

            if (choice == 1) {
                if (!recruiterPasswordSet) {
                    cout << "Set recruiter password: ";
                    recruiterPassword = getMaskedPassword();
                    recruiterPasswordSet = true;
                    cout << "Recruiter password set successfully.\n";
                }
                else {
                    cout << "Enter recruiter password: ";
                    string password = getMaskedPassword();
                    if (password == recruiterPassword) {
                        cout << "Recruiter login successful.\n";
                        recruiterDashboard();
                    }
                    else {
                        cout << "Incorrect password! Try again.\n";
                    }
                }
            }
            else if (choice == 2) {
                cout << "Enter your username: ";
                string userName;
                cin.ignore();
                getline(cin, userName);

                if (userPasswords.count(userName)) {
                    cout << "Enter your password: ";
                    string password = getMaskedPassword();

                    if (password == userPasswords[userName]) {
                        cout << "User login successful.\n";
                        User* currentUser = nullptr;
                        for (auto* user : users) {
                            if (user->getName() == userName) {
                                currentUser = user;
                                break;
                            }
                        }

                        if (currentUser) {
                            userDashboard(currentUser);
                        }
                        else {
                            cout << "Error: User not found.\n";
                        }
                    }
                    else {
                        cout << "Incorrect password! Try again.\n";
                    }
                }
                else {
                    cout << "User not registered. Please register first.\n";
                }
            }
            else if (choice == 3) {
                hrLogin();
            }
            else if (choice == 4) {
                cout << "Enter username to register: ";
                string userName;
                cin.ignore();
                getline(cin, userName);

                if (userPasswords.count(userName)) {
                    cout << "Username already exists. Please try a different username.\n";
                }
                else {
                    cout << "Enter a password for " << userName << ": ";
                    string password = getMaskedPassword();
                    userPasswords[userName] = password;

                    users.push_back(new User(userName));
                    cout << "User registered successfully.\n";
                }
            }
            else if (choice == 5) {
                cout << "\033[1;35m" << "EXITING PROGRAM! GOODBYEE! HOPE WE GET FULL MARKS \n" << "\033[0m";
                break;
            }
            else {
                cout << "Invalid choice! Try again.\n";
            }
        }
    }
};


int main() {
    cout << "\033[1;31m" << "============================================================'WELCOME TO OUR DSA PROJECT'============================================================\n""\033[0m" << endl;
   
    cout << "\033[1;36m" << "==============================================JOBXPERT: Connecting Talent with Opportunities, Seamlessly!=========================================\n" << "\033[0m";


    JobPortal portal;
    portal.mainMenu();
    return 0;

}