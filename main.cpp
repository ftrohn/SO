// Compile : g++ -std=c++17 -pthread main.cpp -o simulator
// Jalankan: ./simulator

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <thread>
#include <mutex>
#include <cmath>
#include <ctime>

using namespace std;

// ================= BANTUAN INPUT & VALIDASI =================
int inputAngka(string teks, int minV, int maxV) {
    int x;
    while (true) {
        cout << teks;
        if (cin >> x && x >= minV && x <= maxV) return x;
        cout << "[!] Salah! Masukkan angka " << minV << " - " << maxV << "\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

string waktuNow() {
    time_t t = time(0);
    string s = ctime(&t);
    s.pop_back();
    return s;
}

// ================= PROCESS SYNCHRONIZATION =================
int cTanpaLock = 0, cMutex = 0;
mutex mtx;

void tambahBebas(int n) {
    for (int i = 0; i < n; i++) {
        int tmp = cTanpaLock;
        if (i % 500 == 0) this_thread::yield();
        cTanpaLock = tmp + 1;
    }
}

void tambahAman(int n) {
    for (int i = 0; i < n; i++) {
        mtx.lock();
        cMutex++;
        mtx.unlock();
    }
}

void menuSync() {
    while (true) {
        cout << "\n--- PROCESS SYNCHRONIZATION ---\n";
        cout << "1. Race Condition vs Mutex\n2. Semaphore (Wait & Signal)\n";
        cout << "3. Producer-Consumer\n4. Dining Philosophers\n0. Kembali\n";
        int p = inputAngka("Pilih (0-4): ", 0, 4);
        if (p == 0) break;

        if (p == 1) {
            int th = inputAngka("Jumlah thread (2-10): ", 2, 10);
            int it = inputAngka("Iterasi per thread (1000-50000): ", 1000, 50000);
            cTanpaLock = 0; cMutex = 0;

            vector<thread> t1, t2;
            for (int i = 0; i < th; i++) t1.push_back(thread(tambahBebas, it));
            for (int i = 0; i < th; i++) t1[i].join();

            for (int i = 0; i < th; i++) t2.push_back(thread(tambahAman, it));
            for (int i = 0; i < th; i++) t2[i].join();

            cout << "Seharusnya   : " << th * it << "\n";
            cout << "Tanpa Mutex  : " << cTanpaLock << " (rawan race condition)\n";
            cout << "Dengan Mutex : " << cMutex << " (konsisten)\n";
        }
        else if (p == 2) {
            int sem = inputAngka("Jumlah resource (1-5): ", 1, 5);
            int jml = inputAngka("Jumlah proses (2-10): ", 2, 10);
            vector<int> aktif, antre;

            for (int i = 1; i <= jml; i++) {
                if (sem > 0) {
                    sem--; aktif.push_back(i);
                    cout << "[WAIT] P" << i << " masuk (sisa sem=" << sem << ")\n";
                } else {
                    antre.push_back(i);
                    cout << "[WAIT] P" << i << " antre (sem=0)\n";
                }
            }
            for (int i = 0; i < (int)aktif.size(); i++) {
                sem++;
                cout << "[SIGNAL] P" << aktif[i] << " selesai (sisa sem=" << sem << ")\n";
                if (!antre.empty() && sem > 0) {
                    int nextP = antre[0]; antre.erase(antre.begin());
                    sem--; aktif.push_back(nextP);
                    cout << "  -> P" << nextP << " masuk dari antrean (sisa sem=" << sem << ")\n";
                }
            }
        }
        else if (p == 3) {
            int cap = inputAngka("Kapasitas buffer (2-10): ", 2, 10);
            int total = inputAngka("Total item (3-15): ", 3, 15);
            int buf = 0, prod = 0, kons = 0;
            while (kons < total) {
                if (prod < total && buf < cap) {
                    prod++; buf++;
                    cout << "[PRODUCER] Buat Item-" << prod << " | Buffer: " << buf << "/" << cap << "\n";
                } else if (prod < total) {
                    cout << "[PRODUCER] Buffer penuh! Menunggu...\n";
                }
                if (buf > 0) {
                    kons++; buf--;
                    cout << "[CONSUMER] Ambil Item-" << kons << " | Buffer: " << buf << "/" << cap << "\n";
                }
            }
        }
        else if (p == 4) {
            cout << "Solusi Asimetris 5 Filsuf (Filsuf 0-3 kiri dulu, Filsuf 4 kanan dulu):\n";
            for (int i = 0; i < 5; i++) {
                int a = i, b = (i + 1) % 5;
                if (i == 4) swap(a, b);
                cout << "Filsuf " << i << " ambil sumpit " << a << " & " << b << " -> Makan -> Lepas\n";
            }
        }
    }
}

// ================= DEADLOCK MANAGEMENT =================
void menuDeadlock() {
    while (true) {
        cout << "\n--- DEADLOCK MANAGEMENT ---\n";
        cout << "1. Coffman Conditions & Prevention\n2. Banker's Algorithm\n";
        cout << "3. Deadlock Detection & Recovery\n0. Kembali\n";
        int p = inputAngka("Pilih (0-3): ", 0, 3);
        if (p == 0) break;

        if (p == 1) {
            cout << "4 Syarat Deadlock (Coffman Conditions):\n";
            cout << "1. Mutual Exclusion  2. Hold & Wait  3. No Preemption  4. Circular Wait\n";
            cout << "Prevention (Urutan Kunci R1 -> R2):\n";
            cout << "- P1 kunci R1 -> kunci R2 -> selesai -> lepas.\n";
            cout << "- P2 wajib tunggu R1 dulu -> kunci R1 -> kunci R2 -> Circular Wait dicegah!\n";
        }
        else if (p == 2) {
            cout << "1. Contoh SAFE  2. Contoh UNSAFE  3. Input Manual\n";
            int m = inputAngka("Pilih (1-3): ", 1, 3);
            int np, nr;
            vector<vector<int>> alloc, maks;
            vector<int> avail;

            if (m == 1) {
                np = 5; nr = 3;
                alloc = {{0,1,0},{2,0,0},{3,0,2},{2,1,1},{0,0,2}};
                maks  = {{7,5,3},{3,2,2},{9,0,2},{2,2,2},{4,3,3}};
                avail = {3,3,2};
            } else if (m == 2) {
                np = 3; nr = 3;
                alloc = {{1,1,0},{1,0,1},{0,1,1}};
                maks  = {{3,3,2},{3,2,2},{2,2,3}};
                avail = {1,0,0};
            } else {
                np = inputAngka("Jumlah proses (1-8): ", 1, 8);
                nr = inputAngka("Jumlah resource (1-5): ", 1, 5);
                alloc.assign(np, vector<int>(nr));
                maks.assign(np, vector<int>(nr));
                avail.assign(nr, 0);
                for (int i = 0; i < np; i++)
                    for (int j = 0; j < nr; j++)
                        alloc[i][j] = inputAngka("Alloc P" + to_string(i) + " R" + to_string(j) + ": ", 0, 99);
                for (int i = 0; i < np; i++)
                    for (int j = 0; j < nr; j++)
                        maks[i][j] = inputAngka("Max   P" + to_string(i) + " R" + to_string(j) + ": ", alloc[i][j], 99);
                for (int j = 0; j < nr; j++)
                    avail[j] = inputAngka("Avail R" + to_string(j) + ": ", 0, 99);
            }

            vector<int> work = avail, seq;
            vector<bool> done(np, false);
            for (int step = 0; step < np; step++) {
                for (int i = 0; i < np; i++) {
                    if (!done[i]) {
                        bool bisa = true;
                        for (int j = 0; j < nr; j++)
                            if (maks[i][j] - alloc[i][j] > work[j]) bisa = false;
                        if (bisa) {
                            for (int j = 0; j < nr; j++) work[j] += alloc[i][j];
                            done[i] = true;
                            seq.push_back(i);
                        }
                    }
                }
            }
            if ((int)seq.size() == np) {
                cout << "Hasil: SAFE STATE | Safe Sequence: ";
                for (int x : seq) cout << "P" << x << " ";
                cout << "\n";
            } else {
                cout << "Hasil: UNSAFE STATE (Rawan Deadlock!)\n";
            }
        }
        else if (p == 3) {
            cout << "1. Data Contoh Deadlock  2. Input Manual\n";
            int m = inputAngka("Pilih (1-2): ", 1, 2);
            int np = 4, nr = 3;
            vector<vector<int>> alloc = {{0,1,0},{2,0,0},{3,0,3},{2,1,1}};
            vector<vector<int>> req   = {{0,0,0},{2,0,2},{0,0,1},{1,0,0}};
            vector<int> avail = {0,0,0};

            if (m == 2) {
                np = inputAngka("Jumlah proses (2-8): ", 2, 8);
                nr = inputAngka("Jumlah resource (1-5): ", 1, 5);
                alloc.assign(np, vector<int>(nr)); req.assign(np, vector<int>(nr)); avail.assign(nr, 0);
                for (int i = 0; i < np; i++)
                    for (int j = 0; j < nr; j++)
                        alloc[i][j] = inputAngka("Alloc P" + to_string(i) + " R" + to_string(j) + ": ", 0, 99);
                for (int i = 0; i < np; i++)
                    for (int j = 0; j < nr; j++)
                        req[i][j] = inputAngka("Req   P" + to_string(i) + " R" + to_string(j) + ": ", 0, 99);
                for (int j = 0; j < nr; j++)
                    avail[j] = inputAngka("Avail R" + to_string(j) + ": ", 0, 99);
            }

            vector<int> work = avail;
            vector<bool> done(np, false);
            for (int step = 0; step < np; step++) {
                for (int i = 0; i < np; i++) {
                    if (!done[i]) {
                        bool bisa = true;
                        for (int j = 0; j < nr; j++) if (req[i][j] > work[j]) bisa = false;
                        if (bisa) {
                            for (int j = 0; j < nr; j++) work[j] += alloc[i][j];
                            done[i] = true;
                        }
                    }
                }
            }
            vector<int> dl;
            for (int i = 0; i < np; i++) if (!done[i]) dl.push_back(i);

            if (dl.empty()) cout << "Tidak ada deadlock.\n";
            else {
                cout << "DEADLOCK terdeteksi pada: ";
                for (int x : dl) cout << "P" << x << " ";
                cout << "\nRecovery: 1. Hentikan 1 proses  2. Hentikan semua\n";
                int rec = inputAngka("Pilih (1-2): ", 1, 2);
                if (rec == 1) {
                    int k = inputAngka("Index proses yang dihentikan: ", 0, np - 1);
                    for (int j = 0; j < nr; j++) { avail[j] += alloc[k][j]; alloc[k][j] = req[k][j] = 0; }
                    cout << "P" << k << " dihentikan, resource dibebaskan.\n";
                } else {
                    for (int x : dl)
                        for (int j = 0; j < nr; j++) { avail[j] += alloc[x][j]; alloc[x][j] = req[x][j] = 0; }
                    cout << "Semua proses deadlock dihentikan. Sistem pulih!\n";
                }
            }
        }
    }
}

// ================= MAIN MEMORY MANAGEMENT =================
void hitungFit(string nama, vector<int> blok, vector<int> pros) {
    cout << "\n[" << nama << "]\n";
    int gagalMax = 0;
    for (int i = 0; i < (int)pros.size(); i++) {
        int idx = -1;
        for (int j = 0; j < (int)blok.size(); j++) {
            if (blok[j] >= pros[i]) {
                if (nama == "First Fit") { idx = j; break; }
                if (nama == "Best Fit"  && (idx == -1 || blok[j] < blok[idx])) idx = j;
                if (nama == "Worst Fit" && (idx == -1 || blok[j] > blok[idx])) idx = j;
            }
        }
        if (idx != -1) {
            blok[idx] -= pros[i];
            cout << "P" << i+1 << " (" << pros[i] << "KB) -> Blok " << idx+1 << "\n";
        } else {
            cout << "P" << i+1 << " (" << pros[i] << "KB) -> TIDAK MUAT\n";
            gagalMax = max(gagalMax, pros[i]);
        }
    }
    int sisa = 0;
    cout << "Sisa blok: ";
    for (int j = 0; j < (int)blok.size(); j++) { cout << "B" << j+1 << "=" << blok[j] << " "; sisa += blok[j]; }
    cout << "| Total sisa=" << sisa << "KB\n";
    if (gagalMax > 0 && sisa >= gagalMax)
        cout << "Fragmentasi Eksternal! Compaction menggabung sisa menjadi 1 blok " << sisa << "KB -> P muat!\n";
}

void menuMainMemory() {
    while (true) {
        cout << "\n--- MAIN MEMORY MANAGEMENT ---\n";
        cout << "1. Translasi Alamat (Base & Limit)\n2. Swapping\n";
        cout << "3. Alokasi Kontigu (First/Best/Worst Fit) + Compaction\n0. Kembali\n";
        int p = inputAngka("Pilih (0-3): ", 0, 3);
        if (p == 0) break;

        if (p == 1) {
            int base = inputAngka("Base Register  : ", 0, 99999);
            int lim  = inputAngka("Limit Register : ", 1, 99999);
            int logA = inputAngka("Logical Address: ", 0, 99999);
            if (logA < lim) cout << "VALID -> Physical Address = " << base + logA << "\n";
            else cout << "ERROR -> Addressing Trap (Logical >= Limit)\n";
        }
        else if (p == 2) {
            string nama[3] = {"P1(Browser)", "P2(VSCode)", "P3(Game)"};
            string lok[3]  = {"RAM", "RAM", "DISK"};
            while (true) {
                for (int i = 0; i < 3; i++) cout << i+1 << ". " << nama[i] << " [" << lok[i] << "]  ";
                cout << "\nPilih proses (1-3) untuk tukar RAM<->DISK, atau 0 selesai: ";
                int x = inputAngka("", 0, 3);
                if (x == 0) break;
                lok[x-1] = (lok[x-1] == "RAM") ? "DISK" : "RAM";
                cout << nama[x-1] << " dipindah ke " << lok[x-1] << "\n";
            }
        }
        else if (p == 3) {
            cout << "1. Contoh (Blok:100,500,200,300,600 | Pros:212,417,112,426)  2. Manual\n";
            int m = inputAngka("Pilih (1-2): ", 1, 2);
            vector<int> blok = {100,500,200,300,600}, pros = {212,417,112,426};
            if (m == 2) {
                blok.clear(); pros.clear();
                int nb = inputAngka("Jumlah blok (1-8): ", 1, 8);
                for (int i = 0; i < nb; i++) blok.push_back(inputAngka("Blok " + to_string(i+1) + ": ", 1, 9999));
                int np = inputAngka("Jumlah proses (1-8): ", 1, 8);
                for (int i = 0; i < np; i++) pros.push_back(inputAngka("Proses " + to_string(i+1) + ": ", 1, 9999));
            }
            hitungFit("First Fit", blok, pros);
            hitungFit("Best Fit",  blok, pros);
            hitungFit("Worst Fit", blok, pros);
        }
    }
}

// ================= VIRTUAL MEMORY MANAGEMENT =================
int pageReplacement(string algo, vector<int> ref, int cap) {
    vector<int> fr, last;
    int fifo = 0, fault = 0;
    cout << "\n[" << algo << "]\n";
    for (int i = 0; i < (int)ref.size(); i++) {
        int pg = ref[i], pos = -1;
        for (int j = 0; j < (int)fr.size(); j++) if (fr[j] == pg) pos = j;

        if (pos != -1) {
            last[pos] = i;
        } else {
            fault++;
            if ((int)fr.size() < cap) { fr.push_back(pg); last.push_back(i); }
            else {
                int g = 0;
                if (algo == "FIFO") { g = fifo; fifo = (fifo + 1) % cap; }
                else if (algo == "LRU") {
                    for (int j = 1; j < cap; j++) if (last[j] < last[g]) g = j;
                } else {
                    int jauh = -1;
                    for (int j = 0; j < cap; j++) {
                        int nxt = 9999;
                        for (int k = i + 1; k < (int)ref.size(); k++)
                            if (ref[k] == fr[j]) { nxt = k; break; }
                        if (nxt > jauh) { jauh = nxt; g = j; }
                    }
                }
                fr[g] = pg; last[g] = i;
            }
        }
        cout << "Page " << pg << " -> [ ";
        for (int x : fr) cout << x << " ";
        cout << "] " << (pos != -1 ? "HIT" : "FAULT") << "\n";
    }
    cout << "Total Page Fault (" << algo << "): " << fault << "\n";
    return fault;
}

void menuVirtualMemory() {
    while (true) {
        cout << "\n--- VIRTUAL MEMORY MANAGEMENT ---\n";
        cout << "1. Paging & Segmentasi\n2. Demand Paging (FIFO, Optimal, LRU)\n";
        cout << "3. Ilustrasi Thrashing\n0. Kembali\n";
        int p = inputAngka("Pilih (0-3): ", 0, 3);
        if (p == 0) break;

        if (p == 1) {
            int sub = inputAngka("1. Paging  2. Segmentasi: ", 1, 2);
            if (sub == 1) {
                int sz = inputAngka("Ukuran Page (misal 1024): ", 1, 65536);
                int n  = inputAngka("Jumlah Page (2-6): ", 2, 6);
                vector<int> pt(n);
                for (int i = 0; i < n; i++) pt[i] = inputAngka("Frame untuk Page " + to_string(i) + ": ", 0, 99);
                int logA = inputAngka("Logical Address: ", 0, sz * n - 1);
                int pg = logA / sz, off = logA % sz;
                cout << "Page=" << pg << ", Offset=" << off << " -> Physical=" << pt[pg] * sz + off << "\n";
            } else {
                int base = inputAngka("Base Segmen : ", 0, 50000);
                int lim  = inputAngka("Limit Segmen: ", 1, 50000);
                int off  = inputAngka("Offset      : ", 0, 99999);
                if (off < lim) cout << "VALID -> Physical=" << base + off << "\n";
                else cout << "Segmentation Fault (Offset >= Limit)!\n";
            }
        }
        else if (p == 2) {
            cout << "1. Contoh (Ref:7 0 1 2 0 3 0 4 2 3 0 3 2, Frame:3)  2. Manual\n";
            int m = inputAngka("Pilih (1-2): ", 1, 2);
            int cap = 3;
            vector<int> ref = {7,0,1,2,0,3,0,4,2,3,0,3,2};
            if (m == 2) {
                cap = inputAngka("Jumlah Frame (1-6): ", 1, 6);
                int n = inputAngka("Panjang Reference String (3-15): ", 3, 15);
                ref.clear();
                for (int i = 0; i < n; i++) ref.push_back(inputAngka("Ref ke-" + to_string(i+1) + ": ", 0, 99));
            }
            int f1 = pageReplacement("FIFO", ref, cap);
            int f2 = pageReplacement("Optimal", ref, cap);
            int f3 = pageReplacement("LRU", ref, cap);
            cout << "\nRingkasan Fault -> FIFO:" << f1 << " | Optimal:" << f2 << " | LRU:" << f3 << "\n";
        }
        else if (p == 3) {
            cout << "Thrashing: proses terlalu banyak -> page fault tinggi -> CPU drop!\n";
            cout << "2 Proses : Fault 5%  | CPU 50%\n";
            cout << "5 Proses : Fault 15% | CPU 85% (Optimal)\n";
            cout << "15 Proses: Fault 80% | CPU 10% (THRASHING!)\n";
        }
    }
}

// ================= MASS STORAGE MANAGEMENT =================
int cetakDisk(string nama, int head, vector<int> urut) {
    int total = 0, pos = head;
    cout << "\n[" << nama << "] Urutan: " << head;
    for (int r : urut) cout << " -> " << r;
    cout << "\n  Jarak: ";
    for (int r : urut) {
        int d = abs(r - pos);
        total += d;
        cout << "|" << r << "-" << pos << "|=" << d << "  ";
        pos = r;
    }
    cout << "\n  Total Seek = " << total << "\n";
    return total;
}

void menuMassStorage() {
    while (true) {
        cout << "\n--- MASS STORAGE MANAGEMENT ---\n";
        cout << "1. Konsep HDD/SSD & Formatting\n2. Disk Scheduling (6 Algoritma)\n";
        cout << "3. Simulasi RAID (0, 1, 5, 10)\n0. Kembali\n";
        int p = inputAngka("Pilih (0-3): ", 0, 3);
        if (p == 0) break;

        if (p == 1) {
            cout << "- HDD: Piringan magnetik (Track, Sector, Cylinder), ada gerak head.\n";
            cout << "- SSD: Chip NAND Flash, tanpa gerak mekanis, jauh lebih cepat.\n";
            cout << "- Formatting: Low-level (buat sektor), High-level (buat file system).\n";
            cout << "- Boot Block (memuat OS), Bad Blocks (sektor rusak yang ditandai OS).\n";
        }
        else if (p == 2) {
            cout << "1. Contoh (Head=53, Max=199, Naik, Req:98 183 37 122 14 124 65 67)  2. Manual\n";
            int m = inputAngka("Pilih (1-2): ", 1, 2);
            int maxC = 199, head = 53, arah = 1;
            vector<int> req = {98,183,37,122,14,124,65,67};
            if (m == 2) {
                maxC = inputAngka("Max silinder (10-1000): ", 10, 1000);
                head = inputAngka("Head awal: ", 0, maxC);
                arah = inputAngka("Arah (1=Naik, 0=Turun): ", 0, 1);
                int n = inputAngka("Jumlah request (2-12): ", 2, 12);
                req.clear();
                for (int i = 0; i < n; i++) req.push_back(inputAngka("Req " + to_string(i+1) + ": ", 0, maxC));
            }

            int s1 = cetakDisk("FCFS", head, req);

            vector<int> sisa = req, uSSTF;
            int cur = head;
            while (!sisa.empty()) {
                int best = 0;
                for (int i = 1; i < (int)sisa.size(); i++)
                    if (abs(sisa[i] - cur) < abs(sisa[best] - cur)) best = i;
                cur = sisa[best]; uSSTF.push_back(cur); sisa.erase(sisa.begin() + best);
            }
            int s2 = cetakDisk("SSTF", head, uSSTF);

            vector<int> kiri, kanan;
            for (int r : req) (r < head ? kiri : kanan).push_back(r);
            sort(kiri.begin(), kiri.end());
            sort(kanan.begin(), kanan.end());
            vector<int> kiriTurun = kiri; reverse(kiriTurun.begin(), kiriTurun.end());
            vector<int> kananTurun = kanan; reverse(kananTurun.begin(), kananTurun.end());

            vector<int> uSCAN, uCSCAN, uLOOK, uCLOOK;
            if (arah == 1) {
                uSCAN = kanan; if (!kiri.empty()) { uSCAN.push_back(maxC); uSCAN.insert(uSCAN.end(), kiriTurun.begin(), kiriTurun.end()); }
                uCSCAN = kanan; if (!kiri.empty()) { uCSCAN.push_back(maxC); uCSCAN.push_back(0); uCSCAN.insert(uCSCAN.end(), kiri.begin(), kiri.end()); }
                uLOOK = kanan; uLOOK.insert(uLOOK.end(), kiriTurun.begin(), kiriTurun.end());
                uCLOOK = kanan; uCLOOK.insert(uCLOOK.end(), kiri.begin(), kiri.end());
            } else {
                uSCAN = kiriTurun; if (!kanan.empty()) { uSCAN.push_back(0); uSCAN.insert(uSCAN.end(), kanan.begin(), kanan.end()); }
                uCSCAN = kiriTurun; if (!kanan.empty()) { uCSCAN.push_back(0); uCSCAN.push_back(maxC); uCSCAN.insert(uCSCAN.end(), kananTurun.begin(), kananTurun.end()); }
                uLOOK = kiriTurun; uLOOK.insert(uLOOK.end(), kanan.begin(), kanan.end());
                uCLOOK = kiriTurun; uCLOOK.insert(uCLOOK.end(), kananTurun.begin(), kananTurun.end());
            }
            int s3 = cetakDisk("SCAN", head, uSCAN);
            int s4 = cetakDisk("C-SCAN", head, uCSCAN);
            int s5 = cetakDisk("LOOK", head, uLOOK);
            int s6 = cetakDisk("C-LOOK", head, uCLOOK);
            cout << "\nRingkasan -> FCFS:" << s1 << " SSTF:" << s2 << " SCAN:" << s3
                 << " C-SCAN:" << s4 << " LOOK:" << s5 << " C-LOOK:" << s6 << "\n";
        }
        else if (p == 3) {
            string d;
            cout << "Masukkan 4 karakter data (contoh ABCD): "; cin >> d;
            if (d.size() < 4) d = "ABCD";
            cout << "RAID 0  (Striping) : D1[" << d[0] << "," << d[2] << "]  D2[" << d[1] << "," << d[3] << "]\n";
            cout << "RAID 1  (Mirror)   : D1[" << d << "]  D2[" << d << "]\n";
            cout << "RAID 5  (Parity)   : D1[" << d[0] << "," << d[2] << ",P] D2[" << d[1] << ",P," << d[3] << "] D3[P," << d[3] << "," << d[0] << "]\n";
            cout << "RAID 10 (Mir+Strp) : M1(D1,D2)[" << d[0] << "," << d[2] << "]  M2(D3,D4)[" << d[1] << "," << d[3] << "]\n";
        }
    }
}

// ================= FILE SYSTEM MANAGEMENT =================
struct SimFile { int inode; string nama, isi, perm, waktu; };
vector<SimFile> files = {
    {101, "data.txt", "Halo Kaiba", "rw-", "Default"},
    {102, "sys.cfg",  "SAFE=1",     "r--", "Default"}
};
int nextInode = 103;

int cari(string nm) {
    for (int i = 0; i < (int)files.size(); i++) if (files[i].nama == nm) return i;
    return -1;
}

void menuFileSystem() {
    while (true) {
        cout << "\n--- FILE SYSTEM MANAGEMENT ---\n";
        cout << "1. Operasi File & Permission\n2. Direktori & Metode Akses\n";
        cout << "3. Alokasi Blok & Free-Space\n0. Kembali\n";
        int p = inputAngka("Pilih (0-3): ", 0, 3);
        if (p == 0) break;

        if (p == 1) {
            while (true) {
                cout << "\nDaftar File (Inode | Nama | Size | Perm | Waktu):\n";
                for (auto f : files)
                    cout << f.inode << " | " << f.nama << " | " << f.isi.size() << "B | " << f.perm << " | " << f.waktu << "\n";
                cout << "1.Create 2.Read 3.Write 4.Rename 5.Copy 6.Truncate 7.Delete 8.Chmod 0.Back\n";
                int op = inputAngka("Pilih (0-8): ", 0, 8);
                if (op == 0) break;
                string nm; cout << "Nama file (tanpa spasi): "; cin >> nm;

                if (op == 1) {
                    if (cari(nm) != -1) cout << "[!] Sudah ada.\n";
                    else {
                        string isi, prm;
                        cout << "Isi (1 kata): "; cin >> isi;
                        cout << "Perm (misal rw-/r--): "; cin >> prm;
                        if (prm.size() != 3) prm = "rw-";
                        files.push_back({nextInode++, nm, isi, prm, waktuNow()});
                        cout << "[OK] Dibuat.\n";
                    }
                } else {
                    int i = cari(nm);
                    if (i == -1) cout << "[!] Tidak ditemukan.\n";
                    else if (op == 2) cout << (files[i].perm[0]=='r' ? "Isi: " + files[i].isi : "[DITOLAK] No Read") << "\n";
                    else if (op == 3) {
                        if (files[i].perm[1]!='w') cout << "[DITOLAK] No Write\n";
                        else { cout << "Isi baru: "; cin >> files[i].isi; cout << "[OK]\n"; }
                    } else if (op == 4) {
                        if (files[i].perm[1]!='w') cout << "[DITOLAK] No Write\n";
                        else { cout << "Nama baru: "; cin >> files[i].nama; cout << "[OK]\n"; }
                    } else if (op == 5) {
                        if (files[i].perm[0]!='r') cout << "[DITOLAK] No Read\n";
                        else {
                            string b; cout << "Nama salinan: "; cin >> b;
                            files.push_back({nextInode++, b, files[i].isi, files[i].perm, waktuNow()});
                            cout << "[OK] Disalin.\n";
                        }
                    } else if (op == 6) {
                        if (files[i].perm[1]!='w') cout << "[DITOLAK] No Write\n";
                        else { files[i].isi = ""; cout << "[OK] Dikosongkan.\n"; }
                    } else if (op == 7) {
                        if (files[i].perm[1]!='w') cout << "[DITOLAK] No Write\n";
                        else { files.erase(files.begin() + i); cout << "[OK] Dihapus.\n"; }
                    } else if (op == 8) {
                        string prm; cout << "Perm baru (rwx/rw-/r--): "; cin >> prm;
                        if (prm.size() == 3) files[i].perm = prm;
                    }
                }
            }
        }
        else if (p == 2) {
            cout << "Direktori: Single-Level, Two-Level, Tree, Acyclic-Graph (shared link).\n";
            int r = inputAngka("Akses record ke (1-10): ", 1, 10);
            cout << "Sequential: "; for (int i = 1; i <= r; i++) cout << "R" << i << " "; cout << "\n";
            cout << "Direct    : Langsung lompat ke R" << r << "\n";
            cout << "Indexed   : Cari key " << r << " di Index Table -> R" << r << "\n";
        }
        else if (p == 3) {
            int bit[16] = {1,1,0,0,0,1,0,0,0,0,0,0,0,0,0,0};
            int sz = inputAngka("Ukuran file (1-6 blok): ", 1, 6);
            vector<int> kosong;
            for (int i = 0; i < 16; i++) if (bit[i] == 0) kosong.push_back(i);

            cout << "Contiguous: ";
            for (int i = 0; i < sz; i++) { cout << (6 + i) << " "; bit[6 + i] = 1; }
            cout << "\nLinked    : ";
            for (int i = 0; i < sz; i++) cout << kosong[i] << " -> "; cout << "EOF\n";
            cout << "Indexed   : Index[" << kosong[0] << "] -> ";
            for (int i = 1; i <= sz; i++) cout << kosong[i] << " ";

            cout << "\n\nFree-Space Management:\nBit Vector : ";
            vector<int> sisa;
            for (int i = 0; i < 16; i++) { cout << bit[i] << " "; if (bit[i]==0) sisa.push_back(i); }
            cout << "\nLinked List: "; for (int x : sisa) cout << x << "->"; cout << "NULL\n";
            cout << "Grouping   : Blok[" << sisa[0] << "] simpan -> ";
            for (int i = 1; i < (int)sisa.size(); i++) cout << sisa[i] << " ";
            cout << "\nCounting   : ";
            for (int i = 0; i < 16; ) {
                if (bit[i] == 0) {
                    int a = i, c = 0;
                    while (i < 16 && bit[i] == 0) { c++; i++; }
                    cout << "(" << a << "," << c << ") ";
                } else i++;
            }
            cout << "\n";
        }
    }
}

// ================= MENU UTAMA =================
int main() {
    while (true) {
        cout << "\n=============================================\n";
        cout << "  OS RESOURCE MANAGEMENT SIMULATOR (KAIBA)\n";
        cout << "=============================================\n";
        cout << "1. Process Synchronization\n";
        cout << "2. Deadlock Management\n";
        cout << "3. Main Memory Management\n";
        cout << "4. Virtual Memory Management\n";
        cout << "5. Mass Storage Management\n";
        cout << "6. File System Management\n";
        cout << "0. Keluar\n";
        int pil = inputAngka("Pilih menu (0-6): ", 0, 6);

        if (pil == 0) { cout << "Program selesai.\n"; break; }
        if (pil == 1) menuSync();
        if (pil == 2) menuDeadlock();
        if (pil == 3) menuMainMemory();
        if (pil == 4) menuVirtualMemory();
        if (pil == 5) menuMassStorage();
        if (pil == 6) menuFileSystem();
    }
    return 0;
}
