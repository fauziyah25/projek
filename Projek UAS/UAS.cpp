#include <iostream>
using namespace std;

// Struct untuk menyimpan data
struct Event {
    int id;
    char nama[100];
    char tanggal[50];
    char lokasi[100];
    int hargaTiket;
    int stokTiket;
    char kategori[50];
    Event* next;
};

struct ItemKeranjang {
    int eventId;
    char namaEvent[100];
    int jumlahTiket;
    int hargaSatuan;
    long long subtotal;
    ItemKeranjang* next;
};

struct Transaksi {
    int idTransaksi;
    char namaPembeli[100];
    char emailPembeli[100];
    char items[500];
    long long totalHarga;
    char tanggalBeli[50];
    Transaksi* next;
};

// Variabel global
Event* headEvent = nullptr;
ItemKeranjang* topKeranjang = nullptr;
Transaksi* headTransaksi = nullptr;
int nomorTransaksiTerakhir = 0;

// Fungsi helper
void copyString(char* dest, const char* src, int maxLen) {
    int i = 0;
    while (src[i] != '\0' && i < maxLen - 1) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void concatString(char* dest, const char* src, int maxLen) {
    int destLen = 0;
    while (dest[destLen] != '\0') destLen++;
    
    int i = 0;
    while (src[i] != '\0' && destLen + i < maxLen - 1) {
        dest[destLen + i] = src[i];
        i++;
    }
    dest[destLen + i] = '\0';
}

void intToString(long long num, char* str) {
    if (num == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }
    
    char temp[30];
    int i = 0;
    long long n = num;
    
    if (n < 0) n = -n;
    
    while (n > 0) {
        temp[i++] = (n % 10) + '0';
        n /= 10;
    }
    
    int j = 0;
    if (num < 0) str[j++] = '-';
    
    for (int k = i - 1; k >= 0; k--) {
        str[j++] = temp[k];
    }
    str[j] = '\0';
}

bool findSubstring(const char* str, const char* substr) {
    char strLower[100], substrLower[100];
    int i = 0;
    
    while (str[i] != '\0' && i < 99) {
        strLower[i] = (str[i] >= 'A' && str[i] <= 'Z') ? str[i] + 32 : str[i];
        i++;
    }
    strLower[i] = '\0';
    
    i = 0;
    while (substr[i] != '\0' && i < 99) {
        substrLower[i] = (substr[i] >= 'A' && substr[i] <= 'Z') ? substr[i] + 32 : substr[i];
        i++;
    }
    substrLower[i] = '\0';
    
    int lenStr = 0, lenSubstr = 0;
    while (strLower[lenStr] != '\0') lenStr++;
    while (substrLower[lenSubstr] != '\0') lenSubstr++;
    
    for (int i = 0; i <= lenStr - lenSubstr; i++) {
        int j;
        for (j = 0; j < lenSubstr; j++) {
            if (strLower[i + j] != substrLower[j]) break;
        }
        if (j == lenSubstr) return true;
    }
    return false;
}

void tampilkanRupiah(long long nominal) {
    if (nominal == 0) {
        cout << "0";
        return;
    }
    
    if (nominal < 0) {
        cout << "-";
        nominal = -nominal;
    }
    
    char buffer[30];
    int i = 0;
    long long temp = nominal;
    
    while (temp > 0) {
        buffer[i++] = (temp % 10) + '0';
        temp /= 10;
    }
    
    for (int j = i - 1; j >= 0; j--) {
        cout << buffer[j];
        if (j > 0 && j % 3 == 0) {
            cout << ".";
        }
    }
}

// Menambah event ke linked list
void tambahEvent(int id, const char* nama, const char* tanggal, const char* lokasi, 
                 int harga, int stok, const char* kategori) {
    Event* newEvent = new Event();
    newEvent->id = id;
    copyString(newEvent->nama, nama, 100);
    copyString(newEvent->tanggal, tanggal, 50);
    copyString(newEvent->lokasi, lokasi, 100);
    newEvent->hargaTiket = harga;
    newEvent->stokTiket = stok;
    copyString(newEvent->kategori, kategori, 50);
    newEvent->next = nullptr;

    if (headEvent == nullptr) {
        headEvent = newEvent;
    } else {
        Event* temp = headEvent;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newEvent;
    }
}

// Menampilkan semua event 
void tampilkanSemuaEvent() {
    if (headEvent == nullptr) {
        cout << "Tidak ada event tersedia.\n";
        return;
    }

    cout << "\n================================================================================\n";
    cout << "                        DAFTAR EVENT LOKET.COM                                  \n";
    cout << "================================================================================\n\n";

    Event* temp = headEvent;
    int no = 1;
    while (temp != nullptr) {
        cout << "--------------------------------------------------------------------------------\n";
        cout << no << ". " << temp->nama << "\n";
        cout << "--------------------------------------------------------------------------------\n";
        cout << "ID Event    : " << temp->id << "\n";
        cout << "Tanggal     : " << temp->tanggal << "\n";
        cout << "Lokasi      : " << temp->lokasi << "\n";
        cout << "Kategori    : " << temp->kategori << "\n";
        cout << "Harga Tiket : Rp ";
        tampilkanRupiah(temp->hargaTiket);
        cout << "\n";
        cout << "Stok Tiket  : " << temp->stokTiket << " tiket\n";
        cout << "--------------------------------------------------------------------------------\n\n";
        
        temp = temp->next;
        no++;
    }
}

// Mencari event berdasarkan ID (Linear Search)
int cariEventById(int id) {
    Event* temp = headEvent;
    int index = 0;
    while (temp != nullptr) {
        if (temp->id == id) {
            return index;
        }
        temp = temp->next;
        index++;
    }
    return -1;
}

// Mengambil event berdasarkan index
Event* getEventByIndex(int index) {
    Event* temp = headEvent;
    int count = 0;
    while (temp != nullptr) {
        if (count == index) {
            return temp;
        }
        temp = temp->next;
        count++;
    }
    return nullptr;
}

// Mencari event berdasarkan nama (Linear Search)
void cariEventByNama(const char* keyword) {
    Event* temp = headEvent;
    bool found = false;
    int no = 1;

    cout << "\n================================================================================\n";
    cout << "                        HASIL PENCARIAN EVENT                                   \n";
    cout << "================================================================================\n\n";

    while (temp != nullptr) {
        if (findSubstring(temp->nama, keyword)) {
            found = true;
            cout << "--------------------------------------------------------------------------------\n";
            cout << no << ". " << temp->nama << "\n";
            cout << "--------------------------------------------------------------------------------\n";
            cout << "ID Event    : " << temp->id << "\n";
            cout << "Tanggal     : " << temp->tanggal << "\n";
            cout << "Lokasi      : " << temp->lokasi << "\n";
            cout << "Kategori    : " << temp->kategori << "\n";
            cout << "Harga Tiket : Rp ";
            tampilkanRupiah(temp->hargaTiket);
            cout << "\n";
            cout << "Stok Tiket  : " << temp->stokTiket << " tiket\n";
            cout << "--------------------------------------------------------------------------------\n\n";
            no++;
        }
        temp = temp->next;
    }

    if (!found) {
        cout << "Event dengan keyword '" << keyword << "' tidak ditemukan.\n";
    }
}

// Menambah item ke keranjang (Stack Push)
void pushKeranjang(int eventId, const char* namaEvent, int jumlah, int harga) {
    // Update stok
    int index = cariEventById(eventId);
    if (index != -1) {
        Event* event = getEventByIndex(index);
        if (event != nullptr) {
            event->stokTiket -= jumlah;
        }
    }
    
    ItemKeranjang* newItem = new ItemKeranjang();
    newItem->eventId = eventId;
    copyString(newItem->namaEvent, namaEvent, 100);
    newItem->jumlahTiket = jumlah;
    newItem->hargaSatuan = harga;
    newItem->subtotal = (long long)jumlah * (long long)harga;
    newItem->next = topKeranjang;
    
    topKeranjang = newItem;
    
    cout << "\n[OK] Berhasil menambahkan ke keranjang!\n";
}

// Menghapus item terakhir dari keranjang (Stack Pop)
void popKeranjang() {
    if (topKeranjang == nullptr) {
        cout << "\nKeranjang kosong!\n";
        return;
    }
    
    ItemKeranjang* temp = topKeranjang;
    
    // Kembalikan stok
    int index = cariEventById(temp->eventId);
    if (index != -1) {
        Event* event = getEventByIndex(index);
        if (event != nullptr) {
            event->stokTiket += temp->jumlahTiket;
        }
    }
    
    cout << "\n[OK] Item '" << temp->namaEvent << "' dihapus dari keranjang.\n";
    cout << "    Stok tiket dikembalikan: " << temp->jumlahTiket << " tiket\n";
    
    topKeranjang = topKeranjang->next;
    delete temp;
}

// Menampilkan isi keranjang
void tampilkanKeranjang() {
    if (topKeranjang == nullptr) {
        cout << "\nKeranjang belanja kosong.\n";
        return;
    }

    cout << "\n================================================================================\n";
    cout << "                        KERANJANG BELANJA                                       \n";
    cout << "================================================================================\n\n";

    ItemKeranjang* temp = topKeranjang;
    int no = 1;
    long long totalBelanja = 0;
    
    while (temp != nullptr) {
        cout << no << ". " << temp->namaEvent << "\n";
        cout << "   Jumlah    : " << temp->jumlahTiket << " tiket\n";
        cout << "   Harga     : Rp ";
        tampilkanRupiah(temp->hargaSatuan);
        cout << " x " << temp->jumlahTiket << "\n";
        cout << "   Subtotal  : Rp ";
        tampilkanRupiah(temp->subtotal);
        cout << "\n\n";
        
        totalBelanja += temp->subtotal;
        temp = temp->next;
        no++;
    }
    
    cout << "--------------------------------------------------------------------------------\n";
    cout << "TOTAL BELANJA : Rp ";
    tampilkanRupiah(totalBelanja);
    cout << "\n";
    cout << "================================================================================\n";
}

// Menghitung total belanja di keranjang
long long hitungTotalKeranjang() {
    long long total = 0;
    ItemKeranjang* temp = topKeranjang;
    while (temp != nullptr) {
        total += temp->subtotal;
        temp = temp->next;
    }
    return total;
}

// Mengecek apakah keranjang kosong
bool isKeranjangKosong() {
    return topKeranjang == nullptr;
}

// Menambah transaksi ke riwayat (Linked List)
void tambahTransaksi(const char* nama, const char* email, const char* items, long long total) {
    Transaksi* newTransaksi = new Transaksi();
    newTransaksi->idTransaksi = ++nomorTransaksiTerakhir;
    copyString(newTransaksi->namaPembeli, nama, 100);
    copyString(newTransaksi->emailPembeli, email, 100);
    copyString(newTransaksi->items, items, 500);
    newTransaksi->totalHarga = total;
    copyString(newTransaksi->tanggalBeli, "29 Mei 2026", 50);
    newTransaksi->next = nullptr;

    if (headTransaksi == nullptr) {
        headTransaksi = newTransaksi;
    } else {
        Transaksi* temp = headTransaksi;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newTransaksi;
    }
}

// Menampilkan riwayat pembelian (Linked List)
void tampilkanRiwayat() {
    if (headTransaksi == nullptr) {
        cout << "\nBelum ada riwayat pembelian.\n";
        return;
    }

    cout << "\n================================================================================\n";
    cout << "                        RIWAYAT PEMBELIAN                                       \n";
    cout << "================================================================================\n\n";

    Transaksi* temp = headTransaksi;
    while (temp != nullptr) {
        cout << "--------------------------------------------------------------------------------\n";
        cout << "ID Transaksi : #" << temp->idTransaksi << "\n";
        cout << "Tanggal      : " << temp->tanggalBeli << "\n";
        cout << "Nama Pembeli : " << temp->namaPembeli << "\n";
        cout << "Email        : " << temp->emailPembeli << "\n";
        cout << "Items        :\n" << temp->items;
        cout << "Total Bayar  : Rp ";
        tampilkanRupiah(temp->totalHarga);
        cout << "\n";
        cout << "--------------------------------------------------------------------------------\n\n";
        
        temp = temp->next;
    }
}

// Proses checkout dan pembayaran
void checkout() {
    if (isKeranjangKosong()) {
        cout << "\nKeranjang kosong! Tambahkan event terlebih dahulu.\n";
        return;
    }
    
    tampilkanKeranjang();
    
    char namaPembeli[100], emailPembeli[100];
    cout << "\n=== DATA PEMBELI ===\n";
    cout << "Nama Lengkap : ";
    cin.getline(namaPembeli, 100);
    cout << "Email        : ";
    cin.getline(emailPembeli, 100);
    
    char konfirmasi;
    cout << "\nLanjutkan pembayaran? (y/n): ";
    cin >> konfirmasi;
    cin.ignore();
    
    if (konfirmasi == 'y' || konfirmasi == 'Y') {
        char itemsStr[500] = "";
        ItemKeranjang* temp = topKeranjang;
        int no = 1;
        
        while (temp != nullptr) {
            char line[200];
            char numStr[20];
            
            copyString(line, "   ", 200);
            intToString(no, numStr);
            concatString(line, numStr, 200);
            concatString(line, ". ", 200);
            concatString(line, temp->namaEvent, 200);
            concatString(line, " (", 200);
            intToString(temp->jumlahTiket, numStr);
            concatString(line, numStr, 200);
            concatString(line, " tiket)\n", 200);
            
            concatString(itemsStr, line, 500);
            
            temp = temp->next;
            no++;
        }
        
        long long total = hitungTotalKeranjang();
        tambahTransaksi(namaPembeli, emailPembeli, itemsStr, total);
        
        // Kosongkan keranjang
        while (topKeranjang != nullptr) {
            ItemKeranjang* temp = topKeranjang;
            topKeranjang = topKeranjang->next;
            delete temp;
        }
        
        cout << "\n================================================================================\n";
        cout << "                        PEMBAYARAN BERHASIL!                                    \n";
        cout << "================================================================================\n\n";
        cout << "  Terima kasih, " << namaPembeli << "!\n";
        cout << "  E-ticket telah dikirim ke: " << emailPembeli << "\n";
        cout << "  ID Transaksi: #" << nomorTransaksiTerakhir << "\n\n";
        cout << "  Silakan cek email Anda untuk detail tiket.\n";
        cout << "  Sampai jumpa di event!\n\n";
    } else {
        cout << "\nPembayaran dibatalkan.\n";
        
        // Kembalikan stok
        ItemKeranjang* temp = topKeranjang;
        while (temp != nullptr) {
            int index = cariEventById(temp->eventId);
            if (index != -1) {
                Event* event = getEventByIndex(index);
                if (event != nullptr) {
                    event->stokTiket += temp->jumlahTiket;
                }
            }
            temp = temp->next;
        }
        cout << "Stok tiket dikembalikan ke sistem.\n";
    }
}

// Menampilkan header program
void tampilkanHeader() {
    cout << "\n";
    cout << "================================================================================\n";
    cout << "                                                                                \n";
    cout << "                    SISTEM TICKETING KONSER/EVENT                               \n";
    cout << "                           LOKET.COM                                            \n";
    cout << "                                                                                \n";
    cout << "================================================================================\n";
}

// Menampilkan menu utama
void tampilkanMenu() {
    cout << "\n";
    cout << "--------------------------------------------------------------------------------\n";
    cout << "                              MENU UTAMA                                        \n";
    cout << "--------------------------------------------------------------------------------\n";
    cout << "  1. Lihat Daftar Event                                                         \n";
    cout << "  2. Cari Event (Berdasarkan Nama)                                              \n";
    cout << "  3. Tambah Event ke Keranjang                                                  \n";
    cout << "  4. Lihat Keranjang Belanja                                                    \n";
    cout << "  5. Hapus Item Terakhir dari Keranjang                                         \n";
    cout << "  6. Checkout & Bayar                                                           \n";
    cout << "  7. Lihat Riwayat Pembelian                                                    \n";
    cout << "  0. Keluar                                                                     \n";
    cout << "--------------------------------------------------------------------------------\n";
    cout << "Pilih menu: ";
}

// Inisialisasi data dummy event
void initDataDummy() {
    tambahEvent(1, "Prambanan Jazz Festival 2026", "15 Juli 2026", "Candi Prambanan, Yogyakarta", 750000, 5000, "Music Festival");
    tambahEvent(2, "EXO PLANET #6 - EXhOrizon", "22 Agustus 2026", "Gelora Bung Karno, Jakarta", 1500000, 3000, "K-Pop Concert");
    tambahEvent(3, "NCT JNJM Fanmeeting Tour DUALITY", "10 September 2026", "ICE BSD, Tangerang", 1200000, 2500, "K-Pop Fanmeeting");
    tambahEvent(4, "The Weeknd AFTER HOURS TIL DAWN World Tour", "5 Oktober 2026", "GBK Stadium, Jakarta", 2000000, 4000, "International Concert");
    tambahEvent(5, "LALALA Festival 2026", "20 November 2026", "Pantai Carnaval, Bali", 850000, 6000, "Music Festival");
    tambahEvent(6, "Comic Frontier 20 (Comifuro 20)", "12 Desember 2026", "JCC Senayan, Jakarta", 50000, 10000, "Comic Convention");
    tambahEvent(7, "The Neighbourhood THE WOURLD Tour", "18 Januari 2027", "Tennis Indoor Senayan, Jakarta", 1100000, 2000, "International Concert");
    tambahEvent(8, "JKT48 Request Hour 2026", "25 Februari 2027", "Theater JKT48, Jakarta", 300000, 1500, "Idol Concert");
    tambahEvent(9, "LANY: soft world tour", "8 Maret 2027", "The Kasablanka Hall, Jakarta", 950000, 2200, "International Concert");
    tambahEvent(10, "Allobank Festival 2026", "15 April 2027", "Istora Senayan, Jakarta", 650000, 5500, "Music Festival");
}

int main() {
    initDataDummy();
    int pilihan;
    bool running = true;

    tampilkanHeader();
    cout << "\nSelamat datang di Sistem Ticketing Loket.com!\n";
    cout << "Belanja tiket event favoritmu dengan mudah!\n";

    while (running) {
        tampilkanMenu();
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            tampilkanSemuaEvent();
        }
        else if (pilihan == 2) {
            char keyword[100];
            cout << "\nMasukkan kata kunci pencarian: ";
            cin.getline(keyword, 100);
            cariEventByNama(keyword);
        }
        else if (pilihan == 3) {
            int eventId, jumlahTiket;

            cout << "\n=== DAFTAR EVENT TERSEDIA ===\n";
            Event* temp = headEvent;
            while (temp != nullptr) {
                cout << "ID " << temp->id << " - " << temp->nama;
                cout << " (Rp ";
                tampilkanRupiah(temp->hargaTiket);
                cout << ")\n";
                temp = temp->next;
            }
            cout << "=============================\n\n";

            cout << "Masukkan ID Event: ";
            cin >> eventId;
            cin.ignore();

            int index = cariEventById(eventId);
            if (index == -1) {
                cout << "\n[X] Event tidak ditemukan!\n";
            } else {
                Event* event = getEventByIndex(index);
                if (event != nullptr) {
                    cout << "\n=== DETAIL EVENT ===\n";
                    cout << "Event       : " << event->nama << "\n";
                    cout << "Tanggal     : " << event->tanggal << "\n";
                    cout << "Lokasi      : " << event->lokasi << "\n";
                    cout << "Harga Tiket : Rp ";
                    tampilkanRupiah(event->hargaTiket);
                    cout << "\n";
                    cout << "Stok        : " << event->stokTiket << " tiket tersedia\n";
                    cout << "====================\n\n";

                    cout << "Masukkan jumlah tiket: ";
                    cin >> jumlahTiket;
                    cin.ignore();

                    if (jumlahTiket <= 0) {
                        cout << "\n[X] Jumlah tiket tidak valid!\n";
                    } else if (event->stokTiket < jumlahTiket) {
                        cout << "\n[X] Stok tiket tidak mencukupi!\n";
                    } else {
                        pushKeranjang(eventId, event->nama, jumlahTiket, event->hargaTiket);
                        cout << "    " << jumlahTiket << " tiket untuk '" << event->nama << "' ditambahkan!\n";
                    }
                }
            }
        }
        else if (pilihan == 4) {
            tampilkanKeranjang();
        }
        else if (pilihan == 5) {
            popKeranjang();
        }
        else if (pilihan == 6) {
            checkout();
        }
        else if (pilihan == 7) {
            tampilkanRiwayat();
        }
        else if (pilihan == 0) {
            cout << "\n================================================================================\n";
            cout << "              Terima kasih telah menggunakan Loket.com!                        \n";
            cout << "              Sampai jumpa di event berikutnya!                                \n";
            cout << "================================================================================\n\n";
            running = false;
        }
        else {
            cout << "\n[X] Pilihan tidak valid!\n";
        }

        if (running) {
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.get();
        }
    }

    // Cleanup biar ga berat
    while (headEvent != nullptr) {
        Event* temp = headEvent;
        headEvent = headEvent->next;
        delete temp;
    }
    
    while (topKeranjang != nullptr) {
        ItemKeranjang* temp = topKeranjang;
        topKeranjang = topKeranjang->next;
        delete temp;
    }
    
    while (headTransaksi != nullptr) {
        Transaksi* temp = headTransaksi;
        headTransaksi = headTransaksi->next;
        delete temp;
    }

    return 0;
} 