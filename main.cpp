#include "motogarage.h"

int main() {
    QueueAntrean antrean;
    MLLBengkel bengkel;
    NodeBSTPaket* katalogBST = nullptr;
    StackRiwayat riwayatNota;

    initQueue(antrean);
    initMLL(bengkel);
    initStack(riwayatNota);

    // ========================================================================
    // DATA AWAL (DUMMY DATA) AGAR LANGSUNG SIAP DIDEMOKAN SAAT PRESENTASI
    // ========================================================================
    // 1. Isi Katalog Paket Modifikasi ke BST (Urut Otomatis berdasarkan Harga)
    katalogBST = insertBST(katalogBST, "PKT01", "Repaint Tangki & Body Custom", 1500000);
    katalogBST = insertBST(katalogBST, "PKT02", "Knalpot Full System Stainless", 850000);
    katalogBST = insertBST(katalogBST, "PKT03", "Custom Rangka Japstyle/Bobber", 3200000);
    katalogBST = insertBST(katalogBST, "PKT04", "Upgrade Kaki-Kaki & Velg Lebar", 2400000);
    katalogBST = insertBST(katalogBST, "PKT05", "Ganti Oli & Tune Up Mesin", 250000);

    // 2. Isi Antrean Awal (Queue)
    enqueueMotor(antrean, "R1234AB", "Dimas Pratama", "Yamaha Scorpio - Japstyle");
    enqueueMotor(antrean, "B9876XY", "Raka Wijaya", "Honda CB150 - Cafe Racer");

    // 3. Isi 1 Pelanggan yang sedang dikerjakan (MLL)
    tambahPelangganMLL(bengkel, "D4567ZZ", "Fajar Nugroho", "Kawasaki W175 - Bobber");
    tambahServisKePelanggan(bengkel, "D4567ZZ", "PKT02", "Knalpot Full System Stainless", 850000);
    tambahServisKePelanggan(bengkel, "D4567ZZ", "PKT05", "Ganti Oli & Tune Up Mesin", 250000);

    // 4. Isi 1 Riwayat Nota Selesai (Stack)
    pushNota(riwayatNota, "AD5511CC", "Bagas Saputra", 1750000);

    int pilihan;
    do {
        cetakHeader();
        cout << "  [1] KELOLA ANTREAN PELANGGAN (QUEUE - FIFO)" << endl;
        cout << "  [2] DATA PELANGGAN & RINCIAN SERVIS (MLL - CRUD & SEARCH)" << endl;
        cout << "  [3] KATALOG PAKET MODIFIKASI (BST - URUT HARGA & SEARCH)" << endl;
        cout << "  [4] RIWAYAT NOTA SELESAI & CETAK ULANG (STACK - LIFO)" << endl;
        cout << "  [5] LAPORAN STATISTIKA BENGKEL (MIN, MAX, COUNT, AVERAGE)" << endl;
        cout << "  [0] KELUAR PROGRAM" << endl;
        cetakGaris('-', 68);
        cout << "Pilih Menu Utama [0-5]: ";
        
        if (!(cin >> pilihan)) {
            clearInputBuffer();
            pilihan = -1;
            continue;
        }

        switch (pilihan) {
            case 1: { // MENU QUEUE
                int sub;
                cetakGaris('-', 68);
                cout << "MENU ANTREAN: [1] Tambah Antrean  [2] Panggil Masuk Bengkel (Dequeue)  [3] Lihat Antrean\nPilih: ";
                cin >> sub;
                if (sub == 1) {
                    string plat, nama, motor;
                    cout << "Masukkan Plat Nomor (tanpa spasi, cth: R4455AA): "; cin >> plat;
                    cin.ignore();
                    cout << "Masukkan Nama Pelanggan : "; getline(cin, nama);
                    cout << "Masukkan Konsep Motor   : "; getline(cin, motor);
                    enqueueMotor(antrean, plat, nama, motor);
                    cout << "\n[OK] Motor " << plat << " berhasil masuk ke antrean belakang!" << endl;
                } else if (sub == 2) {
                    NodeQueue* dipanggil = dequeueMotor(antrean);
                    if (dipanggil == nullptr) {
                        cout << "\n[!] Antrean kosong, tidak ada motor yang bisa dipanggil." << endl;
                    } else {
                        tambahPelangganMLL(bengkel, dipanggil->platNomor, dipanggil->namaPelanggan, dipanggil->tipeMotor);
                        cout << "\n[OK] Motor " << dipanggil->platNomor << " (" << dipanggil->namaPelanggan 
                             << ") dipanggil masuk ke area pengerjaan (MLL)!" << endl;
                        delete dipanggil;
                    }
                } else if (sub == 3) {
                    tampilkanQueue(antrean);
                }
                pauseScreen();
                break;
            }

            case 2: { // MENU MULTIPLE LINKED LIST
                int sub;
                cetakGaris('-', 68);
                cout << "MENU MLL: [1] Lihat Semua  [2] Tambah Item Modifikasi  [3] Cari Plat\n"
                     << "          [4] Hapus Item Modif  [5] Selesaikan Servis & Bayar\nPilih: ";
                cin >> sub;
                if (sub == 1) {
                    tampilkanSemuaMLL(bengkel);
                } else if (sub == 2) {
                    string plat, kode;
                    cout << "Masukkan Plat Nomor Motor : "; cin >> plat;
                    NodeParentPelanggan* p = cariPelanggan(bengkel, plat);
                    if (p == nullptr) {
                        cout << "[!] Plat nomor tidak ditemukan di area pengerjaan!" << endl;
                    } else {
                        cout << "Masukkan Kode Paket dari Katalog (cth: PKT01): "; cin >> kode;
                        NodeBSTPaket* pkt = searchBSTByKode(katalogBST, kode);
                        if (pkt != nullptr) {
                            tambahServisKePelanggan(bengkel, plat, pkt->kodePaket, pkt->namaPaket, pkt->harga);
                            cout << "[OK] Paket '" << pkt->namaPaket << "' ditambahkan ke motor " << plat << "!" << endl;
                        } else {
                            string namaCustom;
                            int hargaCustom;
                            cin.ignore();
                            cout << "Kode tidak ada di katalog. Input Custom Manual:\nNama Modifikasi : ";
                            getline(cin, namaCustom);
                            cout << "Biaya (Rp)      : "; cin >> hargaCustom;
                            tambahServisKePelanggan(bengkel, plat, kode, namaCustom, hargaCustom);
                            cout << "[OK] Modifikasi manual berhasil ditambahkan!" << endl;
                        }
                    }
                } else if (sub == 3) {
                    string plat;
                    cout << "Masukkan Plat Nomor yang dicari: "; cin >> plat;
                    NodeParentPelanggan* p = cariPelanggan(bengkel, plat);
                    if (p == nullptr) {
                        cout << "[!] Data motor tidak ditemukan." << endl;
                    } else {
                        cout << "\n[DITEMUKAN] Pemilik: " << p->namaPelanggan << " | Konsep: " << p->tipeMotor 
                             << " | Total Tagihan: Rp " << hitungTotalBiayaPelanggan(p) << endl;
                    }
                } else if (sub == 4) {
                    string plat, kode;
                    cout << "Masukkan Plat Nomor Motor : "; cin >> plat;
                    cout << "Masukkan Kode Paket dihapus: "; cin >> kode;
                    if (hapusServisPelanggan(bengkel, plat, kode)) {
                        cout << "[OK] Item modifikasi " << kode << " berhasil dihapus dari motor " << plat << "." << endl;
                    } else {
                        cout << "[!] Gagal menghapus. Cek kembali plat nomor atau kode paket." << endl;
                    }
                } else if (sub == 5) {
                    string plat;
                    cout << "Masukkan Plat Nomor yang selesai diservis: "; cin >> plat;
                    NodeParentPelanggan* p = cariPelanggan(bengkel, plat);
                    if (p == nullptr) {
                        cout << "[!] Plat nomor tidak ditemukan." << endl;
                    } else {
                        int total = hitungTotalBiayaPelanggan(p);
                        pushNota(riwayatNota, p->platNomor, p->namaPelanggan, total);
                        hapusPelangganMLL(bengkel, plat);
                        cout << "\n[LUNAS] Transaksi " << plat << " selesai! Total Bayar: Rp " << total << endl;
                        cout << "[INFO] Nota otomatis disimpan ke puncak tumpukan Stack (LIFO)." << endl;
                    }
                }
                pauseScreen();
                break;
            }

            case 3: { // MENU BINARY SEARCH TREE
                int sub;
                cetakGaris('-', 68);
                cout << "MENU BST: [1] Lihat Katalog (Urut Termurah)  [2] Tambah Paket Baru\n"
                     << "          [3] Cari Paket by Harga            [4] Hapus Paket by Harga\nPilih: ";
                cin >> sub;
                if (sub == 1) {
                    cetakGaris('-', 68);
                    cout << "| KODE     | NAMA PAKET MODIFIKASI               | HARGA PAKET     |" << endl;
                    cetakGaris('-', 68);
                    inorderBST(katalogBST);
                    cetakGaris('-', 68);
                } else if (sub == 2) {
                    string kode, nama;
                    int harga;
                    cout << "Kode Paket (cth: PKT06): "; cin >> kode;
                    cin.ignore();
                    cout << "Nama Paket Modifikasi  : "; getline(cin, nama);
                    cout << "Harga Paket (unik)     : "; cin >> harga;
                    katalogBST = insertBST(katalogBST, kode, nama, harga);
                    cout << "[OK] Paket baru berhasil dimasukkan ke Binary Search Tree!" << endl;
                } else if (sub == 3) {
                    int harga;
                    cout << "Masukkan nominal harga paket yang dicari: "; cin >> harga;
                    NodeBSTPaket* hasil = searchBSTByHarga(katalogBST, harga);
                    if (hasil != nullptr) {
                        cout << "[DITEMUKAN] [" << hasil->kodePaket << "] " << hasil->namaPaket 
                             << " - Rp " << hasil->harga << endl;
                    } else {
                        cout << "[!] Tidak ada paket dengan harga Rp " << harga << endl;
                    }
                } else if (sub == 4) {
                    int harga;
                    cout << "Masukkan nominal harga paket yang akan dihapus: "; cin >> harga;
                    katalogBST = deleteBST(katalogBST, harga);
                    cout << "[OK] Proses penghapusan node pada BST selesai." << endl;
                }
                pauseScreen();
                break;
            }

            case 4: { // MENU STACK
                int sub;
                cetakGaris('-', 68);
                cout << "MENU STACK: [1] Cetak Ulang Nota Terakhir (Top)  [2] Lihat Semua Riwayat  [3] Hapus Nota Teratas (Pop)\nPilih: ";
                cin >> sub;
                if (sub == 1) {
                    peekNotaTerakhir(riwayatNota);
                } else if (sub == 2) {
                    tampilkanSemuaStack(riwayatNota);
                } else if (sub == 3) {
                    popNota(riwayatNota);
                    cout << "[OK] Nota paling atas (terbaru) telah dikeluarkan dari Stack." << endl;
                }
                pauseScreen();
                break;
            }

            case 5: { // MENU STATISTIKA
                tampilkanStatistikaLengkap(antrean, bengkel, katalogBST, riwayatNota);
                pauseScreen();
                break;
            }

            case 0:
                cout << "\nTerima kasih telah menggunakan sistem MotoGarage!" << endl;
                break;

            default:
                cout << "\n[!] Pilihan tidak valid." << endl;
                pauseScreen();
        }
    } while (pilihan != 0);

    return 0;
}
