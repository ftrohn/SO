# Operating System Resource Management Simulator

Aplikasi simulasi berbasis terminal yang ditulis dalam bahasa C++17 untuk mendemonstrasikan mekanisme pengelolaan sumber daya pada sistem operasi.

## Fitur Utama

1. **Process Synchronization**
   - Perbandingan *Race Condition* (tanpa penguncian) vs *Mutex*
   - Simulasi *Semaphore* (`wait` & `signal`)
   - Simulasi *Producer-Consumer* (*bounded buffer*)
   - Ilustrasi *Dining Philosophers*

2. **Deadlock Management**
   - Empat syarat *Deadlock* (*Coffman Conditions*) & *Deadlock Prevention*
   - *Banker's Algorithm* (pemeriksaan *Safe State* & *Unsafe State*)
   - *Deadlock Detection* & simulasi *Recovery*

3. **Main Memory Management**
   - Translasi alamat logika ke alamat fisik (*Base* & *Limit Register*)
   - Simulasi *Swapping* (*Swap-Out* & *Swap-In*)
   - Alokasi memori kontigu (*First Fit*, *Best Fit*, *Worst Fit*), identifikasi fragmentasi, dan *Compaction*

4. **Virtual Memory Management**
   - Translasi alamat pada *Paging* dan *Segmentasi*
   - Simulasi *Demand Paging* dan perbandingan algoritma *Page Replacement* (**FIFO**, **Optimal**, **LRU**)
   - Ilustrasi kondisi *Thrashing*

5. **Mass Storage Management**
   - Konsep struktur HDD (*track*, *sector*, *cylinder*), SSD, dan *formatting*
   - Perhitungan *Disk Scheduling* (**FCFS**, **SSTF**, **SCAN**, **C-SCAN**, **LOOK**, **C-LOOK**)
   - Ilustrasi pembagian data **RAID** (0, 1, 5, 10)

6. **File System Management**
   - Operasi file simulatif (`create`, `read`, `write`, `rename`, `copy`, `truncate`, `delete`) beserta atribut *inode* dan validasi *permission*
   - Struktur direktori dan metode akses file (*Sequential*, *Direct*, *Indexed*)
   - Metode alokasi blok (*Contiguous*, *Linked*, *Indexed*) dan pengelolaan ruang kosong (*Bit Vector*, *Linked List*, *Grouping*, *Counting*)

## Prasyarat

- Lingkungan Linux / WSL Ubuntu
- Compiler `g++` yang mendukung standar **C++17** dan library `pthread`

## Cara Kompilasi dan Menjalankan

1. Buka terminal WSL Ubuntu pada direktori *project*.
2. Kompilasi program dengan perintah:
   ```bash
   g++ -std=c++17 -pthread main.cpp -o simulator
   ```
3. Jalankan program:
   ```bash
   ./simulator
   ```
