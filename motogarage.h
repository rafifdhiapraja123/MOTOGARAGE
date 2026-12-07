#ifndef MOTOGARAGE_H
#define MOTOGARAGE_H

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// ============================================================================
// 1. MATERI QUEUE (FIFO) - Antrean Pendaftaran Motor Masuk Bengkel
// ============================================================================
struct NodeQueue {
    string platNomor;
    string namaPelanggan;
    string tipeMotor;
    NodeQueue* next;
};

struct QueueAntrean {
    NodeQueue* head;
    NodeQueue* tail;
};

// ============================================================================
// 2. MATERI MULTIPLE LINKED LIST (1-to-N) - Master Pelanggan & Rincian Servis
// ============================================================================
struct NodeChildServis {
    string kodePaket;
    string namaModifikasi;
    int biaya;
    NodeChildServis* next;
};

struct NodeParentPelanggan {
    string platNomor;
    string namaPelanggan;
    string tipeMotor;
    string statusPengerjaan; // "Dikerjakan" atau "Selesai"
    NodeChildServis* firstChild;
    NodeParentPelanggan* next;
};

struct MLLBengkel {
    NodeParentPelanggan* firstParent;
};

// ============================================================================
// 3. MATERI BINARY SEARCH TREE (BST) - Katalog Paket Modifikasi (Urut Harga)
// ============================================================================
struct NodeBSTPaket {
    string kodePaket;
    string namaPaket;
    int harga; // Key utama pengurutan BST
    NodeBSTPaket* left;
    NodeBSTPaket* right;
};

// ============================================================================
// 4. MATERI STACK (LIFO) - Riwayat Nota Selesai (Untuk Cetak Ulang Cepat)
// ============================================================================
struct NodeStackNota {
    string platNomor;
    string namaPelanggan;
    int totalBayar;
    NodeStackNota* next;
};

struct StackRiwayat {
    NodeStackNota* top;
};

// ============================================================================
// PROTOTIPE FUNGSI UI & UTILITAS
// ============================================================================
void cetakHeader();
void cetakGaris(char karakter = '=', int panjang = 68);
void pauseScreen();
void clearInputBuffer();

// ============================================================================
// PROTOTIPE FUNGSI QUEUE
// ============================================================================
void initQueue(QueueAntrean& Q);
bool isQueueEmpty(const QueueAntrean& Q);
void enqueueMotor(QueueAntrean& Q, string plat, string nama, string motor);
NodeQueue* dequeueMotor(QueueAntrean& Q);
void tampilkanQueue(const QueueAntrean& Q);
int hitungQueue(const QueueAntrean& Q);

// ============================================================================
// PROTOTIPE FUNGSI MULTIPLE LINKED LIST (CRUD + SEARCH)
// ============================================================================
void initMLL(MLLBengkel& L);
NodeParentPelanggan* cariPelanggan(const MLLBengkel& L, string plat);
void tambahPelangganMLL(MLLBengkel& L, string plat, string nama, string motor);
bool tambahServisKePelanggan(MLLBengkel& L, string plat, string kode, string namaModif, int biaya);
bool hapusServisPelanggan(MLLBengkel& L, string plat, string kodePaket);
bool hapusPelangganMLL(MLLBengkel& L, string plat);
void tampilkanSemuaMLL(const MLLBengkel& L);
int hitungTotalBiayaPelanggan(NodeParentPelanggan* p);

// ============================================================================
// PROTOTIPE FUNGSI BINARY SEARCH TREE (CRUD + INORDER + SEARCH)
// ============================================================================
NodeBSTPaket* insertBST(NodeBSTPaket* root, string kode, string nama, int harga);
NodeBSTPaket* searchBSTByHarga(NodeBSTPaket* root, int harga);
NodeBSTPaket* searchBSTByKode(NodeBSTPaket* root, string kode);
NodeBSTPaket* deleteBST(NodeBSTPaket* root, int harga);
NodeBSTPaket* findMinBST(NodeBSTPaket* root);
NodeBSTPaket* findMaxBST(NodeBSTPaket* root);
void inorderBST(NodeBSTPaket* root);

// ============================================================================
// PROTOTIPE FUNGSI STACK (LIFO)
// ============================================================================
void initStack(StackRiwayat& S);
void pushNota(StackRiwayat& S, string plat, string nama, int total);
void popNota(StackRiwayat& S);
void peekNotaTerakhir(const StackRiwayat& S);
void tampilkanSemuaStack(const StackRiwayat& S);

// ============================================================================
// PROTOTIPE FUNGSI STATISTIKA (MIN, MAX, COUNTING, AVERAGE)
// ============================================================================
void tampilkanStatistikaLengkap(const QueueAntrean& Q, const MLLBengkel& L, NodeBSTPaket* rootBST, const StackRiwayat& S);

#endif