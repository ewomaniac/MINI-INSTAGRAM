#include <iostream>
#include <string>
#include <ctime>
#include <fstream>
#include <vector>
#include<sstream>
#include <iomanip>
using namespace std;
string blue = "\033[34m";
string red = "\033[31m";
string reset = "\033[0m";
string cyan = "\033[36m";
string green = "\033[32m";
string yellow = "\033[33m";
class User;
class LinkedList;
class Graph;

string getTime()
{
    time_t t = time(0);
    if (t == -1)
    {
        return " ";
    }
    tm now;
    if (localtime_s(&now, &t) != 0)
    {
        return " ";
    }
    ostringstream oss;
    oss << now.tm_hour << ":"
        << setw(2) << setfill('0') << now.tm_min << " "
        << (now.tm_mon + 1) << "/"
        << now.tm_mday << "/"
        << (now.tm_year + 1900);
    return oss.str();
}
struct date
{
    int day;
    int month;
    int year;
};
struct textNode
{
    string text1;
    string text2;
    textNode* next;
    textNode(string data1, string data2) : text1(data1), text2(data2), next(nullptr) {}
};

struct UserInfo
{
    string UserName;
    string password;
    date birthdate;
    string city;
    string email;
};
class Post
{
private:

    textNode* postTop;

public:
    Post() : postTop(nullptr) {}
    ~Post()
    {
        while (postTop)
        {
            textNode* temp = postTop;
            postTop = postTop->next;
            delete temp;
        }
    }

    bool postEmpty() const { return postTop == nullptr; }

    void addPostStack(string caption, string time)
    {
        textNode* newNode = new textNode(caption, time);
        newNode->next = postTop;
        postTop = newNode;
    }

    void viewPosts() const
    {
        if (postEmpty())
        {
            cout << yellow << "No posts to display.\n" << reset;
            return;
        }

        textNode* current = postTop;
        while (current)
        {
            cout << yellow << "CAPTION: " << current->text1 << endl << current->text2 << "\n\n" << reset;
            current = current->next;
        }
    }
};
class Notifications
{
private:

    textNode* front;
    textNode* rear;

public:
    Notifications() : front(nullptr), rear(nullptr) {}
    ~Notifications()
    {
        while (front)
        {
            textNode* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
    }

    bool NotificationEmpty() const { return front == nullptr; }

    void storeNotication(string value, string time)
    {
        textNode* newNode = new textNode(value, time);
        if (NotificationEmpty())
        {
            front = rear = newNode;
        }
        else
        {
            rear->next = newNode;
            rear = newNode;
        }
    }

    void viewNotifications() const
    {
        if (NotificationEmpty())
        {
            cout << yellow << "No New Notifications.\n" << reset;
            return;
        }

        textNode* current = front;
        while (current)
        {
            cout << yellow << current->text1 << " at " << current->text2 << "\n" << reset;
            current = current->next;
        }
    }
};

class RealTimeMessages
{
private:

    textNode* front;
    textNode* rear;

public:
    RealTimeMessages() : front(nullptr), rear(nullptr) {}
    ~RealTimeMessages()
    {
        while (front)
        {
            textNode* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
    }

    bool MessagesEmpty() const { return front == nullptr || rear == nullptr; }

    void storeMessages(string value, string value2)
    {
        textNode* newNode = new textNode(value, value2);
        if (MessagesEmpty())
        {
            front = rear = newNode;
        }
        else
        {
            rear->next = newNode;
            rear = newNode;
        }
    }

    void viewMessages() const
    {
        if (MessagesEmpty())
        {
            cout << yellow << "No messages.\n" << reset;
            return;
        }

        textNode* current = front;
        while (current)
        {
            cout << yellow << current->text1 << " at " << current->text2 << "\n" << reset;
            current = current->next;
        }
    }
};
class FriendRequests
{
private:
    textNode* front;
    textNode* rear;
    int countRequests;
public:
    FriendRequests() : front(nullptr), rear(nullptr) { countRequests = 0; }
    bool FriendRequestsEmpty() const { return front == nullptr; }
    void storeRequest(string sender)
    {

        textNode* newNode = new textNode(sender, getTime());
        if (FriendRequestsEmpty())
        {
            front = rear = newNode;
        }
        else
        {
            rear->next = newNode;
            rear = newNode;
        }
        countRequests++;
    }
    int getCount()
    {
        return countRequests;
    }
    int indexofUser(string sender)
    {
        int index = 1;
        textNode* current = front;
        while (current)
        {
            if (current->text1 == sender)
            {
                return index;
            }
            current = current->next;
            index++;
        }

    }
    string dequeRequest(string u)
    {
        if (!FriendRequestsEmpty())
        {
            int index = 1;
            textNode* current = front;
            textNode* prev = current;
            while (current)
            {
                if (current->text1==u)
                {
                    if (current == front)
                    {
                        front = current->next;
                    }
                    else
                    {
                        prev->next = current->next;
                        return current->text1;
                    }
                }
                prev = current;
                current = current->next;
                index++;
            }
            delete prev;
        }
        else
        {
            cout << " ";
        }

    }
    void viewFriendRequests() const
    {
        if (FriendRequestsEmpty())
        {
            cout << yellow << "No New Friend Requests.\n" << reset;
            return;
        }
        int index = 1;
        textNode* current = front;
        while (current)
        {
            cout << blue << "[ " << index << " ]" << reset << endl;
            cout << yellow << current->text1 << "'s Friend Request at " << current->text2 << "\n" << reset;
            current = current->next;
        }
    }
};
class User
{
public:

    UserInfo info;
    Post userPost;
    Post TimeLine;
    Notifications userNotifications;
    RealTimeMessages msgs;
    FriendRequests requests;
public:
    static int userCount;

    User() { userCount++; }
    User(string userName, string password, date birthdate, string city, string email)
        : info{ userName, password, birthdate, city, email }
    {
        userCount++;
    }

    void makeUser()
    {
        cout << cyan << "Enter your UserName: " << reset;
        cin >> info.UserName;
        cout << cyan << "Enter your Password: " << reset;
        cin >> info.password;
        cout << cyan << "Enter your BirthDate:\n";
        cout << "Date: " << reset;
        cin >> info.birthdate.day;
        cout << cyan << "Month: " << reset;
        cin >> info.birthdate.month;
        cout << cyan << "Year: " << reset;
        cin >> info.birthdate.year;
        cout << cyan << "Enter your City: " << reset;
        cin >> info.city;
        cout << cyan << "Enter your Email: " << reset;
        cin >> info.email;
    }

    string GetUserName() const { return info.UserName; }
    string GetPassword() const { return info.password; }
    string GetCity() const { return info.city; }
    string GetEmail() const { return info.email; }
    date GetBirthdate() const { return info.birthdate; }

    void viewPosts() const
    {
        userPost.viewPosts();
    }
    void viewTimeline() const
    {
        TimeLine.viewPosts();
    }

    void sendMessage(User& receiver)
    {
        string message, msgTime;
        cout << cyan << "Enter Message to send: " << reset;
        cin.ignore();
        getline(cin, message);
        msgTime = getTime();
        if (info.UserName == receiver.info.UserName)
        {
            msgs.storeMessages(info.UserName + ": " + message, msgTime);
        }
        else
        {
            msgs.storeMessages(info.UserName + ": " + message, msgTime);
            receiver.msgs.storeMessages(info.UserName + ": " + message, msgTime);
            receiver.userNotifications.storeNotication("You have a new message from" + info.UserName, msgTime);
        }
    }

    void viewMessages() const
    {
        msgs.viewMessages();
    }

    void sendFriendRequest(User& receiver)
    {
        receiver.userNotifications.storeNotication("Friend request from " + info.UserName, getTime());
        receiver.requests.storeRequest(info.UserName);
    }

    void viewNotifications() const
    {
        userNotifications.viewNotifications();
    }
    void viewRequests()
    {
        requests.viewFriendRequests();
    }
    void printUserInfo() const
    {
        cout << yellow << "Username: " << info.UserName << "\nCity: " << info.city << "\nEmail: " << info.email << reset << endl;
    }
    int countofRequest()
    {
        return requests.getCount();
    }

};
int User::userCount = 0;
struct UserNode
{
    User user;
    UserNode* next;
    UserNode(User newUser) : user(newUser), next(nullptr) {}
};

class LinkedList
{
private:


public:
    UserNode* head;
    LinkedList() : head(nullptr) {}
    ~LinkedList() {
        while (head)
        {
            UserNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    UserNode* getHead()
    {
        return head;
    }
    void addinList(const User& newUser)
    {
        UserNode* newNode = new UserNode(newUser);
        newNode->next = head;
        head = newNode;
    }

    User* findUser(const string& username)
    {
        UserNode* current = head;
        while (current)
        {
            cout << "Checking user: " << current->user.GetUserName() << endl; // Debug line
            if (current->user.GetUserName() == username)
            {
                cout << "User found: " << current->user.GetUserName() << endl; // Debug line
                return &(current->user);
            }
            current = current->next;
        }
        cout << "User not found: " << username << endl; // Debug line
        return nullptr;
    }


    void displayUsers() const
    {
        UserNode* current = head;
        while (current)
        {
            cout << current->user.GetUserName() << " ";
            current = current->next;
        }
        cout << endl;
    }

    LinkedList copy() const
    {
        LinkedList newList;
        UserNode* current = head;
        while (current)
        {
            newList.addinList(current->user);
            current = current->next;
        }
        return newList;
    }

    int size() const
    {
        int count = 0;
        UserNode* current = head;
        while (current)
        {
            count++;
            current = current->next;
        }
        return count;
    }
};

class Graph
{
public:
    struct GraphNode
    {
        User data;
        LinkedList Following;
        LinkedList Followers;
        GraphNode* next;

        GraphNode(const User& userData) : data(userData), next(nullptr) {}
    };

private:
    GraphNode* head;

public:
    Graph() : head(nullptr) {}
    ~Graph()
    {
        while (head)
        {
            GraphNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void addNode(const User& data)
    {
        GraphNode* newGraphNode = new GraphNode(data);
        if (!head)
        {
            head = newGraphNode;
        }
        else
        {
            GraphNode* temp = head;
            while (temp->next)
            {
                temp = temp->next;
            }
            temp->next = newGraphNode;
        }
    }

    void addEdge(const string& u, const string& v)
    {
        GraphNode* source = getNode(u);
        GraphNode* destination = getNode(v);
        if (!source || !destination) return;
        source->Following.addinList(destination->data);
        destination->Followers.addinList(source->data);
    }

    LinkedList GetFollowing(const string& id)
    {
        GraphNode* node = getNode(id);
        return node->Following.copy();
    }

    LinkedList GetFollowers(const string& id)
    {
        GraphNode* node = getNode(id);
        return node->Followers.copy();
    }

    void print() const
    {
        GraphNode* current = head;
        while (current)
        {
            cout << current->data.GetUserName() << ": ";
            current->Following.displayUsers();
            current = current->next;
        }
    }

    int Userscount() const
    {
        int count = 0;
        GraphNode* current = head;
        while (current)
        {
            count++;
            current = current->next;
        }
        return count;
    }

    void saveToFile(const string& filename) const
    {
        ofstream onfile(filename);
        if (onfile.is_open())
        {
            int userCount = Userscount();
            onfile << userCount << endl;
            GraphNode* current = head;
            while (current)
            {
                const User& user = current->data;
                onfile << user.GetUserName() << "," << user.GetPassword() << ","
                    << user.GetBirthdate().day << "," << user.GetBirthdate().month << "," << user.GetBirthdate().year << ","
                    << user.GetCity() << "," << user.GetEmail() << endl;
                onfile << current->Following.size() << "," << current->Followers.size() << endl;
                current = current->next;
            }
            cout << green << "--------------------------------------\n";
            cout << "|                                      |\n";
            cout << "   Users Saved To File Successfully !   \n";
            cout << "|                                      |\n";
            cout << " -------------------------------------\n" << reset;
        }
        else
        {
            cout << red << "--------------------------------------\n";
            cout << "|                                     |\n";
            cout << "  Error While Opening " << filename << "    \n";
            cout << "|                                     |\n";
            cout << " -------------------------------------\n" << reset;
        }
        onfile.close();
    }

    void loadFromFile(const string& filename)
    {
        ifstream onfile(filename);
        if (onfile.is_open())
        {
            int num_users;
            onfile >> num_users;
            onfile.ignore();

            for (int i = 0; i < num_users; ++i)
            {
                string line;
                getline(onfile, line);
                vector<string> tokens;
                istringstream iss(line);
                string token;

                while (getline(iss, token, ','))
                {
                    tokens.push_back(token);
                }

                if (tokens.size() == 7)
                {
                    string username = tokens[0];
                    string password = tokens[1];
                    date birthdate = { stoi(tokens[2]), stoi(tokens[3]), stoi(tokens[4]) };
                    string city = tokens[5];
                    string email = tokens[6];

                    User newUser(username, password, birthdate, city, email);
                    addNode(newUser);

                    if (onfile >> token) {
                        vector<string> followTokens;
                        istringstream followStream(token);
                        while (getline(followStream, token, ','))
                        {
                            followTokens.push_back(token);
                        }
                        if (followTokens.size() == 2)
                        {
                            int following_count = stoi(followTokens[0]);
                            int followers_count = stoi(followTokens[1]);
                        }
                    }
                    onfile.ignore();
                }
            }

            cout << green << " ------------------------------------\n";
            cout << "|                                    |\n";
            cout << "  Users Loaded from the File  \n";
            cout << "|                                    |\n";
            cout << "  Successfully!  " << endl;
            cout << "|                                    |\n";
            cout << " ------------------------------------\n" << reset;
        }
        else
        {
            cout << red << "--------------------------------------\n";
            cout << "|                                     |\n";
            cout << "  Error While Opening " << filename << "    \n";
            cout << "|                                     |\n";
            cout << " -------------------------------------\n" << reset;
        }
        onfile.close();
    }


    GraphNode* getNode(const string& id) const
    {
        GraphNode* current = head;
        while (current)
        {
            if (current->data.GetUserName() == id) return current;
            current = current->next;
        }
        return nullptr;
    }
    User getUser(string u)
    {
        GraphNode* current = head;
        while (current)
        {
            if (current->data.GetUserName() == u) return current->data;
            current = current->next;
        }
    }

};


class Instagram
{
public:
    User CurrentUser;
    LinkedList allUsers;
    LinkedList following;
    Graph userGraph;

    void AcceptFriendRequest(User Sender, User Receiver)
    {
        userGraph.addEdge(Sender.GetUserName(), Receiver.GetUserName());
        Sender.userNotifications.storeNotication(Receiver.info.UserName + " accepted your Friend Request", getTime());
    }
    void addPost(User* CurrentUser)
    {
        string caption, postTime;
        cout << cyan << "Enter Caption of the Post: " << reset;
        cin.ignore();
        getline(cin, caption);
        postTime = getTime();
        CurrentUser->userPost.addPostStack(caption, postTime);
        following = userGraph.GetFollowers(CurrentUser->info.UserName);
        UserNode* current;
        current = following.getHead();
        while (current != nullptr)
        {
            current->user.TimeLine.addPostStack(caption, postTime);
            current = current->next;
        }

    }
    
    void AcceptFriendRequest(string r, User* current)
    {
        string u = CurrentUser.requests.dequeRequest(r);
        userGraph.addEdge(u, current->GetUserName());
        User Sender = userGraph.getUser(u);
        Sender.userNotifications.storeNotication(current->GetUserName() + " accepted your Friend Request", getTime());
        cout << green << "Friend request accepted successfully!\n" << reset;

    }

};
int main()
{
    Instagram g;
    g.userGraph.loadFromFile("users.txt");
    User::userCount = g.userGraph.Userscount();
    User* currentUser = nullptr;
    string username, password;
    string choice;

    while (true)
    {
        if (!currentUser)
        {
            cout << blue << "|------------------------------------|\n";
            cout << "\n|           MINI INSTAGRAM          \n";
            cout << "|------------------------------------|\n";
            cout << "|                                    |\n";
            cout << "|-------    1. Sign Up      ---------|\n";
            cout << "|                                    |\n";
            cout << "|-----      2. Login          -------|\n";
            cout << "|                                    |\n";
            cout << "|---        3. Exit             -----|\n";
            cout << "|------------------------------------|\n" << reset;
        }
        else
        {
            cout << green << "|------------------------------------|\n";
            cout << "         " << currentUser->GetUserName() << " is Logged In   \n";
            cout << "|------------------------------------|\n";
            cout << "|                                    |\n";
            cout << "|      =>   1. Add Post              |\n";
            cout << "|      =>   2. View Posts            |\n";
            cout << "|      =>   3. View Timeline         |\n";
            cout << "|      =>   4. Send Friend Request   |\n";
            cout << "|      =>   5. View Profile          |\n";
            cout << "|      =>   6. View Notifications    |\n";
            cout << "|      =>   7. Send Message          |\n";
            cout << "|      =>   8. View Messages         |\n";
            cout << "|      =>   9. View Friend Request   |\n";
            cout << "|      =>   10. Logout               |\n";
            cout << "|                                    |\n";
            cout << "|------------------------------------|\n" << reset;
        }
        cout << yellow << "==>  " << reset;
        getline(cin, choice);

        if (!currentUser)
        {
            if (choice == "1")
            {
                User newUser;
                newUser.makeUser();
                g.userGraph.addNode(newUser);
                cout << green << "\nUser registered successfully!\n" << reset;
                g.userGraph.saveToFile("users.txt");
            }
            else if (choice == "2")
            {
                cout << cyan << "Enter username: " << reset;
                getline(cin, username);
                cout << cyan << "Enter password: " << reset;
                getline(cin, password);
                Graph::GraphNode* node = g.userGraph.getNode(username);
                if (node && node->data.GetPassword() == password)
                {
                    currentUser = &(node->data);
                    cout << green << "Login successful!\n" << reset;
                }
                else
                {
                    cout << red << "Invalid username or password!\n" << reset;
                }
            }
            else if (choice == "3")
            {
                g.userGraph.saveToFile("users.txt");
                cout << yellow << "Goodbye!\n" << reset;
                return 0;
            }
            else
            {
                cout << red << "Invalid choice!\n" << reset;
            }
        }
        else
        {
            if (choice == "1")
            {
                g.addPost(currentUser);
                cout << green << "Post added successfully!\n" << reset;
                g.userGraph.saveToFile("users.txt");
            }
            else if (choice == "2")
            {
                currentUser->viewPosts();
            }
            else if (choice == "3")
            {
                currentUser->viewTimeline();

            }
            else if (choice == "4")
            {
                string friendUsername;
                cout << cyan << "Enter username to send friend request: " << reset;
                getline(cin, friendUsername);
                Graph::GraphNode* friendNode = g.userGraph.getNode(friendUsername);
                if (friendNode)
                {
                    currentUser->sendFriendRequest(friendNode->data);
                    cout << green << "Friend request sent!\n" << reset;
                    g.userGraph.saveToFile("users.txt");
                }
                else
                {
                    cout << red << "User not found.\n" << reset;
                }
            }
            else if (choice == "5")
            {
                currentUser->printUserInfo();
            }
            else if (choice == "6")
            {
                currentUser->viewNotifications();
            }
            else if (choice == "7")
            {
                string recipientUsername;
                cout << cyan << "Enter username to send message: " << reset;
                getline(cin, recipientUsername);
                Graph::GraphNode* recipientNode = g.userGraph.getNode(recipientUsername);
                if (recipientNode)
                {
                    currentUser->sendMessage(recipientNode->data);
                    cout << green << "Message sent successfully!\n" << reset;
                    g.userGraph.saveToFile("users.txt");
                }
                else
                {
                    cout << red << "User not found.\n" << reset;
                }
            }
            else if (choice == "8")
            {
                currentUser->viewMessages();
            }
            else if (choice == "9")
            {
                if (currentUser->countofRequest() == 0)
                {
                    cout << red << "No new Requests.\n" << reset;
                }
                else
                {
                    currentUser->viewRequests();
                    string recipientUsername;
                    cout << cyan << "Enter username to Accept Request: " << reset;
                    getline(cin, recipientUsername);
                    g.AcceptFriendRequest(recipientUsername, currentUser);
                }

            }

            else if (choice == "10")
            {
                currentUser = nullptr;
                cout << yellow << "Logged out successfully!\n" << reset;
            }
            else
            {
                cout << red << "Invalid choice!\n" << reset;
            }
        }
    }
    return 0;
}
