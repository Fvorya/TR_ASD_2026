# Mini Social Network (Tugas Rancang ASD 2026)

- Nama : Cristiano Vincent Santoso
- NIM  : 622025006

## Deskripsi
Aplikasi konsol jejaring pertemanan sederhana dalam Bahasa C. Pengguna dapat
mendaftar, login, mengirim/menerima permintaan pertemanan, melihat rekomendasi
teman, dan menjelajahi jaringan pertemanannya. Semua data tersimpan di berkas `.txt`.

## Fitur
- Register, login, logout, dan hapus akun
- Kirim permintaan pertemanan dan proses permintaan masuk (terima / tolak / nanti)
- Daftar teman, hapus teman, undo aktivitas terakhir, riwayat aktivitas
- Urutkan pengguna (username / jumlah teman, ascending / descending)
- Cari pengguna berdasarkan nama atau username
- Direktori pengguna (traversal in-order, pre-order, post-order)
- Rekomendasi teman (teman dari teman) dan jelajah jaringan

## Penerapan Materi
| Topik | Penerapan | Berkas |
|---|---|---|
| 1. Refreshing C | Menu berulang, input aman (`readInt`, `readString`) | `app.c`, `utils.c` |
| 2. Array, Pointer, File | `UserList` (array dinamis malloc/realloc/free), pass-by-reference `AppContext *`, simpan/muat `.txt` | `user.c`, `storage.c` |
| 3. Sorting | Bubble sort & insertion sort, ascending/descending | `sorting.c` |
| 4. Stack & Queue | Queue = antrean permintaan pertemanan, Stack = riwayat + undo | `queue.c`, `stack.c`, `friend.c` |
| 5. Searching | Sequential search (nama), binary search (username) | `searching.c` |
| 6. Hash Table | Cek username unik & login, hash djb2 + chaining | `hashtable.c` |
| 7. Tree | BST direktori username: insert, search, delete (hapus akun), 3 traversal | `bst.c` |
| 8. Graph | Adjacency list pertemanan, BFS = rekomendasi, DFS = jelajah jaringan | `graph.c` |

## Kompilasi & Menjalankan
Jalankan dari folder utama repositori (agar folder `data/` ditemukan):

    gcc src/*.c -Iinclude -o app
    ./app
