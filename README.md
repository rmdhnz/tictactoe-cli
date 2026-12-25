# Tic Tac Toe — C++20

Game terminal untuk dua pemain lokal atau melawan komputer dengan minimax dan
alpha-beta pruning. Seluruh antarmuka permainan menggunakan bahasa Indonesia.
Tidak memerlukan library eksternal, akses jaringan, ataupun package manager.

## Prasyarat

- CMake **3.21+**.
- Compiler yang mendukung C++20, misalnya GCC 11+, Clang 14+, atau Visual Studio 2022.
- Make untuk preset di Linux/macOS, atau build tool bawaan compiler untuk konfigurasi manual.

## Build dan jalankan

Dari direktori root proyek, di Linux/macOS:

```sh
cmake --preset debug
cmake --build --preset debug --parallel
ctest --preset debug

./build/debug/tictactoe
./build/debug/tictactoe --mode ai
./build/debug/tictactoe --help
./build/debug/tictactoe --version
```

Untuk hasil yang dioptimalkan, ganti preset `debug` dengan `release`.
Preset `sanitized` mengaktifkan AddressSanitizer dan UndefinedBehaviorSanitizer
pada GCC/Clang yang mendukungnya.

Konfigurasi manual lintas platform, termasuk Windows/Visual Studio:

```sh
cmake -S . -B build/manual -DCMAKE_BUILD_TYPE=Release
cmake --build build/manual --config Release --parallel
ctest --test-dir build/manual -C Release --output-on-failure
```

Lokasi executable untuk generator Make adalah `build/manual/tictactoe`.
Untuk Visual Studio, jalankan `build\manual\Release\tictactoe.exe`.
Preset yang disertakan menggunakan Unix Makefiles; gunakan konfigurasi manual
untuk generator lain.

## Versi aplikasi

Gunakan `--version` atau alias `-v` untuk menampilkan versi tanpa memulai permainan:

```sh
./build/debug/tictactoe --version
./build/debug/tictactoe -v
```

Keduanya menghasilkan `tictactoe 1.0.0` dan exit code `0`.
Sumber nomor versi berada pada `project(TicTacToe VERSION 1.0.0 ...)` di
`CMakeLists.txt`. Saat menaikkan versi, ubah nilai tersebut, lalu configure dan
build ulang. CMake menghasilkan header versi dari `cmake/version.hpp.in`, sehingga
nomor versi tidak perlu disalin ke kode aplikasi. Format versi menggunakan
`MAJOR.MINOR.PATCH`.

## VS Code dan IntelliSense

Buka direktori root proyek sebagai workspace, lalu jalankan `cmake --preset debug`.
Preset menghasilkan `build/debug/compile_commands.json`, dan konfigurasi
`.vscode/c_cpp_properties.json` mengarah ke file tersebut agar IntelliSense
menggunakan compiler, include path, dan standar C++20 yang sama dengan CMake.
Ini memerlukan extension Microsoft C/C++ (`ms-vscode.cpptools`).

Jika editor masih menampilkan error seperti `std has no member string_view`
meskipun build berhasil, jalankan **C/C++: Reset IntelliSense Database** melalui
Command Palette, lalu **Developer: Reload Window**. `std::string_view` memerlukan
minimal C++17; proyek ini menggunakan C++20. Untuk build pada direktori lain,
sesuaikan nilai `compileCommands` di konfigurasi editor.

## Cara bermain

```text
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

- `--mode pvp`: dua pemain bergantian pada terminal yang sama; ini mode default.
- `--mode ai`: Anda menggunakan X dan komputer menggunakan O.
- Masukkan nomor kotak kosong, lalu Enter. X selalu memulai.
- Tiga simbol yang sama dalam satu baris, kolom, atau diagonal memenangkan permainan.
- Papan penuh tanpa pemenang menghasilkan seri.
- Ketik `q` untuk keluar; setelah permainan selesai, jawab `y` untuk bermain lagi atau `n` untuk keluar.
- Input salah dan kotak terisi tidak mengubah giliran. EOF menutup aplikasi dengan normal.

Komputer bermain optimal: pemain tidak dapat mengalahkannya. Pemain yang juga
bermain optimal dapat meraih seri.

## Struktur dan tanggung jawab

```text
.
├── app/main.cpp                 # Argumen CLI, standard streams, exit code
├── include/tictactoe/            # Header publik
│   ├── types.hpp                # Mark, Move, Outcome, MoveResult
│   ├── board.hpp                # Penyimpanan dan pemeriksaan papan
│   ├── game.hpp                 # Aturan, validasi langkah, pergantian giliran
│   ├── ai.hpp                   # Pemilihan langkah tanpa efek samping
│   └── console.hpp              # Antarmuka terminal dengan stream injection
├── src/                         # Implementasi library
├── tests/
│   ├── tests.cpp                # Pengujian domain, AI, dan sesi terminal
│   └── check_version.cmake      # Output dan exit code --version/-v
├── cmake/
│   ├── ProjectOptions.cmake     # Warning compiler dan sanitizer
│   └── version.hpp.in          # Template header versi dari CMake
├── .github/workflows/ci.yml      # Build/test Linux, Windows, macOS; sanitizer
├── CMakeLists.txt
└── CMakePresets.json
```

Alur dependensi: `executable → console → core`. Target `TicTacToe::Core`
berisi `Board`, `Game`, dan AI; target `TicTacToe::Console` menangani terminal.
Core tidak bergantung pada terminal, sehingga GUI, API, atau adapter jaringan
dapat menggunakan aturan yang sama.

`Game` memiliki papan dan hanya menyediakan akses baca kepada pemanggil.
Semua langkah masuk melalui `Game::play`, yang mengembalikan hasil bertipe enum.
Langkah yang ditolak tidak mengubah keadaan. Outcome diturunkan dari papan agar
tidak ada status pemenang yang dapat tertinggal dari data papan. Setiap permainan
baru dibuat sebagai objek `Game` baru.

Koordinat domain berbasis **0–8**, sedangkan UI menggunakan **1–9**. `Board::at`
melempar `std::out_of_range` untuk koordinat tidak valid; `place` dan `play`
mengembalikan status penolakan. Setelah permainan selesai, `current_player()`
tetap menunjukkan pemain yang melakukan langkah terakhir.

AI menerima snapshot `Game` secara read-only dan menelusuri salinannya; tidak ada
state global yang dapat berubah. Minimax memprioritaskan kemenangan tercepat dan
menunda kekalahan. Urutan pemilihan yang deterministik membuat pengujian dapat
diulang. Tambahkan strategi baru sebagai fungsi dengan kontrak
`std::optional<Move>(const Game&)`, lalu pilih strategi pada lapisan aplikasi.
Ukuran papan dan aturan sengaja tetap 3×3; varian N×N memerlukan perubahan aturan
dan algoritma pencarian.

## Pengujian dan kualitas

```sh
cmake --preset sanitized
cmake --build --preset sanitized --parallel
ctest --preset sanitized
```

Jika LeakSanitizer melaporkan bahwa proses berjalan di bawah `ptrace` (misalnya
pada sandbox atau debugger), jalankan `ASAN_OPTIONS=detect_leaks=0 ctest --preset sanitized`.
Ini tetap menjalankan pemeriksaan address dan undefined behavior, tetapi tidak
memeriksa kebocoran memori. Konfigurasi default dan CI tetap mengaktifkan
perilaku sanitizer bawaan.

Pengujian tidak menggunakan `assert`, sehingga tetap berjalan pada Release:

- Semua delapan garis kemenangan untuk kedua simbol, seri, kemenangan pada langkah terakhir.
- Penolakan koordinat salah, kotak terisi, dan langkah setelah permainan berakhir.
- Pemeriksaan **5.478 keadaan permainan legal yang dapat dicapai** menggunakan oracle aturan terpisah.
- Eksplorasi semua pilihan lawan untuk membuktikan AI tidak kalah, baik sebagai X maupun O.
- Sesi terminal untuk menang, seri, bermain ulang, input tidak valid, CRLF, EOF, dan stream error.
- Smoke test bantuan CLI dan exit code argumen tidak valid melalui CTest.
- Output dan exit code `--version` serta `-v`, sesuai nomor versi pada CMake.

Warning ketat aktif untuk GCC/Clang/MSVC. Opsi build:

| Opsi | Default | Fungsi |
| --- | --- | --- |
| `BUILD_TESTING` | `ON` | Membuat target dan registrasi CTest |
| `TICTACTOE_WARNINGS_AS_ERRORS` | `OFF` | Menjadikan warning sebagai error; `ON` pada preset |
| `TICTACTOE_ENABLE_SANITIZERS` | `OFF` | Mengaktifkan ASan/UBSan |

Format kode mengikuti `.clang-format`. CI menjalankan build/test pada tiga OS;
job terpisah menjalankan sanitizer di Linux.

## Instalasi lokal

```sh
cmake --preset release
cmake --build --preset release --parallel
cmake --install build/release --prefix "$HOME/.local"
```

Executable terpasang di `$HOME/.local/bin/tictactoe`. Instalasi hanya memasang
aplikasi; library core saat ini digunakan melalui target CMake di dalam proyek.

Exit code: `0` untuk selesai normal/keluar/EOF, `1` untuk kegagalan runtime atau
stream input, dan `2` untuk argumen CLI yang tidak valid.
