#include <iostream>
using namespace std;

const int SIZE = 10;

struct Karyawan {
    int id;
    string nama;
    Karyawan* next;
};

void initTable(Karyawan* table[]) {
    for (int i = 0; i < SIZE; i++) {
        table[i] = nullptr;
    }
}

int hashFunction(int id) {
    return (id % SIZE + SIZE) % SIZE;
}

void tambahKaryawan(Karyawan* table[], int id, string nama) {
    int index = hashFunction(id);
    Karyawan* cur = table[index];
    while (cur != nullptr) {
        if (cur->id == id) {
            cout << "ID " << id << " sudah ada! Data akan diupdate.\n";
            cur->nama = nama;
            return;
        }
        cur = cur->next;
    }
    Karyawan* baru = new Karyawan;
    baru->id = id;
    baru->nama = nama;
    baru->next = table[index];
    table[index] = baru;
    cout << "Karyawan berhasil ditambahkan!\n";
}

Karyawan* cariKaryawan(Karyawan* table[], int id) {
    int index = hashFunction(id);
    Karyawan* cur = table[index];
    while (cur != nullptr) {
        if (cur->id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

void hapusKaryawan(Karyawan* table[], int id) {
    int index = hashFunction(id);
    Karyawan* cur = table[index];
    Karyawan* prev = nullptr;
    while (cur != nullptr) {
        if (cur->id == id) {
            if (prev == nullptr) {
                table[index] = cur->next;
            } else {
                prev->next = cur->next;
            }
            delete cur;
            cout << "Karyawan dengan ID " << id << " berhasil dihapus!\n";
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    cout << "Karyawan dengan ID " << id << " tidak ditemukan!\n";
}

void tampilkanSemuaKaryawan(Karyawan* table[]) {
    cout << "\n=== DAFTAR SEMUA KARYAWAN ===\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "Bucket " << i << ": ";
        Karyawan* tmp = table[i];
        while (tmp != nullptr) {
            cout << "[ID:" << tmp->id << ", " << tmp->nama << "] -> ";
            tmp = tmp->next;
        }
        cout << "NULL\n";
    }
}

int main() {
    Karyawan* table[SIZE];
    initTable(table);
    int pilihan, id;
    string nama;
    
    do {
        cout << "\n=== SISTEM MANAJEMEN KARYAWAN ===\n";
        cout << "1. Tambah Karyawan\n";
        cout << "2. Cari Karyawan\n";
        cout << "3. Hapus Karyawan\n";
        cout << "4. Tampilkan Semua Karyawan\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;
        
        switch(pilihan) {
            case 1:
                cout << "ID Karyawan: ";
                cin >> id;
                cout << "Nama: ";
                cin.ignore();
                getline(cin, nama);
                tambahKaryawan(table, id, nama);
                break;
            case 2:
                cout << "Masukkan ID yang dicari: ";
                cin >> id;
                {
                    Karyawan* hasil = cariKaryawan(table, id);
                    if (hasil != nullptr) {
                        cout << "Ditemukan - ID: " << hasil->id 
                             << ", Nama: " << hasil->nama << endl;
                    } else {
                        cout << "Karyawan dengan ID " << id << " tidak ditemukan!\n";
                    }
                }
                break;
            case 3:
                cout << "Masukkan ID yang akan dihapus: ";
                cin >> id;
                hapusKaryawan(table, id);
                break;
            case 4:
                tampilkanSemuaKaryawan(table);
                break;
            case 0:
                cout << "Terima kasih!\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 0);
    return 0;
}
