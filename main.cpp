#include <iostream>
#include <string>
#include <fstream>


using namespace std;

struct User {
    int id;
    string name;
    string bio;
    User* next;
};

struct Post {
    int postID;
    int userID;
    string text;
    Post* next;
};

struct Follow {
    int followerID;
    int followingID;
    Follow* next;
};

User*   userHead   = nullptr;
Post*   postHead   = nullptr;
Follow* followHead = nullptr;

string trim(const string& s) {
    int start = 0, end = (int)s.size() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\r' || s[start] == '\n')) start++;
    while (end >= start && (s[end]   == ' ' || s[end]   == '\r' || s[end]   == '\n')) end--;
    return (start > end) ? "" : s.substr(start, end - start + 1);
}

void loadUsers() {
    ifstream inFile("users.txt");
    if (!inFile.is_open()) return;

    string line;
    while (getline(inFile, line)) {
        line = trim(line);
        if (line.empty()) continue;

        size_t p1 = line.find('|');
        if (p1 == string::npos) continue;
        size_t p2 = line.find('|', p1 + 1);
        if (p2 == string::npos) continue;

        User* u  = new User();
        u->id    = stoi(line.substr(0, p1));
        u->name  = line.substr(p1 + 1, p2 - p1 - 1);
        u->bio   = line.substr(p2 + 1);
        u->next  = nullptr;

        if (!userHead) { userHead = u; }
        else {
            User* cur = userHead;
            while (cur->next) cur = cur->next;
            cur->next = u;
        }
    }
    inFile.close();
}

void saveUsers() {
    ofstream outFile("users.txt");
    User* cur = userHead;
    while (cur) {
        outFile << cur->id << "|" << cur->name << "|" << cur->bio << "\n";
        cur = cur->next;
    }
    outFile.close();
}

void loadPosts() {
    ifstream inFile("posts.txt");
    if (!inFile.is_open()) return;

    string line;
    while (getline(inFile, line)) {
        line = trim(line);
        if (line.empty()) continue;

        size_t p1 = line.find('|');
        if (p1 == string::npos) continue;
        size_t p2 = line.find('|', p1 + 1);
        if (p2 == string::npos) continue;

        Post* p   = new Post();
        p->postID = stoi(line.substr(0, p1));
        p->userID = stoi(line.substr(p1 + 1, p2 - p1 - 1));
        p->text   = line.substr(p2 + 1);
        p->next   = nullptr;

        if (!postHead) { postHead = p; }
        else {
            Post* cur = postHead;
            while (cur->next) cur = cur->next;
            cur->next = p;
        }
    }
    inFile.close();
}

void savePosts() {
    ofstream outFile("posts.txt");
    Post* cur = postHead;
    while (cur) {
        outFile << cur->postID << "|" << cur->userID << "|" << cur->text << "\n";
        cur = cur->next;
    }
    outFile.close();
}

void loadFollows() {
    ifstream inFile("follows.txt");
    if (!inFile.is_open()) return;

    string line;
    while (getline(inFile, line)) {
        line = trim(line);
        if (line.empty()) continue;

        size_t p1 = line.find('|');
        if (p1 == string::npos) continue;

        Follow* f      = new Follow();
        f->followerID  = stoi(line.substr(0, p1));
        f->followingID = stoi(line.substr(p1 + 1));
        f->next        = nullptr;

        if (!followHead) { followHead = f; }
        else {
            Follow* cur = followHead;
            while (cur->next) cur = cur->next;
            cur->next = f;
        }
    }
    inFile.close();
}

void saveFollows() {
    ofstream outFile("follows.txt");
    Follow* cur = followHead;
    while (cur) {
        outFile << cur->followerID << "|" << cur->followingID << "\n";
        cur = cur->next;
    }
    outFile.close();
}

void saveAll() {
    saveUsers();
    savePosts();
    saveFollows();
    cout << "  [✓] All data saved.\n";
}

int nextUserID() {
    int maxID = 0;
    User* cur = userHead;
    while (cur) { if (cur->id > maxID) maxID = cur->id; cur = cur->next; }
    return maxID + 1;
}

int nextPostID() {
    int maxID = 0;
    Post* cur = postHead;
    while (cur) { if (cur->postID > maxID) maxID = cur->postID; cur = cur->next; }
    return maxID + 1;
}


User* findUser(int id) {
    User* cur = userHead;
    while (cur) { if (cur->id == id) return cur; cur = cur->next; }
    return nullptr;
}

void addUser() {
    User* u = new User();
    u->id   = nextUserID();
    u->next = nullptr;

    cout << "  Enter name : "; getline(cin, u->name);
    cout << "  Enter bio  : "; getline(cin, u->bio);

    if (!userHead) { userHead = u; }
    else {
        User* cur = userHead;
        while (cur->next) cur = cur->next;
        cur->next = u;
    }
    cout << "  [✓] User added with ID: " << u->id << "\n";
}

void updateUser() {
    int id;
    cout << "  Enter user ID to update: "; cin >> id; cin.ignore();
    User* u = findUser(id);
    if (!u) { cout << "  [✗] User not found.\n"; return; }

    cout << "  New name (current: " << u->name << "): "; getline(cin, u->name);
    cout << "  New bio  (current: " << u->bio  << "): "; getline(cin, u->bio);
    cout << "  [✓] User updated.\n";
}

void deleteUserPosts(int userID) {
    while (postHead && postHead->userID == userID) {
        Post* tmp = postHead;
        postHead  = postHead->next;
        delete tmp;
    }
    if (!postHead) return;
    Post* prev = postHead;
    Post* cur  = postHead->next;
    while (cur) {
        if (cur->userID == userID) {
            prev->next = cur->next;
            delete cur;
            cur = prev->next;
        } else {
            prev = cur;
            cur  = cur->next;
        }
    }
}

void deleteUserFollows(int userID) {
    while (followHead &&
           (followHead->followerID == userID || followHead->followingID == userID)) {
        Follow* tmp = followHead;
        followHead  = followHead->next;
        delete tmp;
    }
    if (!followHead) return;
    Follow* prev = followHead;
    Follow* cur  = followHead->next;
    while (cur) {
        if (cur->followerID == userID || cur->followingID == userID) {
            prev->next = cur->next;
            delete cur;
            cur = prev->next;
        } else {
            prev = cur;
            cur  = cur->next;
        }
    }
}

void deleteUser() {
    int id;
    cout << "  Enter user ID to delete: "; cin >> id; cin.ignore();

    if (!userHead) { cout << "  [✗] No users exist.\n"; return; }

    User* prev = nullptr;
    User* cur  = userHead;
    while (cur && cur->id != id) { prev = cur; cur = cur->next; }

    if (!cur) { cout << "  [✗] User not found.\n"; return; }

    if (!prev) userHead  = cur->next;
    else       prev->next = cur->next;
    delete cur;

    deleteUserPosts(id);
    deleteUserFollows(id);
    cout << "  [✓] User " << id << " deleted along with their posts and follows.\n";
}

void displayUsers() {
    if (!userHead) { cout << "  No users found.\n"; return; }
    cout << "\n  ┌────┬──────────────────────┬───────────────────────────┐\n";
    cout <<   "  │ ID │ Name                 │ Bio                       │\n";
    cout <<   "  ├────┼──────────────────────┼───────────────────────────┤\n";
    User* cur = userHead;
    while (cur) {
        // simple formatted output
        string nm = cur->name.substr(0, 20);
        string bi = cur->bio.substr(0, 25);
        cout << "  │ " << cur->id;
        // pad id
        if (cur->id < 10) cout << "  ";
        else if (cur->id < 100) cout << " ";
        cout << " │ " << nm;
        for (int i = (int)nm.size(); i < 20; i++) cout << ' ';
        cout << " │ " << bi;
        for (int i = (int)bi.size(); i < 25; i++) cout << ' ';
        cout << " │\n";
        cur = cur->next;
    }
    cout << "  └────┴──────────────────────┴───────────────────────────┘\n";
}

void searchUserByID() {
    int id;
    cout << "  Enter user ID: "; cin >> id; cin.ignore();
    User* u = findUser(id);
    if (!u) { cout << "  [✗] User not found.\n"; return; }
    cout << "\n  ── User Found ──────────────────────\n";
    cout << "  ID   : " << u->id   << "\n";
    cout << "  Name : " << u->name << "\n";
    cout << "  Bio  : " << u->bio  << "\n";
    cout << "  ────────────────────────────────────\n";
}

void addPost() {
    int uid;
    cout << "  Enter your user ID: "; cin >> uid; cin.ignore();
    if (!findUser(uid)) { cout << "  [✗] User not found.\n"; return; }

    Post* p   = new Post();
    p->postID = nextPostID();
    p->userID = uid;
    p->next   = nullptr;
    cout << "  Enter post text: "; getline(cin, p->text);

    if (!postHead) { postHead = p; }
    else {
        Post* cur = postHead;
        while (cur->next) cur = cur->next;
        cur->next = p;
    }
    cout << "  [✓] Post added with ID: " << p->postID << "\n";
}

void viewUserPosts() {
    int uid;
    cout << "  Enter user ID: "; cin >> uid; cin.ignore();
    if (!findUser(uid)) { cout << "  [✗] User not found.\n"; return; }

    bool found = false;
    Post* cur = postHead;
    cout << "\n  ── Posts by User " << uid << " ──────────────────\n";
    while (cur) {
        if (cur->userID == uid) {
            cout << "  [Post #" << cur->postID << "] " << cur->text << "\n";
            found = true;
        }
        cur = cur->next;
    }
    if (!found) cout << "  No posts found for this user.\n";
    cout << "  ────────────────────────────────────\n";
}

void viewAllPosts() {
    if (!postHead) { cout << "  No posts found.\n"; return; }
    cout << "\n  ── All Posts ───────────────────────\n";
    Post* cur = postHead;
    while (cur) {
        User* u = findUser(cur->userID);
        string uname = u ? u->name : "Unknown";
        cout << "  [Post #" << cur->postID << " | User: " << uname
             << " (ID " << cur->userID << ")] " << cur->text << "\n";
        cur = cur->next;
    }
    cout << "  ────────────────────────────────────\n";
}

bool followExists(int followerID, int followingID) {
    Follow* cur = followHead;
    while (cur) {
        if (cur->followerID == followerID && cur->followingID == followingID) return true;
        cur = cur->next;
    }
    return false;
}

void followUser() {
    int frid, fgid;
    cout << "  Your user ID       : "; cin >> frid; cin.ignore();
    cout << "  User ID to follow  : "; cin >> fgid; cin.ignore();

    if (!findUser(frid)) { cout << "  [✗] Follower user not found.\n"; return; }
    if (!findUser(fgid)) { cout << "  [✗] Target user not found.\n";   return; }
    if (frid == fgid)    { cout << "  [✗] You cannot follow yourself.\n"; return; }
    if (followExists(frid, fgid)) { cout << "  [!] Already following this user.\n"; return; }

    Follow* f      = new Follow();
    f->followerID  = frid;
    f->followingID = fgid;
    f->next        = nullptr;

    if (!followHead) { followHead = f; }
    else {
        Follow* cur = followHead;
        while (cur->next) cur = cur->next;
        cur->next = f;
    }
    cout << "  [✓] You are now following user " << fgid << ".\n";
}

void unfollowUser() {
    int frid, fgid;
    cout << "  Your user ID         : "; cin >> frid; cin.ignore();
    cout << "  User ID to unfollow  : "; cin >> fgid; cin.ignore();

    if (!followHead) { cout << "  [✗] No follow records exist.\n"; return; }

    Follow* prev = nullptr;
    Follow* cur  = followHead;
    while (cur) {
        if (cur->followerID == frid && cur->followingID == fgid) {
            if (!prev) followHead  = cur->next;
            else       prev->next  = cur->next;
            delete cur;
            cout << "  [✓] Unfollowed user " << fgid << ".\n";
            return;
        }
        prev = cur;
        cur  = cur->next;
    }
    cout << "  [✗] Follow relationship not found.\n";
}

void viewFollowing() {
    int uid;
    cout << "  Enter user ID: "; cin >> uid; cin.ignore();
    if (!findUser(uid)) { cout << "  [✗] User not found.\n"; return; }

    cout << "\n  ── " << findUser(uid)->name << " is following ──────────\n";
    bool found = false;
    Follow* cur = followHead;
    while (cur) {
        if (cur->followerID == uid) {
            User* u = findUser(cur->followingID);
            cout << "  → User #" << cur->followingID;
            if (u) cout << " (" << u->name << ")";
            cout << "\n";
            found = true;
        }
        cur = cur->next;
    }
    if (!found) cout << "  Not following anyone.\n";
    cout << "  ────────────────────────────────────\n";
}

void freeAll() {
    while (userHead)   { User*   t = userHead;   userHead   = userHead->next;   delete t; }
    while (postHead)   { Post*   t = postHead;   postHead   = postHead->next;   delete t; }
    while (followHead) { Follow* t = followHead; followHead = followHead->next; delete t; }
}

void printMenu() {
    cout << "\n  ╔══════════════════════════════════════╗\n";
    cout <<   "  ║   Social Media Profile Manager       ║\n";
    cout <<   "  ╠══════════════════════════════════════╣\n";
    cout <<   "  ║  USER MANAGEMENT                     ║\n";
    cout <<   "  ║   1. Add User                        ║\n";
    cout <<   "  ║   2. Update User                     ║\n";
    cout <<   "  ║   3. Delete User                     ║\n";
    cout <<   "  ║   4. Display All Users               ║\n";
    cout <<   "  ║   5. Search User by ID               ║\n";
    cout <<   "  ╠══════════════════════════════════════╣\n";
    cout <<   "  ║  POST MANAGEMENT                     ║\n";
    cout <<   "  ║   6. Add Post                        ║\n";
    cout <<   "  ║   7. View Posts by User              ║\n";
    cout <<   "  ║   8. View All Posts                  ║\n";
    cout <<   "  ╠══════════════════════════════════════╣\n";
    cout <<   "  ║  FOLLOW SYSTEM                       ║\n";
    cout <<   "  ║   9. Follow User                     ║\n";
    cout <<   "  ║  10. Unfollow User                   ║\n";
    cout <<   "  ║  11. View Following List             ║\n";
    cout <<   "  ╠══════════════════════════════════════╣\n";
    cout <<   "  ║  12. Save Data                       ║\n";
    cout <<   "  ║  13. Exit                            ║\n";
    cout <<   "  ╚══════════════════════════════════════╝\n";
    cout <<   "  Choice: ";
}

void printHackerBanner() {
    cout << R"(

███████╗ ██████╗  ██████╗██╗ █████╗ ██╗
██╔════╝██╔═══██╗██╔════╝██║██╔══██╗██║
███████╗██║   ██║██║     ██║███████║██║
╚════██║██║   ██║██║     ██║██╔══██║██║
███████║╚██████╔╝╚██████╗██║██║  ██║███████╗
╚══════╝ ╚═════╝  ╚═════╝╚═╝╚═╝  ╚═╝╚══════╝

                    .ed"""""""$$$$be.
                 -"           ^""**$$$e.
               ."                   '$$$c
              /                      "4$$b
             d  3                      $$$$
             $  *                   .$$$$$$
            .$  ^c           $$$$$e$$$$$$$$.
            d$L  4.         4$$$$$$$$$$$$$$b
            $$$$b ^ceeeee.  4$$ECL.F*$$$$$$$
            $$$$P d$$$$F $ $$$$$$$$$- $$$$$$
            3$$$F "$$$$b   $"$$$$$$$  $$$$*"
             $$P"  "$$b   .$ $$$$$...e$$
              *c    ..    $$ 3$$$$$$$$$
               %ce""    $$$  $$$$$$$$$
                *$e.    *** d$$$$$"
                 $$$      4J$$$$$
                $"'$=e....$*$$**
                $  *=%4.$ L L$
                $   "%*ebJLzb$e
                 %..      4$$$$$
                  $$$e   z$$$$$$
                   "*$c  "$$$$$P
                     ""*$$$$$"

══════════════════════════════════════════════════════════════
[ SYSTEM ]  SOCIAL MEDIA PROFILE MANAGER
[ STATUS ]  DATABASE LINKED
[ MODE   ]  ADMIN ACCESS
[ AUTHOR ]  Captain Pakistan
══════════════════════════════════════════════════════════════

)";
}

int main() {

    cout << "\033[1;32m";  			   
    printHackerBanner();
    cout << "\033[0m";           
  

    
    loadUsers();
    loadPosts();
    loadFollows();
    cout << "  [✓] Data loaded from files.\n";

    int choice;
    do {
        printMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case  1: addUser();       break;
            case  2: updateUser();    break;
            case  3: deleteUser();    break;
            case  4: displayUsers();  break;
            case  5: searchUserByID(); break;
            case  6: addPost();       break;
            case  7: viewUserPosts(); break;
            case  8: viewAllPosts();  break;
            case  9: followUser();    break;
            case 10: unfollowUser();  break;
            case 11: viewFollowing(); break;
            case 12: saveAll();       break;
            case 13:
                saveAll();
                cout << "  Goodbye!\n";
                break;
            default:
                cout << "  [!] Invalid choice. Try again.\n";
        }
    } while (choice != 13);

    freeAll();
    return 0;
}
