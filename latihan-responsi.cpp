#include <iostream>
#include <stdio.h>
#include <cstring>
using namespace std;

struct karyawanQueue {
    int nip;
    char nama[50];
    karyawanQueue *next;
};

struct Queue {
    Queue *front = nullptr;
    Queue *rear = nullptr;
};

struct karyawanPTB {
    int nip;
    char nama[50];
    char divisi[30];
    char status[10];
    karyawanPTB *left = nullptr;
    karyawanPTB *right = nullptr;
    Queue antrianKaryawan;
    
};


karyawanPTB *rootKaryawan = nullptr;

karyawanPTB *insertBST (karyawanPTB *root, int nip, const char *nama, const char *divisi);
karyawanPTB *cariBST(karyawanPTB *root, int nip);
void tambahKaryawan();

int main() {
    int pilihan;
    bool menu = false;

    while (!menu) {
        cout << "\n=========================================" << endl;
        cout << "   SISTEM MANAJEMEN KARYAWAN PT. SYUDUDU   " << endl;
        cout << "=========================================" << endl;
        cout << "1. Tambah Data Karyawan" << endl;
        cout << "2. Tampilkan Semua Karyawan" << endl;
        cout << "3. Catat Pengajuan Cuti" << endl;
        cout << "4. Catat Selesai Cuti" << endl;
        cout << "5. Hapus Data Karyawan" << endl;
        cout << "6. Undo Aksi Terakhir" << endl;
        cout << "7. Tampilkan Antrian Cuti" << endl;
        cout << "0. Keluar" << endl;
        cout << "--------------------------------=========" << endl;
        cout << "Pilih Menu: "; cin >> pilihan;
        cout << "--------------------------------=========" << endl;
    
        switch (pilihan)
        {
        case 1:
            tambahKaryawan();
            break;
        case 2:
            //tampilkanKaryawan();
            break;
        default:
            break;
        }
    }
    
}

karyawanPTB *insertBST(karyawanPTB *root, int nip, const char *nama, const char *divisi) {
    if (root == nullptr) {
        karyawanPTB *newNode = new karyawanPTB;
        newNode->nip = nip;
        strcpy(newNode->nama, nama);
        strcpy(newNode->divisi, divisi);
        strcpy(newNode->status, "Tidak Cuti");
        return newNode;
    }
    if (nip < root->nip) {
        root->left = insertBST(root->left, nip, nama, divisi);
    }
    else if (nip > root->nip) {
        root->right = insertBST(root->right, nip, nama, divisi);
    }
    return root;
}

karyawanPTB *cariBST(karyawanPTB *root, int nip) {
    if (root == nullptr || root->nip == nip) {
        return root;
    }
    
    if (nip < root->nip){
        return cariBST(root->left, nip);
    }
    return cariBST(root->right, nip);
}

void tambahKaryawan() {
    int nip;
    char nama[50], divisi[50];
    cout << "Masukkan NIP   : "; cin >> nip;
    cin.ignore();
    cout << "Masukkan Nama  : "; cin.getline(nama, 50);
    cout << "Masukkan Divisi: "; cin.getline(divisi, 50);

    if (cariBST(rootKaryawan, nip) != nullptr){
        cout << "[MESSAGE] NIP sudah terdaftar di sistem!" << endl;
        return;
    }
    else {
        rootKaryawan = insertBST(rootKaryawan, nip, nama, divisi);
        cout << "[MESSAGE] Data karyawan berhasil ditambahkan!" << endl;
    }
    
}
