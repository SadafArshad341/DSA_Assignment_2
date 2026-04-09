#include <iostream>
#include <string>

using namespace std;

// Helper function to get current time
string getCurrentTime() {
    static int t = 10;
    return to_string(t++) + ":00";
}

// ==================== PART A: CIRCULAR LINKED LIST FOR STORIES ====================
struct Story {
    int storyID;
    string username;
    string content;
    string timestamp;
    string expiryTime;
    bool seen;
    int views;
};

class StoryNode {
public:
    Story story;
    StoryNode* next;

    StoryNode(Story s) {
        story = s;
        next = nullptr;
    }
};

class StoryCircle {
private:
    StoryNode* current;  // Current story being viewed
    int storyCount;

public:
    // Constructor
    StoryCircle() {
        current = nullptr;
        storyCount = 0;
    }

    // Destructor
    ~StoryCircle() {
        if (!current)
        {
            return;
        }

        StoryNode* temp = current->next;
        while (temp != current)
        {
            StoryNode* next = temp->next;
            delete temp;
            temp = next;
        }
        delete current;
    }


    // Add new story
    void addStory(Story newStory) {
        StoryNode* n = new StoryNode(newStory);

        if (!current) 
        {
            current = n;
            n->next = n;
        }
        else 
        {
            StoryNode* temp = current;
            while (temp->next != current)
                temp = temp->next;

            temp->next = n;
            n->next = current;
        }
        storyCount++;
    }

    // View next story (circular navigation)
    Story* viewNextStory() {
        if (!current) { return nullptr; }

        current = current->next;
        current->story.views++;
        current->story.seen = true;

        return &current->story;
    }

    // Remove expired stories

    void removeExpiredStories() {
        if (!current) return;

        StoryNode* temp = current;
        StoryNode* prev = nullptr;
        int initialCount = storyCount;

        do {
            
            bool expired = temp->story.views >= 5;

            if (expired)
            {
                StoryNode* toDelete = temp;

                if (temp->next == temp) { // only one node
                    delete temp;
                    current = nullptr;
                    storyCount--;
                    return;
                }

                // remove node from circular list
                if (prev) {
                    prev->next = temp->next;
                }
                else { // removing head/current
                    StoryNode* last = current;
                    while (last->next != current)
                        last = last->next;
                    last->next = current->next;
                    current = current->next;
                    temp = current;
                }

                temp = temp->next;
                delete toDelete;
                storyCount--;
            }
            else {
                prev = temp;
                temp = temp->next;
            }
        } while (temp != current);

        if (initialCount == storyCount) {
            cout << "No expired stories.\n";
        }
        else {
            cout << "Expired stories removed.\n";
        }
    }


    // Display all active stories
    void displayActiveStories() {
        if (!current) return;

        StoryNode* temp = current;
        do 
        {
            cout << temp->story.username << " - " << temp->story.content << endl;
            temp = temp->next;
        }
        while (temp != current);
    }

    // Get story count
    int getStoryCount() {
        return storyCount;
    }

    // Find stories by username
    void findStoriesByUser(string username) {
        if (!current) return;

        StoryNode* temp = current;
        do {
            if (temp->story.username == username)
                cout << temp->story.content << endl;
            temp = temp->next;
        } while (temp != current);
    }

    // Mark story as seen
    void markCurrentAsSeen() {
        if (current) current->story.seen = true;
    }


    // Get current story
    Story* getCurrentStory() {
        if (!current) return nullptr;
        return &current->story;
    }
};

// ==================== PART B: DOUBLY LINKED LIST FOR NAVIGATION ====================
struct Page {
    string url;
    string title;
    string visitTime;
    int visitCount;
};

class PageNode {
public:
    Page page;
    PageNode* prev;
    PageNode* next;

    PageNode(Page p) {
        page = p;
        prev = nullptr;
        next = nullptr;
    }
};

class NavigationHistory {
private:
    PageNode* current;  // Current page being viewed
    PageNode* head;     // First page in history
    PageNode* tail;     // Last page in history
    int pageCount;

public:

    // Constructor
    NavigationHistory() {
        current = nullptr;
        head = nullptr;
        tail = nullptr;
        pageCount = 0;
    }

    ~NavigationHistory() {
        PageNode* temp = head;
        while (temp) 
        {
            PageNode* next = temp->next;
            delete temp;
            temp = next;
        }
    }

    // Navigate to new page
    void navigateTo(Page newPage) {
        PageNode* n = new PageNode(newPage);

        if (!head)
        {
            head = tail = current = n;
        }
        else
        {
            // delete forward history
            PageNode* temp = current->next;
            while (temp) 
            {
                PageNode* next = temp->next;
                delete temp;
                temp = next;
            }

            current->next = n;
            n->prev = current;
            current = n;
            tail = n;
        }
    }


    // Go back to previous page
    Page* goBack() {
        if (current && current->prev) {
            current = current->prev;
            return &current->page;
        }
        return nullptr;
    }

    // Go forward to next page

    Page* goForward() {
        if (current && current->next) 
        {
            current = current->next;
            return &current->page;
        }
        return nullptr;
    }

    // Display entire history
    void displayHistory() {
        PageNode* temp = head;
        while (temp) 
        {
            if (temp == current) cout << "-> ";
            cout << temp->page.title << endl;
            temp = temp->next;
        }
    }

    // Clear history
    void clearHistory() {
        PageNode* temp = head;
        while (temp) {
            PageNode* next = temp->next;
            delete temp;
            temp = next;
        }
        head = tail = current = nullptr;
        pageCount = 0; 
    }

    // Jump to specific page by index
    Page* jumpToPage(int index) {
        PageNode* temp = head;
        int i = 0;

        while (temp)
        {
            if (i == index) 
            {
                current = temp;
                return &current->page;
            }
            temp = temp->next;
            i++;
        }
        return nullptr;
    }

    // Get browsing statistics
    void getStatistics() {
        if (!head) {
            cout << "No browsing history.\n";
            return;
        }

        cout << "\n--- Browsing Statistics ---\n";

        // Total pages
        cout << "Total Pages Visited: " << pageCount << endl;

        // Most visited page
        PageNode* temp = head;
        string mostVisited = head->page.title;
        int maxVisits = head->page.visitCount;

        while (temp) {
            if (temp->page.visitCount > maxVisits) {
                maxVisits = temp->page.visitCount;
                mostVisited = temp->page.title;
            }
            temp = temp->next;
        }

        cout << "Most Visited Page: " << mostVisited << endl;

        // Simulated time spent
        cout << "\nTime spent on pages:\n";
        temp = head;
        while (temp) {
            cout << temp->page.title << " -> "
                << (5 + rand() % 10) << " mins\n";
            temp = temp->next;
        }
    }

    // Check if can go back
    bool canGoBack() {
        return current && current->prev;
    }

    // Check if can go forward
    bool canGoForward() {
        return current && current->next;
    }

    // Get current page
    Page* getCurrentPage() {
        if (!current) return nullptr;
        return &current->page;
    }
};
// ==================== PART C: DOUBLE CIRCULAR LINKED LIST FOR FRIENDS ====================
enum Status { ONLINE, OFFLINE, AWAY };

struct Friend {
    int userID;
    string name;
    Status status;
    string lastSeen;
};

class FriendNode {
public:
    Friend friendData;
    FriendNode* prev;
    FriendNode* next;

    FriendNode(Friend f) {
        friendData = f;
        prev = nullptr;
        next = nullptr;
    }
};

class FriendCircle {
private:
    FriendNode* head;     // Reference node for circular list
    int friendCount;

public:
    // Constructor
    FriendCircle() {
        head = nullptr;
        friendCount = 0;
    }

    // Destructor
    ~FriendCircle() {
        if (!head) return;

        FriendNode* temp = head->next;
        while (temp != head) {
            FriendNode* next = temp->next;
            delete temp;
            temp = next;
        }
        delete head;
    }

    // Add friend
    void addFriend(Friend newFriend) {
        FriendNode* n = new FriendNode(newFriend);

        if (!head) 
        {
            head = n;
            n->next = n;
            n->prev = n;
        }
        else
        {
            FriendNode* tail = head->prev;

            tail->next = n;
            n->prev = tail;
            n->next = head;
            head->prev = n;
        }
        friendCount++;
    }

    // Remove friend by userID
    bool removeFriend(int userID) {
        if (!head) return false;

        FriendNode* temp = head;
        do {
            if (temp->friendData.userID == userID)
            {

                if (temp->next == temp) 
                {
                    delete temp;
                    head = nullptr;
                }
                else 
                {
                    temp->prev->next = temp->next;
                    temp->next->prev = temp->prev;

                    if (temp == head)
                        head = temp->next;

                    delete temp;
                }
                friendCount--;
                return true;
            }
            temp = temp->next;
        } while (temp != head);

        return false;
    }


    // Display all friends (forward direction)
    void displayFriendsForward() {
        if (!head) return;

        FriendNode* temp = head;
        do {
            cout << temp->friendData.name << endl;
            temp = temp->next;
        } while (temp != head);
    }


    // Display all friends (backward direction)
    void displayFriendsBackward() {
        if (!head) return;

        FriendNode* temp = head->prev;
        FriendNode* start = temp;

        do 
        {
            cout << temp->friendData.name << endl;
            temp = temp->prev;
        }
        while (temp != start);
    }

    // Find friend by userID
    Friend* findFriend(int userID) {
        if (!head) return nullptr;

        FriendNode* temp = head;
        do {
            if (temp->friendData.userID == userID)
                return &temp->friendData;
            temp = temp->next;
        } while (temp != head);

        return nullptr;
    }

    // Update friend status
    bool updateStatus(int userID, Status newStatus) {
        Friend* f = findFriend(userID);
        if (f) {
            f->status = newStatus;
            return true;
        }
        return false;
    }

    // Get friend count

    int getOnlineCount() {
        if (!head) return 0;

        int count = 0;
        FriendNode* temp = head;
        do {
            if (temp->friendData.status == ONLINE)
                count++;
            temp = temp->next;
        } while (temp != head);

        return count;
    }

    // Display online friends only
    void displayOnlineFriends() {
        if (!head) return;

        FriendNode* temp = head;
        do {
            if (temp->friendData.status == ONLINE)
                cout << temp->friendData.name << endl;
            temp = temp->next;
        } while (temp != head);
    }

    // Friend suggestions (based on connections - simplified)
    void suggestFriends() {
        if (head == nullptr)
        {
            cout << "No friends to suggest.\n";
            return;
        }

        FriendNode* temp = head;

        cout << "\n--- Friend Suggestions ---\n";

        do
        {
            if (temp->friendData.status != ONLINE)
            {
                cout << "You can connect with: " << temp->friendData.name << " (UserID: " << temp->friendData.userID << ")" << endl;
            }
            temp = temp->next;
        } while (temp != head);
    }
};

// ==================== MAIN DRIVER PROGRAM ====================
int main() {
    cout << "========================================\n";
    cout << "SOCIAL MEDIA BACKEND SIMULATION\n";
    cout << "Assignment 2: Advanced Operations\n";
    cout << "========================================\n\n";

    // Part A: Story Circle Demo
    cout << "\n--- PART A: Story Rotation (Circular Linked List) ---\n";
    StoryCircle stories;

    stories.addStory({ 1,"Ali","Hi",getCurrentTime(),"24h",false,0 });
    stories.addStory({ 2,"Sara","Hello",getCurrentTime(),"24h",false,0 });

    stories.displayActiveStories();

    Story* s = stories.viewNextStory();
    if (s) cout << "\nViewing: " << s->content << endl;

    // Part B: Navigation History Demo
    cout << "\n--- PART B: Back/Forward Navigation ---\n";
    NavigationHistory history;

    history.navigateTo({ "google.com","Google",getCurrentTime(),1 });
    history.navigateTo({ "youtube.com","YouTube",getCurrentTime(),1 });

    history.displayHistory();

    history.goBack();
    cout << "\nAfter Back:\n";
    history.displayHistory();

    // Part C: Friend Circle Demo
    cout << "\n--- PART C: Friend Connections ---\n";
    FriendCircle friends;

    friends.addFriend({ 1,"Ali",ONLINE,"now" });
    friends.addFriend({ 2,"Sara",OFFLINE,"1hr" });

    friends.displayFriendsForward();

    cout << "\nOnline Friends:\n";
    friends.displayOnlineFriends();

    cout << "\n========================================\n";
    cout << "Program Completed Successfully!\n";
    cout << "========================================\n";

    return 0;
}