// Question 11: Reverse a Linked List
// Language: C++

#include <iostream>
#include <string>
using namespace std;

class Song {
public:
    string name;
    Song* next;

    Song(const string& songName) : name(songName), next(nullptr) {}
};

class PlaylistReverser {
private:
    Song* head;
    int size;

public:
    PlaylistReverser() : head(nullptr), size(0) {}

    ~PlaylistReverser() {
        while(head != nullptr) {
            Song* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // Add song to playlist
    void addSong(const string& songName) {
        if(size >= 100000) {
            cout << "Error: Playlist is full" << endl;
            return;
        }

        Song* newSong = new Song(songName);
        newSong->next = head;
        head = newSong;
        size++;
    }

    // Reverse playlist in-place
    void reversePlaylist() {
        Song* prev = nullptr;
        Song* current = head;
        Song* next = nullptr;

        while(current != nullptr) {
            // Store next
            next = current->next;

            // Reverse current node's pointer
            current->next = prev;

            // Move pointers one position ahead
            prev = current;
            current = next;
        }
        // Update head
        head = prev;
    }

    // Display playlist
    void displayPlaylist(const string& message = "Current Playlist:") {
        cout << "\n" << message << endl;
        cout << "----------------" << endl;
        
        if(head == nullptr) {
            cout << "Playlist is empty" << endl;
            return;
        }

        int index = 1;
        Song* current = head;
        while(current != nullptr) {
            cout << index << ". " << current->name << endl;
            current = current->next;
            index++;
        }
    }
};

int main() {
    PlaylistReverser playlist;
    int n;
    string songName;

    cout << "Enter number of songs (1-100000): ";
    cin >> n;
    cin.ignore();  // Clear input buffer

    if(n < 1 || n > 100000) {
        cout << "Invalid number of songs" << endl;
        return 1;
    }

    // Input songs
    cout << "\nEnter song names:" << endl;
    for(int i = 0; i < n; i++) {
        cout << "Song " << (i + 1) << ": ";
        getline(cin, songName);
        playlist.addSong(songName);
    }

    // Display original playlist
    playlist.displayPlaylist("Original Playlist:");

    // Reverse playlist
    playlist.reversePlaylist();

    // Display reversed playlist
    playlist.displayPlaylist("Reversed Playlist:");

    return 0;
}

/*
Approach explanation:
1. Implemented in-place reversal using three pointers
2. Achieved O(n) time complexity with O(1) extra space
3. Maintained proper linked list structure during reversal
4. Added input validation and size constraints
5. Used descriptive variable names for clarity
*/
