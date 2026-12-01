#include <bits/stdc++.h>

using namespace std;

struct Tugas {
    string namaTugas;
    string mataKuliah;
    int sisaHari;
    int prioritas; 
    bool selesai;
};

const string NAMA_FILE = "data_tugas.txt";

string toLower(string str) {
    transform(str.begin(), str.end(), str.begin(), [](unsigned char c) {
        return tolower(c);
    });
    return str;
}

void loadData(vector<Tugas>& tugas) {
    ifstream file(NAMA_FILE);
    if (!file.is_open()) {
        return;
    }

    tugas.clear();
    string baris;
    while (getline(file, baris)) {
        if (baris.empty()) continue;

        stringstream ss(baris);
        string nama, matkul, hariStr, prioStr, statusStr;

        if (getline(ss, nama, '|') &&
            getline(ss, matkul, '|') &&
            getline(ss, hariStr, '|') &&
            getline(ss, prioStr, '|') &&
            getline(ss, statusStr, '|')) {
            
            Tugas t;
            t.namaTugas = nama;
            t.mataKuliah = matkul;
            t.sisaHari = stoi(hariStr);
            t.prioritas = stoi(prioStr);
            t.selesai = (statusStr == "1");
            tugas.push_back(t);
        }
    }
    file.close();
}

void saveData(const vector<Tugas>& tugas) {
    ofstream file(NAMA_FILE);
    if (!file.is_open()) {
        cout << "Gagal membuka file untuk menyimpan data.\n";
        return;
    }

    for (const auto& t : tugas) {
        file << t.namaTugas << "|"
             << t.mataKuliah << "|"
             << t.sisaHari << "|"
             << t.prioritas << "|"
             << (t.selesai ? "1" : "0") << "\n";
    }
    file.close();
    cout << "Data berhasil disimpan ke " << NAMA_FILE << ".\n";
}

void cekDeadline(const vector<Tugas>& tugas, size_t i, bool& adaDeadline) {
    if (i >= tugas.size()) {
        return;
    }
    
    if (!tugas[i].selesai && tugas[i].sisaHari <= 2) {
        cout << "- " << tugas[i].namaTugas 
             << " (" << tugas[i].mataKuliah << ") mendekati deadline! [Sisa: " 
             << tugas[i].sisaHari << " hari]\n";
        adaDeadline = true;
    }

    cekDeadline(tugas, i + 1, adaDeadline);
}

void tampilkanStatusDeadline(const vector<Tugas>& tugas) {
    cout << "\n============================================\n";
    cout << "STATUS DEADLINE (<= 2 HARI):\n";
    bool adaDeadline = false;
    cekDeadline(tugas, 0, adaDeadline);

    if (!adaDeadline) {
        cout << "Tidak ada tugas dalam waktu dekat\n";
    }
    cout << "============================================\n";
}

void tambahTugas(vector<Tugas>& tugas) {
    Tugas t;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n--- Tambah Tugas Baru ---\n";
    cout << "Nama Tugas              : ";
    getline(cin, t.namaTugas);

    cout << "Mata Kuliah             : ";
    getline(cin, t.mataKuliah);

    cout << "Sisa Hari               : ";
    while (!(cin >> t.sisaHari)) {
        cout << "Masukkan angka yang valid untuk Sisa Hari: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    do {
        cout << "Tingkat Prioritas (1-10): ";
        while (!(cin >> t.prioritas)) {
            cout << "Masukkan angka (1-10): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        if (t.prioritas < 1 || t.prioritas > 10) {
            cout << "Prioritas harus berada di antara 1 hingga 10!\n";
        }
    } while (t.prioritas < 1 || t.prioritas > 10);

    t.selesai = false;
    tugas.push_back(t);
    cout << "Tugas berhasil ditambahkan ke daftar.\n";
}

void selesaiAtauHapusTugas(vector<Tugas>& tugas) {
    if (tugas.empty()) {
        cout << "\nDaftar tugas masih kosong.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string keyword;
    cout << "\n--- Selesai / Hapus Tugas ---\n";
    cout << "Masukkan Kata Kunci (Nama Tugas / Mata Kuliah): ";
    getline(cin, keyword);

    string keyLower = toLower(keyword);
    vector<int> indeksDitemukan;

    for (size_t i = 0; i < tugas.size(); i++) {
        if (toLower(tugas[i].namaTugas).find(keyLower) != string::npos ||
            toLower(tugas[i].mataKuliah).find(keyLower) != string::npos) {
            indeksDitemukan.push_back(i);
        }
    }

    if (indeksDitemukan.empty()) {
        cout << "Tugas dengan kata kunci \"" << keyword << "\" tidak ditemukan.\n";
        return;
    }

    cout << "\nHasil Pencarian:\n";
    for (size_t i = 0; i < indeksDitemukan.size(); i++) {
        int idx = indeksDitemukan[i];
        cout << i + 1 << ". " << tugas[idx].namaTugas
             << " | Matkul: " << tugas[idx].mataKuliah
             << " | Sisa Hari: " << tugas[idx].sisaHari
             << " | Prioritas: " << tugas[idx].prioritas
             << " | Status: " << (tugas[idx].selesai ? "Selesai" : "Belum Selesai") << "\n";
    }

    char konfirmasi;
    cout << "\nApakah Anda ingin menghapus/menyelesaikan tugas? (y/n): ";
    cin >> konfirmasi;

    if (tolower(konfirmasi) == 'y') {
        int pilihNomor;
        cout << "Pilih nomor tugas dari hasil di atas (1-" << indeksDitemukan.size() << "): ";
        cin >> pilihNomor;

        if (pilihNomor < 1 || pilihNomor > static_cast<int>(indeksDitemukan.size())) {
            cout << "Nomor tidak valid.\n";
            return;
        }

        int targetIdx = indeksDitemukan[pilihNomor - 1];
        int aksi;
        cout << "Pilih aksi:\n1. Tandai Selesai (Ubah Status)\n2. Hapus Tugas Permanen\nPilihan: ";
        cin >> aksi;

        if (aksi == 1) {
            tugas[targetIdx].selesai = true;
            cout << "Status tugas berhasil diubah menjadi SELESAI.\n";
        } else if (aksi == 2) {
            tugas.erase(tugas.begin() + targetIdx);
            cout << "Tugas berhasil dihapus.\n";
        } else {
            cout << "Aksi dibatalkan.\n";
        }
    }
}

void kelompokPrioritas(vector<Tugas>& tugas) {
    if (tugas.empty()) {
        cout << "\nDaftar tugas masih kosong.\n";
        return;
    }

    sort(tugas.begin(), tugas.end(), [](const Tugas& a, const Tugas& b) {
        if (a.prioritas != b.prioritas) {
            return a.prioritas > b.prioritas;
        }
        return a.sisaHari < b.sisaHari;
    });

    vector<Tugas> q1, q2, q3, q4;

    for (size_t i = 0; i < tugas.size(); i++) {
        if (!tugas[i].selesai) {
            if (tugas[i].prioritas > 5 && tugas[i].sisaHari <= 3) {
                q1.push_back(tugas[i]);
            } else if (tugas[i].prioritas > 5 && tugas[i].sisaHari > 3) {
                q2.push_back(tugas[i]);
            } else if (tugas[i].prioritas <= 5 && tugas[i].sisaHari <= 3) {
                q3.push_back(tugas[i]); 
            } else {
                q4.push_back(tugas[i]); 
            }
        }
    }

    auto cetakKuadran = [](const string& judul, const vector<Tugas>& daftar) {
        cout << "\n[" << judul << "]\n";
        if (daftar.empty()) {
            cout << "  (Kosong)\n";
        } else {
            for (const auto& t : daftar) {
                cout << "  - " << t.namaTugas << " (" << t.mataKuliah 
                     << ") | Prioritas: " << t.prioritas 
                     << " | Sisa Hari: " << t.sisaHari << "\n";
            }
        }
    };

    cout << "\n=== PENGELOMPOKAN KUADRAN EISENHOWER ===";
    cetakKuadran("Kuadran 1: Penting dan Urgent", q1);
    cetakKuadran("Kuadran 2: Penting dan Tidak Urgent", q2);
    cetakKuadran("Kuadran 3: Tidak Penting dan Urgent", q3);
    cetakKuadran("Kuadran 4: Tidak Penting dan Tidak Urgent", q4);
}

void cariTugas(const vector<Tugas>& tugas) {
    if (tugas.empty()) {
        cout << "\nDaftar tugas masih kosong.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string keyword;
    cout << "\n--- Cari Tugas ---\n";
    cout << "Masukkan Kata Kunci (Nama Matkul atau Status 'selesai'/'belum'): ";
    getline(cin, keyword);

    string keyLower = toLower(keyword);
    bool ditemukan = false;

    cout << "\nHasil Pencarian:\n";
    for (size_t i = 0; i < tugas.size(); i++) {
        string statusText = tugas[i].selesai ? "selesai" : "belum selesai";

        if (toLower(tugas[i].mataKuliah).find(keyLower) != string::npos ||
            statusText.find(keyLower) != string::npos) {
            cout << "- " << tugas[i].namaTugas
                 << " | Matkul: " << tugas[i].mataKuliah
                 << " | Sisa Hari: " << tugas[i].sisaHari
                 << " | Prioritas: " << tugas[i].prioritas
                 << " | Status: " << (tugas[i].selesai ? "Selesai" : "Belum Selesai") << "\n";
            ditemukan = true;
        }
    }

    if (!ditemukan) {
        cout << "Tidak ada tugas yang sesuai dengan kata kunci tersebut.\n";
    }
}

int main() {
    vector<Tugas> tugas;
    
    loadData(tugas);

    int pilihan = 0;
    while (true) {
        tampilkanStatusDeadline(tugas);

        cout << "MENU UTAMA:\n";
        cout << "1. Tambah tugas\n";
        cout << "2. Selesai/Hapus Tugas\n";
        cout << "3. Kelompok prioritas\n";
        cout << "4. Cari tugas\n";
        cout << "5. Keluar\n";
        cout << "Pilihan Menu: ";

        if (!(cin >> pilihan)) {
            cout << "Input tidak valid. Masukkan angka 1-5.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (pilihan) {
            case 1:
                tambahTugas(tugas);
                break;
            case 2:
                selesaiAtauHapusTugas(tugas);
                break;
            case 3:
                kelompokPrioritas(tugas);
                break;
            case 4:
                cariTugas(tugas);
                break;
            case 5:
                saveData(tugas);
                cout << "Program selesai.\n";
                return 0;
            default:
                cout << "Pilihan tidak tersedia. Silakan pilih 1-5.\n";
        }
    }

    return 0;
}

