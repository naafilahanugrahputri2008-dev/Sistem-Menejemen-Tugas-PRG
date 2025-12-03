#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
using namespace std;

//struct tugas, terdiri dari nama, matkul, deadline, dan prioritas, serta status apakah sudah dikerjakan apa belum
struct Tugas {
    string namaTugas;     
    string jenisMatkul;    
    string deadline;      
    string prioritas;     
    string status;        
};


//buat array dari struct dengan jumlah maksimal index array 10
const int MAX_TUGAS = 50; 
Tugas daftarTugas[MAX_TUGAS];
int jumlahTugasSaatIni = 0; 

//fungsi tambahitem
void tambahTugas() {
    if (jumlahTugasSaatIni >= MAX_TUGAS) {
        cout << "\n Daftar tugas penuh, kerjakan duluuu! (" << MAX_TUGAS << ")\n";
        return;
    }

    cout << "\n--- TAMBAH TUGAS KULIAH BARU ---\n";

    Tugas& baru = daftarTugas[jumlahTugasSaatIni];

     cout << "1. Nama Tugas: ";
    getline(cin, baru.namaTugas);

    cout << "2. Jenis Mata Kuliah: ";
    getline(cin, baru.jenisMatkul);

    cout << "3. Deadline (YYYY-MM-DD): ";
    getline(cin, baru.deadline);
    
    cout << "4. Prioritas (Tinggi/Sedang/Rendah): ";
    getline(cin, baru.prioritas);
    
    baru.status = "Belum Selesai";

    jumlahTugasSaatIni++;
    cout << "\n Tugas (" << baru.namaTugas << ") berhasil ditambahkan!\n";
}

int getPrioritas(const string &p){
	if(p=="tinggi"||p=="Tinggi"){return 3;}
	if(p=="sedang"||p=="Sedang"){return 2;}
	return 1;
}
//sort based on priority
void bubble_sortPrioritas() {
	for (int i=0;i<jumlahTugasSaatIni-1;i++){
		for (int j=0;j<jumlahTugasSaatIni-i-1;j++){
			int p1=getPrioritas(daftarTugas[j].prioritas);
			int p2=getPrioritas(daftarTugas[j+1].prioritas);
			
			if(p1<p2){
				Tugas temp=daftarTugas[j];
				daftarTugas[j]=daftarTugas[j+1];
				daftarTugas[j+1]=temp;
			}
		}
	}
		
}
//sort based on deadline
void bubble_sortDeadline() {
    for (int i = 0; i < jumlahTugasSaatIni - 1; i++) {
        for (int j = 0; j < jumlahTugasSaatIni - i - 1; j++) {
            if (daftarTugas[j].deadline > daftarTugas[j+1].deadline) {
                Tugas temp = daftarTugas[j];
                daftarTugas[j] = daftarTugas[j+1];
                daftarTugas[j+1] = temp;
            }
        }
    }
    cout << "\nDiurutkan berdasarkan Deadline (Tercepat dahulu).\n";
}
void SearchTugas(){
	if (jumlahTugasSaatIni==0){
		cout << "Belum ada tugas! yeay";
		return;
	}
	string key;
	cout << "\nMasukkan mata kuliah yang dicari: ";
	getline(cin, key);
	
	bool ditemukan = false;
	for (int i =0; i < jumlahTugasSaatIni; i ++){
		if (daftarTugas[i].jenisMatkul == key){
			cout << "Tugas ditemukan\n";
			cout << "Mata kuliah : " << daftarTugas[i].jenisMatkul << endl;
			for (int j=0; j< jumlahTugasSaatIni-1; j++){
			cout << "Nama tugas : " << daftarTugas[i].namaTugas << endl;}
			ditemukan = true;
		}
	}
	if (!ditemukan){
	cout << "Tugas tidak ditemukan\n";
	}
}
int cariByNamaTugas(const string& namaCari) {
    for (int i = 0; i < jumlahTugasSaatIni; ++i) {
        // Asumsi Nama Tugas unik
        if (daftarTugas[i].namaTugas == namaCari) {
            return i;
        }
    }
    return -1; 
}
void ubahStatusTugas() {
    string namaEdit;
    cout << "\n--- TANDAI TUGAS SEBAGAI SELESAI ---\n";
    cout << "Masukkan Nama Tugas yang Telah Diselesaikan: ";
    getline(cin, namaEdit);

    int index = cariByNamaTugas(namaEdit);

    if (index == -1) {
        cout << "\n? Nama Tugas Tidak Ditemukan.\n";
        return;
    }

    Tugas& tugasToEdit = daftarTugas[index];
    
    if (tugasToEdit.status == "Selesai") {
        cout << "\nTugas \"" << namaEdit << "\" Sudah Berstatus Selesai.\n";
        return;
    }
    
    tugasToEdit.status = "Selesai";
    cout << "\n Tugas \"" << namaEdit << "\" Berhasil Diubah Statusnya Menjadi Selesai!\n";
}

void hapusTugas() {
    string namaHapus;
    cout << "\n--- HAPUS TUGAS ---\n";
    cout << "Masukkan Nama Tugas yang Akan Dihapus: ";
    getline(cin, namaHapus);

    int index = cariByNamaTugas(namaHapus);

    if (index == -1) {
        cout << "\n? Nama Tugas Tidak Ditemukan.\n";
        return;
    }

    for (int i = index; i < jumlahTugasSaatIni - 1; ++i) {
        daftarTugas[i] = daftarTugas[i + 1]; 
    }

    jumlahTugasSaatIni--; 

    cout << "\nTugas \"" << namaHapus << "\" Berhasil Dihapus dari Daftar Tugas.\n";
}

void tampilkanSemuaTugas() {
    if (jumlahTugasSaatIni == 0) {
        cout << "\n[!] Tidak ada tugas dalam daftar.\n";
        return;
    }
    int choiceSearch;
	cout<< "Tampilkan tugas berdasarkan \n 1. Prioritas\n 2. Deadline\n";
	cout<< "Tampilkan tugas berdasarkan : "; cin >> choiceSearch;
	
	if (choiceSearch==1){
	bubble_sortPrioritas();
    cout << "\n--- DAFTAR TUGAS KULIAH (" << jumlahTugasSaatIni << " Item) ---\n";
    
    // Header tabel disesuaikan dengan kolom baru
    cout << setfill('=') << setw(100) << "" << setfill(' ') << endl;
    cout << "| " << left << setw(4) << "No."
         << "| " << setw(25) << "Nama Tugas"
         << "| " << setw(20) << "Mata Kuliah"
         << "| " << setw(10) << "Deadline"
         << "| " << setw(10) << "Prioritas" 
         << "| " << setw(15) << "Status" << " |\n";
    cout << setfill('=') << setw(100) << "" << setfill(' ') << endl;

    // Tampilkan data
    for (int i = 0; i < jumlahTugasSaatIni; ++i) {
        const Tugas& tugas = daftarTugas[i];
        cout << "| " << left << setw(4) << (i + 1)
             << "| " << setw(25) << tugas.namaTugas
             << "| " << setw(20) << tugas.jenisMatkul
             << "| " << setw(10) << tugas.deadline
             << "| " << setw(10) << tugas.prioritas
             << "| " << setw(15) << tugas.status << " |\n";
    }
    cout << setfill('=') << setw(100) << "" << setfill(' ') << endl;}
    else if (choiceSearch==2){
    bubble_sortDeadline();
   	cout << "\n--- DAFTAR TUGAS KULIAH (" << jumlahTugasSaatIni << " Item) ---\n";
    
    // Header tabel disesuaikan dengan kolom baru
    cout << setfill('=') << setw(100) << "" << setfill(' ') << endl;
    cout << "| " << left << setw(4) << "No."
         << "| " << setw(25) << "Nama Tugas"
         << "| " << setw(20) << "Mata Kuliah"
         << "| " << setw(10) << "Deadline"
         << "| " << setw(10) << "Prioritas" 
         << "| " << setw(15) << "Status" << " |\n";
    cout << setfill('=') << setw(100) << "" << setfill(' ') << endl;

    // Tampilkan data
    for (int i = 0; i < jumlahTugasSaatIni; ++i) {
        const Tugas& tugas = daftarTugas[i];
        cout << "| " << left << setw(4) << (i + 1)
             << "| " << setw(25) << tugas.namaTugas
             << "| " << setw(20) << tugas.jenisMatkul
             << "| " << setw(10) << tugas.deadline
             << "| " << setw(10) << tugas.prioritas
             << "| " << setw(15) << tugas.status << " |\n";
    }
    cout << setfill('=') << setw(100) << "" << setfill(' ') << endl;}
	
	else{
		cout<< "Pilihan tidak valid!\n";
	}
}

int main (){
	//lobby
	int pilihan;
    do {
        cout << "\n\n=== MANAJEMEN TUGAS KULIAH ===\n";
        cout << "Total Tugas Aktif: " << jumlahTugasSaatIni << "/" << MAX_TUGAS << endl;
        cout << "1. Tambah Tugas Baru\n";
        cout << "2. Tampilkan Semua Tugas\n";
        cout << "3. Cari Tugas (Berdasarkan Mata Kuliah)\n";
        cout << "4. Tandai Tugas Selesai\n";
        cout << "5. Hapus Tugas\n";
        cout << "6. Keluar\n";
		cout<< "Pilihan: "; cin>> pilihan;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
        switch (pilihan) {
            case 1: tambahTugas(); break;
            case 2: tampilkanSemuaTugas();break;
            case 3: SearchTugas (); break;
            case 4: ubahStatusTugas(); break;
            case 5: hapusTugas(); break;
            case 6: cout << "\nSampai jumpa! Program Manajemen Tugas Kuliah dihentikan.\n"; break;
            default: cout << "\nPilihan tidak valid. Mohon pilih antara 1 hingga 5.\n"; break;
        }
    } while (pilihan != 6);
}
