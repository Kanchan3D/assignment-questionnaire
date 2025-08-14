// Question 9: Playlist Manager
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

class PlaylistManager {
private:
    Song* head;
    int size;

public:
    PlaylistManager() : head(nullptr), size(0) {}

    ~PlaylistManager() {
        while(head != nullptr) {
            Song* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // Add song at the end of playlist
    void addSong(const string& songName) {
        if(size >= 10000) {
            cout << "Error: Playlist is full" << endl;
            return;
        }

        Song* newSong = new Song(songName);
        
        if(head == nullptr) {
            head = newSong;
        } else {
            Song* current = head;
            while(current->next != nullptr) {
                current = current->next;
            }
            current->next = newSong;
        }
        size++;
        cout << "Added: " << songName << endl;
    }

    // Delete song by name
    bool deleteSong(const string& songName) {
        if(head == nullptr) {
            return false;
        }

        // If head node itself holds the song to be deleted
        if(head->name == songName) {
            Song* temp = head;
            head = head->next;
            delete temp;
            size--;
            return true;
        }

        // Search for the song to be deleted
        Song* current = head;
        while(current->next != nullptr) {
            if(current->next->name == songName) {
                Song* temp = current->next;
                current->next = temp->next;
                delete temp;
                size--;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    // Display all songs
    void displayPlaylist() {
        if(head == nullptr) {
            cout << "Playlist is empty" << endl;
            return;
        }

        cout << "\nCurrent Playlist:" << endl;
        cout << "----------------" << endl;
        int index = 1;
        Song* current = head;
        while(current != nullptr) {
            cout << index << ". " << current->name << endl;
            current = current->next;
            index++;
        }
    }

    // Get current playlist size
    int getSize() const {
        return size;
    }
};

int main() {
    PlaylistManager playlist;
    char choice;
    string songName;

    do {
        cout << "\nPlaylist Manager Menu:" << endl;
        cout << "1. Add song" << endl;
        cout << "2. Delete song" << endl;
        cout << "3. Display playlist" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();  // Clear input buffer

        switch(choice) {
            case '1':
                cout << "Enter song name: ";
                getline(cin, songName);
                if(songName.length() <= 50) {
                    playlist.addSong(songName);
                } else {
                    cout << "Error: Song name too long" << endl;
                }
                break;

            case '2':
                cout << "Enter song name to delete: ";
                getline(cin, songName);
                if(playlist.deleteSong(songName)) {
                    cout << "Deleted: " << songName << endl;
                } else {
                    cout << "Song not found" << endl;
                }
                break;

            case '3':
                playlist.displayPlaylist();
                break;

            case '4':
                cout << "Exiting..." << endl;
                break;

            default:
                cout << "Invalid choice" << endl;
        }
    } while(choice != '4');

    return 0;
}

/*
Approach explanation:
1. Implemented singly linked list for playlist management
2. Created separate Song class for better structure
3. Added proper memory management with destructor
4. Implemented all required operations: add, delete, display
5. Added input validation and size constraints
*/
