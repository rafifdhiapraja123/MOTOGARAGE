#include "motogarage.h"

// ============================================================================
// UTILITAS TAMPILAN TERMINAL
// ============================================================================
void cetakGaris(char karakter, int panjang) {
    for (int i = 0; i < panjang; i++) cout << karakter;
    cout << endl;
}

void cetakHeader() {
    cetakGaris('=', 68);
    cout << "|         MOTOGARAGE - SISTEM ANTREAN & SERVIS MOTOR CUSTOM        |" << endl;
    cout << "|      Implementasi: Queue | MLL | Binary Search Tree | Stack      |" << endl;
    cetakGaris('=', 68);
}

void pauseScreen() {
    cout << "\nTekan [ENTER] untuk kembali ke menu utama...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ============================================================================
// IMPLEMENTASI 1: QUEUE (ANTREAN PELANGGAN - FIFO)
// ============================================================================
void initQueue(QueueAntrean& Q) {
    Q.head = nullptr;
    Q.tail = nullptr;
}

bool isQueueEmpty(const QueueAntrean& Q) {
    return Q.head == nullptr;
}

void enqueueMotor(QueueAntrean& Q, string plat, string nama, string motor) {
    NodeQueue* baru = new NodeQueue{plat, nama, motor, nullptr};
    if (isQueueEmpty(Q)) {
        Q.head = Q.tail = baru;
    } else {
        Q.tail->next = baru;
        Q.tail = baru;
    }
}

NodeQueue* dequeueMotor(QueueAntrean& Q) {
    if (isQueueEmpty(Q)) return nullptr;
    NodeQueue* temp = Q.head;
    Q.head = Q.head->next;
    if (Q.head == nullptr) Q.tail = nullptr;
    temp->next = nullptr;
    return temp;
}

void tampilkanQueue(const QueueAntrean& Q) {
    cetakGaris('-', 68);
    cout << "| NO | PLAT NOMOR  | NAMA PELANGGAN      | TIPE MOTOR CUSTOM       |" << endl;
    cetakGaris('-', 68);
    if (isQueueEmpty(Q)) {
        cout << "|              [ Antrean Bengkel Saat Ini Kosong ]                 |" << endl;
        cetakGaris('-', 68);
        return;
    }
    NodeQueue* curr = Q.head;
    int no = 1;
    while (curr != nullptr) {
        cout << "| " << left << setw(2) << no++ << " | "
             << setw(11) << curr->platNomor << " | "
             << setw(19) << curr->namaPelanggan << " | "
             << setw(23) << curr->tipeMotor << " |" << endl;
        curr = curr->next;
    }
    cetakGaris('-', 68);
}

int hitungQueue(const QueueAntrean& Q) {
    int count = 0;
    NodeQueue* curr = Q.head;
    while (curr != nullptr) {
        count++;
        curr = curr->next;
    }
    return count;
}

// ============================================================================
// IMPLEMENTASI 2: MULTIPLE LINKED LIST (MASTER PELANGGAN & RINCIAN SERVIS)
// ============================================================================
void initMLL(MLLBengkel& L) {
    L.firstParent = nullptr;
}

NodeParentPelanggan* cariPelanggan(const MLLBengkel& L, string plat) {
    NodeParentPelanggan* p = L.firstParent;
    while (p != nullptr) {
        if (p->platNomor == plat) return p;
        p = p->next;
    }
    return nullptr;
}

void tambahPelangganMLL(MLLBengkel& L, string plat, string nama, string motor) {
    if (cariPelanggan(L, plat) != nullptr) return; // Hindari duplikat plat
    NodeParentPelanggan* baru = new NodeParentPelanggan{
        plat, nama, motor, "Dikerjakan", nullptr, nullptr
    };
    if (L.firstParent == nullptr) {
        L.firstParent = baru;
    } else {
        NodeParentPelanggan* last = L.firstParent;
        while (last->next != nullptr) last = last->next;
        last->next = baru;
    }
}

bool tambahServisKePelanggan(MLLBengkel& L, string plat, string kode, string namaModif, int biaya) {
    NodeParentPelanggan* p = cariPelanggan(L, plat);
    if (p == nullptr) return false;
    
    NodeChildServis* cBaru = new NodeChildServis{kode, namaModif, biaya, nullptr};
    if (p->firstChild == nullptr) {
        p->firstChild = cBaru;
    } else {
        NodeChildServis* lastC = p->firstChild;
        while (lastC->next != nullptr) lastC = lastC->next;
        lastC->next = cBaru;
    }
    return true;
}

bool hapusServisPelanggan(MLLBengkel& L, string plat, string kodePaket) {
    NodeParentPelanggan* p = cariPelanggan(L, plat);
    if (p == nullptr || p->firstChild == nullptr) return false;

    NodeChildServis* curr = p->firstChild;
    NodeChildServis* prev = nullptr;

    while (curr != nullptr && curr->kodePaket != kodePaket) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) return false;

    if (prev == nullptr) p->firstChild = curr->next;
    else prev->next = curr->next;

    delete curr;
    return true;
}

bool hapusPelangganMLL(MLLBengkel& L, string plat) {
    NodeParentPelanggan* curr = L.firstParent;
    NodeParentPelanggan* prev = nullptr;

    while (curr != nullptr && curr->platNomor != plat) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == nullptr) return false;

    // Dealokasi seluruh child terlebih dahulu (mencegah memory leak)
    NodeChildServis* c = curr->firstChild;
    while (c != nullptr) {
        NodeChildServis* tempC = c;
        c = c->next;
        delete tempC;
    }

    if (prev == nullptr) L.firstParent = curr->next;
    else prev->next = curr->next;

    delete curr;
    return true;
}

int hitungTotalBiayaPelanggan(NodeParentPelanggan* p) {
    if (p == nullptr) return 0;
    int total = 0;
    NodeChildServis* c = p->firstChild;
    while (c != nullptr) {
        total += c->biaya;
        c = c->next;
    }
    return total;
}

void tampilkanSemuaMLL(const MLLBengkel& L) {
    cetakGaris('=', 68);
    cout << "           DATA MOTOR DALAM PENGERJAAN & RINCIAN MODIFIKASI         " << endl;
    cetakGaris('=', 68);
    if (L.firstParent == nullptr) {
        cout << "  [ Belum ada motor yang masuk ke bengkel pengerjaan ]" << endl;
        cetakGaris('=', 68);
        return;
    }

    NodeParentPelanggan* p = L.firstParent;
    while (p != nullptr) {
        cout << ">> PLAT: " << p->platNomor << " | PEMILIK: " << p->namaPelanggan 
             << " | KONSEP: " << p->tipeMotor << " [" << p->statusPengerjaan << "]" << endl;
        
        NodeChildServis* c = p->firstChild;
        if (c == nullptr) {
            cout << "   |-- (Belum ada item modifikasi ditambahkan)" << endl;
        } else {
            while (c != nullptr) {
                cout << "   |-- [" << c->kodePaket << "] " << left << setw(32) << c->namaModifikasi 
                     << " : Rp " << right << setw(10) << c->biaya << endl;
                c = c->next;
            }
        }
        cout << "   TOTAL ESTIMASI BIAYA : Rp " << hitungTotalBiayaPelanggan(p) << endl;
        cetakGaris('-', 68);
        p = p->next;
    }
}

// ============================================================================
// IMPLEMENTASI 3: BINARY SEARCH TREE (KATALOG PAKET - KEY: KODE PAKET UNIK)
// ============================================================================
NodeBSTPaket* insertBST(NodeBSTPaket* root, string kode, string nama, int harga) {
    if (root == nullptr) {
        return new NodeBSTPaket{kode, nama, harga, nullptr, nullptr};
    }
    if (kode < root->kodePaket) {
        root->left = insertBST(root->left, kode, nama, harga);
    } else if (kode > root->kodePaket) {
        root->right = insertBST(root->right, kode, nama, harga);
    }
    // Jika kode == root->kodePaket, tidak disisipkan (menjaga keunikan Primary Key)
    return root;
}

NodeBSTPaket* searchBSTByKode(NodeBSTPaket* root, string kode) {
    if (root == nullptr || root->kodePaket == kode) return root;
    if (kode < root->kodePaket) return searchBSTByKode(root->left, kode);
    return searchBSTByKode(root->right, kode);
}

NodeBSTPaket* findMinKodeBST(NodeBSTPaket* root) {
    if (root == nullptr) return nullptr;
    while (root->left != nullptr) root = root->left;
    return root;
}

NodeBSTPaket* deleteBSTByKode(NodeBSTPaket* root, string kode) {
    if (root == nullptr) return root;
    if (kode < root->kodePaket) {
        root->left = deleteBSTByKode(root->left, kode);
    } else if (kode > root->kodePaket) {
        root->right = deleteBSTByKode(root->right, kode);
    } else {
        if (root->left == nullptr) {
            NodeBSTPaket* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            NodeBSTPaket* temp = root->left;
            delete root;
            return temp;
        }
        NodeBSTPaket* temp = findMinKodeBST(root->right);
        root->kodePaket = temp->kodePaket;
        root->namaPaket = temp->namaPaket;
        root->harga = temp->harga;
        root->right = deleteBSTByKode(root->right, temp->kodePaket);
    }
    return root;
}

void cariMinMaxHargaBST(NodeBSTPaket* root, NodeBSTPaket*& minNode, NodeBSTPaket*& maxNode) {
    if (root == nullptr) return;
    if (minNode == nullptr || root->harga < minNode->harga) minNode = root;
    if (maxNode == nullptr || root->harga > maxNode->harga) maxNode = root;
    cariMinMaxHargaBST(root->left, minNode, maxNode);
    cariMinMaxHargaBST(root->right, minNode, maxNode);
}

void inorderBST(NodeBSTPaket* root) {
    if (root != nullptr) {
        inorderBST(root->left);
        cout << "| " << left << setw(8) << root->kodePaket << " | "
             << setw(35) << root->namaPaket << " | Rp "
             << right << setw(12) << root->harga << " |" << endl;
        inorderBST(root->right);
    }
}

// ============================================================================
// IMPLEMENTASI 4: STACK (LIFO - RIWAYAT NOTA TRANSAKSI SELESAI)
// ============================================================================
void initStack(StackRiwayat& S) {
    S.top = nullptr;
}

void pushNota(StackRiwayat& S, string plat, string nama, int total) {
    NodeStackNota* baru = new NodeStackNota{plat, nama, total, S.top};
    S.top = baru;
}

void popNota(StackRiwayat& S) {
    if (S.top == nullptr) return;
    NodeStackNota* temp = S.top;
    S.top = S.top->next;
    delete temp;
}

void peekNotaTerakhir(const StackRiwayat& S) {
    if (S.top == nullptr) {
        cout << "\n[!] Belum ada riwayat transaksi selesai yang tersimpan di Stack." << endl;
        return;
    }
    cetakGaris('*', 50);
    cout << "*        CETAK ULANG NOTA TERAKHIR (TOP)         *" << endl;
    cetakGaris('*', 50);
    cout << "  Plat Nomor     : " << S.top->platNomor << endl;
    cout << "  Nama Pelanggan : " << S.top->namaPelanggan << endl;
    cout << "  Total Dibayar  : Rp " << S.top->totalBayar << endl;
    cout << "  Status         : LUNAS (LIFO Top Record)" << endl;
    cetakGaris('*', 50);
}

void tampilkanSemuaStack(const StackRiwayat& S) {
    cetakGaris('-', 68);
    cout << "| POSISI   | PLAT NOMOR  | NAMA PELANGGAN      | TOTAL PEMBAYARAN  |" << endl;
    cetakGaris('-', 68);
    if (S.top == nullptr) {
        cout << "|               [ Riwayat Nota Selesai Masih Kosong ]              |" << endl;
        cetakGaris('-', 68);
        return;
    }
    NodeStackNota* curr = S.top;
    bool isTop = true;
    while (curr != nullptr) {
        cout << "| " << left << setw(8) << (isTop ? "TOP" : "History") << " | "
             << setw(11) << curr->platNomor << " | "
             << setw(19) << curr->namaPelanggan << " | Rp "
             << right << setw(14) << curr->totalBayar << " |" << endl;
        isTop = false;
        curr = curr->next;
    }
    cetakGaris('-', 68);
}

// ============================================================================
// IMPLEMENTASI STATISTIKA SISTEM (MIN, MAX, COUNTING, AVERAGE)
// ============================================================================
void tampilkanStatistikaLengkap(const QueueAntrean& Q, const MLLBengkel& L, NodeBSTPaket* rootBST, const StackRiwayat& S) {
    cetakGaris('=', 68);
    cout << "              LAPORAN STATISTIKA & ANALISIS BENGKEL                 " << endl;
    cetakGaris('=', 68);

    // 1. Counting Antrean & Bengkel Aktif
    int jmlAntre = hitungQueue(Q);
    int jmlDikerjakan = 0;
    NodeParentPelanggan* p = L.firstParent;
    while (p != nullptr) {
        jmlDikerjakan++;
        p = p->next;
    }

// 2. Min & Max Harga Paket dari BST
    NodeBSTPaket* minPaket = nullptr;
    NodeBSTPaket* maxPaket = nullptr;
    cariMinMaxHargaBST(rootBST, minPaket, maxPaket);

    // 3. Counting, Min, Max, Average Pendapatan dari Stack Nota Selesai
    int jmlSelesai = 0;
    long long totalPendapatan = 0;
    int minTransaksi = 0, maxTransaksi = 0;

    NodeStackNota* st = S.top;
    if (st != nullptr) {
        minTransaksi = maxTransaksi = st->totalBayar;
        while (st != nullptr) {
            jmlSelesai++;
            totalPendapatan += st->totalBayar;
            if (st->totalBayar < minTransaksi) minTransaksi = st->totalBayar;
            if (st->totalBayar > maxTransaksi) maxTransaksi = st->totalBayar;
            st = st->next;
        }
    }

    cout << "[A] STATISTIKA OPERASIONAL (COUNTING)" << endl;
    cout << "    - Motor Menunggu di Antrean (Queue) : " << jmlAntre << " unit" << endl;
    cout << "    - Motor Sedang Dikerjakan (MLL)     : " << jmlDikerjakan << " unit" << endl;
    cout << "    - Motor Selesai & Lunas (Stack)     : " << jmlSelesai << " unit" << endl;
    cetakGaris('-', 68);

    cout << "[B] STATISTIKA KATALOG PAKET MODIFIKASI (BST MIN/MAX)" << endl;
    if (minPaket && maxPaket) {
        cout << "    - Paket Termurah  : " << minPaket->namaPaket << " (Rp " << minPaket->harga << ")" << endl;
        cout << "    - Paket Termahal  : " << maxPaket->namaPaket << " (Rp " << maxPaket->harga << ")" << endl;
    } else {
        cout << "    - Katalog paket masih kosong." << endl;
    }
    cetakGaris('-', 68);

    cout << "[C] STATISTIKA PENDAPATAN SERVIS SELESAI (STACK)" << endl;
    if (jmlSelesai > 0) {
        double rataRata = (double)totalPendapatan / jmlSelesai;
        cout << "    - Total Pendapatan  : Rp " << totalPendapatan << endl;
        cout << "    - Transaksi Terendah: Rp " << minTransaksi << endl;
        cout << "    - Transaksi Tertinggi: Rp " << maxTransaksi << endl;
        cout << "    - Rata-rata Biaya   : Rp " << fixed << setprecision(2) << rataRata << endl;
    } else {
        cout << "    - Belum ada transaksi yang diselesaikan." << endl;
    }
    cetakGaris('=', 68);
}