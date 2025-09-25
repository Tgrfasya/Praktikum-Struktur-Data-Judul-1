#include <iostream>
#include <string>

using namespace std;

struct node
{
    string data;
    node *prev;
    node *next;
};

node *start = NULL;
node *rear = NULL;
node *current_song = NULL;

void add_song();
void remove_song();
void display_playlist();
void next_song();
void prev_song();

int main()
{
    int choice;
    bool running = true;

    while (running)
    {
        cout << "\n--- MENU PLAYLIST ---" << endl;
        cout << "1. Tambah Lagu" << endl;
        cout << "2. Hapus Lagu" << endl;
        cout << "3. Lihat Playlist" << endl;
        cout << "4. Lagu Berikutnya (Next)" << endl;
        cout << "5. Lagu Sebelumnya (Previous)" << endl;
        cout << "6. Keluar" << endl;

        if (current_song != NULL)
        {
            cout << "\n>> Sedang Memutar: " << current_song->data << endl;
        }
        else
        {
            cout << "\n>> Playlist kosong." << endl;
        }

        cout << "Pilihan Anda: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            add_song();
            break;
        case 2:
            remove_song();
            break;
        case 3:
            display_playlist();
            break;
        case 4:
            next_song();
            break;
        case 5:
            prev_song();
            break;
        case 6:
            running = false;
            cout << "Terima kasih!" << endl;
            break;
        default:
            cout << "Pilihan tidak valid." << endl;
        }
    }
    return 0;
}

void add_song()
{
    string title;
    cout << "Masukkan Judul Lagu: ";
    cin.ignore();
    getline(cin, title);

    node *newNode = new node;
    newNode->data = title;
    newNode->next = NULL;
    newNode->prev = NULL;

    if (start == NULL)
    {
        start = rear = current_song = newNode;
    }
    else
    {
        rear->next = newNode;
        newNode->prev = rear;
        rear = newNode;
    }
    cout << "'" << title << "' berhasil ditambahkan ke playlist." << endl;
}

void remove_song()
{
    if (start == NULL)
    {
        cout << "Playlist sudah kosong." << endl;
        return;
    }

    string title;
    cout << "Masukkan Judul Lagu yang akan dihapus: ";
    cin.ignore();
    getline(cin, title);

    node *ptr = start;
    while (ptr != NULL && ptr->data != title)
    {
        ptr = ptr->next;
    }

    if (ptr == NULL)
    {
        cout << "Lagu tidak ditemukan di playlist." << endl;
        return;
    }
    
    if (ptr == current_song)
    {
        if (ptr->next != NULL)
        {
            current_song = ptr->next;
        }
        else
        {
            current_song = ptr->prev;
        }
    }

    if (ptr == start && ptr == rear)
    {
        start = rear = NULL;
        current_song = NULL;
    }
    else if (ptr == start)
    {
        start = start->next;
        start->prev = NULL;
    }
    else if (ptr == rear)
    {
        rear = rear->prev;
        rear->next = NULL;
    }
    else
    {
        ptr->prev->next = ptr->next;
        ptr->next->prev = ptr->prev;
    }

    delete ptr;
    cout << "'" << title << "' berhasil dihapus dari playlist." << endl;
}

void display_playlist()
{
    if (start == NULL)
    {
        cout << "Playlist kosong." << endl;
        return;
    }

    cout << "\n--- DAFTAR LAGU ---" << endl;
    node *ptr = start;
    int count = 1;
    while (ptr != NULL)
    {
        cout << count++ << ". "