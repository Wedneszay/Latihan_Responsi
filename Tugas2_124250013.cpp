#include <iostream>
#include <stdio.h>
#include <cstring>
#include <iomanip>
using namespace std;

struct karyawanQueue {
    int nip;
    char nama[50];
    karyawanQueue *next;
};

struct Queue {
    karyawanQueue *front = nullptr;
    karyawanQueue *rear = nullptr;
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

struct HistoryLog {
    char jenisAksi[15]; // "PENGAJUAN" atau "SELESAI"
    int nipKaryawan;
    bool masukAntrianGlobal; 
};

struct StackNode {
    HistoryLog log;
    StackNode* next;
};

struct Stack {
    StackNode* top = nullptr;
};


karyawanPTB *rootKaryawan = nullptr;
Queue antrianGlobalCuti;
Stack stackUndo;

karyawanPTB *insertBST(karyawanPTB *root, int nip, const char *nama, const char *divisi);
karyawanPTB *cariBST(karyawanPTB *root, int nip);
karyawanPTB* deleteBST(karyawanPTB* root, int nip, bool &found);
karyawanPTB* minValueNode(karyawanPTB* node);
void inOrderBST(karyawanPTB *root);
bool isEmptyQueue(Queue* q);
void enQueue(Queue* q, int nip, const char* nama);
void tampilkanAntrian(Queue* q);
karyawanQueue dequeue(Queue* q);
bool isEmptyStack(Stack* s);
void push(Stack* s, const char* jenis, int nip, bool antrian);
HistoryLog pop(Stack* s);
void tambahKaryawan();
void tampilKaryawan();
void pengajuanCuti();
void selesaiCuti();
void hapusKaryawan();
void undoAksi();
void tampilkanAntrianSistem();

int main() {
    int pilihan;
    bool menu = false;

    while (!menu) {
        system("cls");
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
            tampilKaryawan();
            break;
        case 3:
            pengajuanCuti();
            break;
        case 4:
            selesaiCuti();
            break;
        case 5:
            hapusKaryawan();
            break;
        case 6:
            undoAksi();
            break;
        case 7:
            tampilkanAntrianSistem();
            break;
        case 0:
            menu = true;
            break;
        default:
            break;
        }
    }
    
}

bool isEmptyQueue(Queue *antrian) {
    return antrian->front == nullptr;
}

void enQueue(Queue *antrian, int nip, const char* nama) {
    karyawanQueue *newNode = new karyawanQueue;
    newNode->nip = nip;
    strcpy(newNode->nama, nama); // Menyalin char array
    newNode->next = nullptr;

    if (isEmptyQueue(antrian)) {
        antrian->front = antrian->rear = newNode;
    }
    else {
        antrian->rear->next = newNode;
        antrian->rear = newNode;
    }
}

karyawanQueue deQueue(Queue *antrian) {
    if (isEmptyQueue(antrian)) {
        karyawanQueue emptyNode = {0, "", nullptr};
        return emptyNode;
    }
    karyawanQueue *temp = antrian->front;
    karyawanQueue dataTerdepan = *(antrian->front);
    
    antrian->front = antrian->front->next;
    if (antrian->front == nullptr) {
        antrian->rear = nullptr;
    }
    delete temp;
    return dataTerdepan;
}

void tampilkanAntrian(Queue *antrian) {
    if (isEmptyQueue(antrian)) {
        cout << "Antrian kosong" << endl; 
        return;
    }
    karyawanQueue *temp = antrian->front;
    while (temp != nullptr) {
        cout << "[" << temp->nama << "] menunggu giliran cuti" << endl; 
        temp = temp->next;
    }
}

bool isEmptyStack(Stack* s) {
    return s->top == nullptr;
}

void push(Stack* s, const char* jenis, int nip, bool antrian) {
    StackNode *newNode = new StackNode;
    strcpy(newNode->log.jenisAksi, jenis);
    newNode->log.nipKaryawan = nip;
    newNode->log.masukAntrianGlobal = antrian;
    newNode->next = s->top;
    s->top = newNode;
}

HistoryLog pop(Stack* s) {
    if (isEmptyStack(s)) {
        HistoryLog emptyLog = {"", 0, false};
        return emptyLog;
    }
    StackNode* temp = s->top;
    HistoryLog dataTop = s->top->log;
    s->top = s->top->next;
    delete temp;
    return dataTop;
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

karyawanPTB* minValueNode(karyawanPTB* node) {
    karyawanPTB* current = node;
    while (current && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

karyawanPTB* deleteBST(karyawanPTB* root, int nip, bool &found) {
    if (root == nullptr) return root;

    if (nip < root->nip) {
        root->left = deleteBST(root->left, nip, found);
    } else if (nip > root->nip) {
        root->right = deleteBST(root->right, nip, found);
    } else {
        found = true; 
        if (root->left == nullptr) {
            karyawanPTB* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            karyawanPTB* temp = root->left;
            delete root;
            return temp;
        }
        karyawanPTB* temp = minValueNode(root->right);
        root->nip = temp->nip;
        strcpy(root->nama, temp->nama);
        strcpy(root->divisi, temp->divisi);
        strcpy(root->status, temp->status);
        root->antrianKaryawan = temp->antrianKaryawan;
        root->right = deleteBST(root->right, temp->nip, found);
    }
    return root;
}

void inOrderBST(karyawanPTB *root) {
    if (root != nullptr) {
        inOrderBST(root->left);
        cout << left << setw(10) << root->nip 
             << setw(30) << root->nama 
             << setw(25) << root->divisi 
             << setw(15) << root->status << endl;
        inOrderBST(root->right);
    }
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
    system("pause");
}

void tampilKaryawan() {
    if (rootKaryawan == nullptr) {
        cout << "[MESSAGE] Data masih kosong!" << endl;
        system("pause");
        return;
    }
    cout << "----------------------------------------------------------------------------" << endl;
    cout << left << setw(10) << "NIP" << setw(30) << "Nama" << setw(25) << "Divisi" << setw(15) << "Status" << endl;
    cout << "----------------------------------------------------------------------------" << endl;
    inOrderBST(rootKaryawan);
    cout << "----------------------------------------------------------------------------" << endl;
    system("pause");
}

void pengajuanCuti() {
    int nip;
    cout << "Masukkan NIP Karyawan yang mengajukan cuti: "; cin >> nip;
    
    karyawanPTB *karyawan = cariBST(rootKaryawan, nip);
    if (karyawan == nullptr) {
        cout << "[MESSAGE] Karyawan tidak ditemukan!" << endl;
        system("pause");
        return;
    }

    // Menggunakan strcmp() untuk membandingkan char array
    if (strcmp(karyawan->status, "Tidak Cuti") == 0) { 
        strcpy(karyawan->status, "Cuti");
        push(&stackUndo, "PENGAJUAN", nip, false); 
        cout << "[MESSAGE] Pengajuan cuti berhasil" << endl; 
    } 
    else { 
        enQueue(&(karyawan->antrianKaryawan), nip, karyawan->nama);
        enQueue(&antrianGlobalCuti, nip, karyawan->nama); 
        push(&stackUndo, "PENGAJUAN", nip, true); 
        cout << "[MESSAGE] Karyawan sedang cuti, pengajuan masuk ke dalam antrian" << endl; 
    }
    system("pause");
}

void selesaiCuti() {
    int nip;
    cout << "Masukkan NIP Karyawan yang selesai cuti: "; cin >> nip;

    karyawanPTB *karyawan = cariBST(rootKaryawan, nip);
    if (karyawan == nullptr) {
        cout << "[MESSAGE] Karyawan tidak ditemukan!" << endl;
        return;
    }

    if (strcmp(karyawan->status, "Tidak Cuti") == 0) {
        cout << "[MESSAGE] Karyawan memang sedang tidak dalam masa cuti." << endl;
        system("pause");
        return;
    }

    cout << "Cuti berhasil diselesaikan" << endl;

    if (!isEmptyQueue(&(karyawan->antrianKaryawan))) {
        deQueue(&(karyawan->antrianKaryawan));
        
        // Memfilter antrian global gaya prosedural
        Queue tempQueue;
        bool skipped = false;
        while (!isEmptyQueue(&antrianGlobalCuti)) {
            karyawanQueue node = deQueue(&antrianGlobalCuti);
            if (node.nip == nip && !skipped) {
                skipped = true; 
            } else {
                enQueue(&tempQueue, node.nip, node.nama);
            }
        }
        antrianGlobalCuti = tempQueue;

        strcpy(karyawan->status, "Cuti");
        push(&stackUndo, "SELESAI", nip, true); 
        cout << "[MESSAGE] Pengajuan cuti berikutnya langsung diproses dari antrian" << endl;
    }
    else {
        strcpy(karyawan->status, "Tidak Cuti");
        push(&stackUndo, "SELESAI", nip, false); 
    }
    system("pause");
}

void hapusKaryawan() {
    int nip;
    cout << "Masukkan NIP Karyawan yang ingin dihapus: "; cin >> nip;
    
    bool found = false;
    rootKaryawan = deleteBST(rootKaryawan, nip, found);
    
    if (found) {
        cout << "Data karyawan berhasil dihapus" << endl;
    } else {
        cout << "Karyawan tidak ditemukan!" << endl;
    }
    system("pause");
}

void undoAksi() {
    if (isEmptyStack(&stackUndo)) {
        cout << "Tidak ada aksi untuk di-undo" << endl;
        return;
    }

    HistoryLog lastLog = pop(&stackUndo);
    karyawanPTB *karyawan = cariBST(rootKaryawan, lastLog.nipKaryawan);

    if (karyawan == nullptr && lastLog.nipKaryawan != 0) {
        cout << "Gagal Undo: Data karyawan terkait sudah dihapus dari sistem." << endl;
        return;
    }

    if (strcmp(lastLog.jenisAksi, "PENGAJUAN") == 0) {
        if (lastLog.masukAntrianGlobal) {
            Queue tempGlobal;
            while (!isEmptyQueue(&antrianGlobalCuti)) {
                karyawanQueue node = deQueue(&antrianGlobalCuti);
                if (node.nip == lastLog.nipKaryawan && isEmptyQueue(&antrianGlobalCuti)) {
                    // Skip entri terakhir milik karyawan ini
                } else {
                    enQueue(&tempGlobal, node.nip, node.nama);
                }
            }
            antrianGlobalCuti = tempGlobal;

            Queue tempPersonal;
            while (!isEmptyQueue(&(karyawan->antrianKaryawan))) {
                karyawanQueue node = deQueue(&(karyawan->antrianKaryawan));
                if (node.nip == lastLog.nipKaryawan && isEmptyQueue(&(karyawan->antrianKaryawan))) {
                    // Skip entri terakhir
                } else {
                    enQueue(&tempPersonal, node.nip, node.nama);
                }
            }
            karyawan->antrianKaryawan = tempPersonal;
        } else {
            strcpy(karyawan->status, "Tidak Cuti");
        }
        cout << "Undo: Status cuti karyawan dibatalkan" << endl;

    } else if (strcmp(lastLog.jenisAksi, "SELESAI") == 0) {
        if (lastLog.masukAntrianGlobal) {
            enQueue(&(karyawan->antrianKaryawan), karyawan->nip, karyawan->nama);
            enQueue(&antrianGlobalCuti, karyawan->nip, karyawan->nama);
            strcpy(karyawan->status, "Cuti");
        } else {
            strcpy(karyawan->status, "Cuti");
        }
        cout << "Undo: Status cuti karyawan dikembalikan menjadi cuti" << endl;
    }
    system("pause");
}

void tampilkanAntrianSistem() {
    cout << "--- Daftar Antrian Cuti Global ---" << endl;
    tampilkanAntrian(&antrianGlobalCuti);
    system("pause");
}