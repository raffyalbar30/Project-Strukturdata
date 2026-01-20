#include <iostream>
#include <string>
#include <limits>
using namespace std;
#define MAX 30

// array of object
struct Pasien {
    string nama;
    string penyakit;
    string status;
};

// struktur queue
Pasien queue[MAX];
int front = 0;
int back = -1;

// struktur stack
struct Stack {
    Pasien data[MAX];
    int top = -1;
};

Stack s;

// variable 
int ubahpasien;
string namapasienubah;
int hapuspasien;
string hapusnamapasien;


// Fungsi ubah pasien + cari pasien 
void ubahStatus(string namaCari) {
    string statusBaru;

    // CARI DI STACK (DARURAT)
    for (int i = 0; i <= s.top; i++) {
        if (s.data[i].nama == namaCari) {
            cout << "Masukkan status baru (proses/selesai): \n" << endl;
            cin >> statusBaru;
            s.data[i].status = statusBaru;
            cout << "Status pasien " << namaCari << " diubah menjadi " << statusBaru <<"\n"<< endl;
            return;
        }
    }

    // CARI DI QUEUE (BIASA)
    for (int i = front; i <= back; i++) {
        if (queue[i].nama == namaCari) {
            cout << "Masukkan status baru (proses/selesai): ";
            cin >> statusBaru;
            queue[i].status = statusBaru;
            cout << "Status pasien " << namaCari << " diubah menjadi " << statusBaru << endl;
            return;
        }
    }

    cout << "Pasien dengan nama \"" << namaCari << "\" tidak ditemukan.\n";
}

 
// tambah pasien reguler 
void enqueue(Pasien p) {
    if (back == MAX - 1) {
        cout << "QUEUE PENUH\n";
        return;
    }
    p.status = "terdaftar";
    back++;
    queue[back] = p;
    cout << "\n Pasien dengan tipe reguler berhasil didaftarkan\n" <<endl;
}

// tambahkan data pasien darurat
void pushStack(Pasien p) {
    if (s.top == MAX - 1) {
        cout << "STACK PENUH\n";
        return;
    }
    p.status = "terdaftar";
    s.top++;
    s.data[s.top] = p;
    cout << "\nPasien darurat berhasil didaftarkan\n"<<endl;
}

// hapus pasien reguler
void dequeueQueue(string cariNama) {
    if (front > back) {
        cout << "Pasien reguler kosong\n";
        return;
    } else {
          for (int i = front; i <= back; i++) {
            if (queue[i].nama == cariNama) {
                cout << "Pasien reguler dengan nama: " << queue[i].nama << "berhasil dihapus" << endl;
    
                for (int j = i; j < back; j++) {
                    queue[j] = queue[j + 1];
                }
                back--;
                return;
        }
    }
    }


    cout << "Pasien tidak ditemukan\n";

}

// hapus data pasien darurat 
void popStack(string cariNama) {
    if (s.top == -1) {
        cout << "\nPasien darurat kosong\n" << endl;
        return;
    }
    for (int i = s.top; i >= 0; i--) {
        if (s.data[i].nama == cariNama) {
            cout << "Pasien darurat dihapus: " << s.data[i].nama << endl;

            for (int j = i; j < s.top; j++) {
                s.data[j] = s.data[j + 1];
            }
            s.top--;
            return;
        }
    }

    cout << "Pasien tidak ditemukan\n";

}

// tampilan data pasien 
void tampilQueue() {
    if (front > back) {
        cout << "\nTidak ada pasien biasa\n"<<endl;
        return;
    } else {
    cout << "\nAntrian Pasien Biasa:\n" <<endl;
    for (int i = front; i <= back; i++) {
        cout << "- Nama : " << queue[i].nama << " | Penyakit : "
         << queue[i].penyakit << " | Status : " << queue[i].status <<"\n"<< endl;
    }
    
    
    }
}



// tampilkan data pasien darurat
void tampilStack() {
    if (s.top == -1) {
        cout << "\nTidak ada pasien darurat\n"<<endl;
        return;
    }
    cout << "\nAntrian Pasien Darurat:\n"<<endl;
    for (int i = s.top; i >= 0; i--) {
        cout << "- Nama :" << s.data[i].nama << " | Penyakit :"
         << s.data[i].penyakit <<" | Status : " << s.data[i].status <<"\n"<< endl;
    }
}


// ubah pasien 
void ubahPasien(){
    cout<< "1. Update status antrian pasien \n"<< endl;
    cout<< "2. Delate antrian pasien \n"<< endl;
    cout<< "3. Keluar dari menu \n"<< endl;
    cout<< " Masukan Pilihan = "; cin >> ubahpasien;
      switch (ubahpasien){
          case 1: 
           cout<<"Masukan nama pasien untuk ubah status antrian = ";
           cin.ignore(numeric_limits<streamsize>::max(), '\n');
           getline(cin, namapasienubah);
           ubahStatus(namapasienubah);
           break;

         case 2: 
            cout<<"1. Hapus pasien reguler" << endl;
            cout<<"2. Hapus pasien darurat" << endl;
            cout<<" Masukan Pilihan = "; cin >> hapuspasien;
            if(hapuspasien == 1){
                cout<<"Masukan nama pasien untuk hapus dari anterian = ";
                cin.ignore(); // bersihkan buffer
                getline(cin, hapusnamapasien);
                dequeueQueue(hapusnamapasien);
            } else if (hapuspasien == 2) {
                cout<<"Masukan nama pasien untuk hapus dari anterian = ";
                cin.ignore(); // bersihkan buffer
                getline(cin, hapusnamapasien);
                popStack(hapusnamapasien);
            } else {
                cout<<"kamu salah memasukan pilihan"; 
                break;
            }
         case 3: 
            cout<<"Program selesai"; 
            break; 

      }
}
// =====================
// MAIN PROGRAM
// =====================
int main() {
    int pilihan;
    Pasien data;
    string tipe;

   

    do {
        cout << " Selamat Datang Di Helthy.co " << endl;
        cout << " Silahkan pilih menu \n"<< endl; 
        
        cout << "1. Daftarkan pasien" << endl; 
        cout << "2. Lihat daftar pasien " << endl; 
        cout << "3. Keluar dari program \n" << endl; 
        cout<< " Pilihan kamu [1]-[3] = "; cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
        case 1:
            cout << "\n Nama Pasien: ";
            getline(cin, data.nama);
            cout << "\n Jenis Penyakit: ";
            getline(cin, data.penyakit);
            cout << "\n Tipe (reguler/darurat): ";
            cin >> tipe;

            if (tipe == "reguler") {
                enqueue(data);
            } else if (tipe == "darurat") {
                pushStack(data);
            } else {
                cout << "Tipe pasien salah\n";
            }
            break;

        case 2:
            tampilStack();
            tampilQueue();
            ubahPasien();
            break;

        case 3:

            cout << "Program selesai\n" << endl;
            break;

        default:
            cout << "Pilihan tidak valid\n";
        }

    } while (pilihan != 3);

    return 0;
}
