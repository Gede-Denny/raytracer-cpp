# raytracer-cpp
**Bahasa:** [English](README.md) | Bahasa Indonesia

**raytracer-cpp** adalah program yang mengubah deskripsi benda 3D dalam bentuk kode menjadi gambar `.png` yang terlihat realistis. Cara kerjanya mirip seperti teknologi di balik film animasi 3D, yaitu menghitung bagaimana cahaya memantul di permukaan benda, menembus kaca, dan membentuk bayangan lembut.

Menariknya, seluruh proses itu dikerjakan murni oleh prosesor (CPU) menggunakan **C++20 standar** dan teknik *multithreading* tanpa bantuan kartu grafis (GPU), Blender, atau *game engine* apa pun. Proyek ini juga sangat ringan karena hanya memakai satu file *library* tambahan, yaitu [`stb_image_write.h`](https://github.com/nothings/stb) untuk mengubah data warna menjadi file PNG.

![Hasil Render Demo](docs/render.png)

*Contoh gambar berukuran 1280x720 piksel yang dirender dengan 150 sampel per piksel menggunakan 16 thread. Proses ini selesai dalam 23,19 detik di MacBook Pro 2019.*

---

## Apa Saja yang Bisa Dibuat dengan Program Ini?

Lewat program ini, kamu bisa menyusun adegan 3D langsung di dalam `src/main.cpp` lalu menyimpannya sebagai gambar beresolusi bebas. Fitur utama yang sudah berjalan saat ini meliputi:

* **Bentuk objek dasar (`Sphere` dan `Triangle`):** Bola digunakan untuk objek yang melengkung halus, sementara segitiga menjadi fondasi untuk membentuk permukaan datar maupun model 3D kompleks di kemudian hari. Pengecekan tabrakan sinar pada segitiga memakai algoritma **Möller-Trumbore** agar perhitungannya ringkas dan akurat.
* **Empat jenis bahan permukaan (material fisik):**
  * **Permukaan *matte* (`Lambertian`):** Seperti batu, kayu tidak mengilap, atau cat tembok. Cahaya yang mengenai permukaan ini dipantulkan ke arah acak sehingga hasilnya terlihat lembut tanpa pantulan seperti cermin.
  * **Logam (`Metal`):** Memantulkan suasana di sekitarnya layaknya cermin atau besi poles. Ada pengaturan `fuzz` untuk menentukan seberapa mulus atau sedikit kasar permukaannya.
  * **Kaca atau air (`Dielectric`):** Memungkinkan cahaya menembus dan berbelok mengikuti hukum pembiasan (**hukum Snell**), sehingga benda di belakang bola kaca terlihat terbalik seperti lewat lensa sungguhan. Program ini juga meniru efek **Fresnel** menggunakan aproksimasi **Schlick**, yaitu kaca akan terlihat lebih memantul ketika dilihat dari sudut miring.
  * **Sumber cahaya (`Emissive`):** Membuat sebuah objek bertindak sebagai lampu yang memancarkan cahaya ke benda-benda di dekatnya.
* **Kamera seperti kamera sungguhan (`Camera`):** Kamu bisa menentukan posisi kamera (`lookfrom`), arah bidik (`lookat`), dan luas sudut pandang (`vfov`). Ada pula simulasi bukaan lensa (`aperture` dan `focus_dist`) yang menghasilkan efek *depth of field*, yaitu area yang terlalu dekat atau terlalu jauh dari titik fokus otomatis tampak kabur secara alami, bukan karena filter editan.
* **Pengelompokan objek supaya render cepat (`BVH` dan `AABB`):** Jika adegan punya ratusan objek, mengecek satu per satu akan memakan waktu lama. Program ini membungkus objek ke dalam kotak-kotak pembatas (*Axis-Aligned Bounding Box* atau AABB) lalu menyusunnya menjadi struktur pohon bernama *Bounding Volume Hierarchy* (BVH). Kalau sebuah sinar tidak melewati kotak besar, program langsung melewati seluruh objek di dalamnya.
* **Kerja keroyokan di banyak core CPU (`ThreadPool`):** Kanvas gambar dipecah menjadi kotak-kotak kecil (*tile*) berukuran 32x32 piksel, lalu dibagi ke beberapa *thread* CPU agar bisa dihitung bersamaan.

---

## Bagaimana Cara Kerjanya?

Di dunia nyata, cahaya keluar dari matahari atau lampu, memantul ke mana-mana, lalu sebagian kecilnya masuk ke mata kita. Jika komputer meniru arah aslinya, sebagian besar hitungan akan terbuang sia-sia karena banyak sinar tidak pernah sampai ke kamera.

Karena itu, *path tracer* membalik logikanya: sinar ditembakkan dari kamera ke luar menuju setiap piksel pada gambar. Secara berurutan, ini yang terjadi ketika kamu menjalankan perintah render:

1. **Membaca pengaturan dari terminal.**
   Program mengecek opsi yang kamu ketik (ukuran gambar, jumlah sampel, batas pantulan, jumlah *thread*, dan nama file tujuan). Jika tidak ada opsi yang diberikan, program memakai pengaturan bawaan.
2. **Membangun adegan dan pohon BVH.**
   Seluruh bola, segitiga, material, lampu, dan posisi kamera disiapkan di memori, lalu objek-objeknya dikelompokkan ke dalam pohon BVH agar siap dicari dengan cepat.
3. **Membagi gambar ke pekerja (*thread*).**
   Ukuran gambar dipotong menjadi kotak-kotak 32x32 piksel (contohnya, gambar 1280x720 terbagi menjadi 920 *tile*). Setiap kotak dimasukkan ke antrean `ThreadPool` dan dikerjakan paralel oleh inti prosesor.
4. **Menembakkan sinar dan mengikuti pantulannya.**
   Untuk setiap piksel, program tidak hanya menembakkan satu sinar, melainkan puluhan hingga ratusan sinar dengan sedikit variasi arah (jumlahnya ditentukan lewat `--samples`). Untuk gambar 1280x720 dengan 150 sampel, berarti ada sekitar 138,2 juta sinar utama yang ditembakkan.
   * Jika sinar meleset dari semua benda, piksel itu mengambil warna gradien langit (`background_color`).
   * Jika sinar menabrak benda, program mengecek materialnya lalu memantulkan atau membiaskan sinar lagi secara rekursif hingga maksimal batas `--depth`.
   * Supaya banyak *thread* tidak saling mengantre saat butuh angka acak untuk arah pantulan, setiap *thread* memakai generator acak sendiri (`thread_local std::mt19937_64`).
5. **Menghaluskan warna dan menyimpan gambar.**
   Semua hasil warna dari ratusan sampel pada satu piksel dirata-ratakan supaya bintik kasar (*noise*) berkurang dan tepian benda terlihat halus. Sebelum disimpan, warna diberi koreksi kecerahan (**gamma correction** 2.0 menggunakan `std::sqrt`) karena layar monitor menampilkan gradasi gelap-terang secara berbeda dari hitungan fisika linear. Terakhir, `stb_image_write.h` mengemas data piksel tersebut menjadi file `.png`.

---

## Mengenal Struktur Folder

Supaya rapi dan gampang dikembangkan, proyek ini memisahkan file kerangka header (`.hpp`) dari file isi logikanya (`.cpp`):

```text
raytracer-cpp/
├── .vscode/                  # Pengaturan VS Code (CMake Tools, shortcut build, debugger LLDB)
├── include/rt/               # File header (.hpp): daftar kelas dan fungsi yang tersedia
│   ├── core/                 # Fondasi matematika dan kamera (vec3, ray, camera, scene)
│   ├── geometry/             # Bentuk 3D dan percepatan pencarian (hittable, aabb, bvh, sphere, triangle)
│   ├── materials/            # Aturan pantulan cahaya (material, lambertian, metal, dielectric, emissive)
│   ├── render/               # Mesin render utama dan pengelola thread (renderer, thread_pool)
│   └── utils/                # Alat bantu (cli, image_writer, random, timer)
├── src/                      # File implementasi (.cpp): tempat seluruh perhitungan sebenarnya ditulis
│   └── main.cpp              # Titik mulai program sekaligus tempat menyusun adegan demo
├── third_party/
│   └── stb_image_write.h     # Library tunggal untuk menulis gambar PNG
├── output/                   # Folder tujuan default tempat hasil render disimpan
├── docs/                     # Opsional: tempat menyimpan salinan gambar preview untuk README
├── .gitignore                # Daftar file/folder sementara yang tidak perlu ikut di-upload ke Git
├── CMakeLists.txt            # Resep build agar proyek bisa di-compile dengan rapi di berbagai OS
└── README.md                 # Panduan yang sedang kamu baca
```

*(Jika kamu mengunduh proyek ini untuk diunggah ke GitHub, folder `build/` dan file `.DS_Store` bawaan macOS sebaiknya dibiarkan terabaikan lewat `.gitignore` karena tidak diperlukan orang lain.)*

---

## Persiapan Sebelum Menjalankan

Sebelum mulai merakit (*build*) kode ini di komputermu, pastikan tiga hal berikut tersedia:

* Compiler C++ yang sudah mendukung standar **C++20** (seperti Apple Clang, GCC, Clang, atau MSVC).
* **CMake** versi `3.20` ke atas untuk membaca file `CMakeLists.txt` dan mengatur proses kompilasi.
* Folder `output/` sudah ada di dalam folder proyek. Fungsi penyimpan PNG dari `stb_image_write` hanya menulis file ke folder yang sudah ada dan belum bisa membuat folder baru secara otomatis.

---

## Cara Membangun dan Menjalankan di Berbagai OS

### macOS

Jika komputermu belum pernah dipakai untuk *coding* C++, pasang dulu Command Line Tools dari Apple (paket alat *developer* ringan berisi compiler `clang`, bukan aplikasi Xcode penuh) dan CMake lewat Homebrew. Lewati langkah pertama ini jika perintah `c++ --version` sudah menampilkan versi compiler.

```bash
xcode-select --install
brew install cmake
```

Setelah itu, masuk ke folder proyek, siapkan folder `output`, rakit dalam mode **Release** (supaya optimasi kecepatan `-O3 -march=native` aktif), lalu jalankan:

```bash
mkdir -p output
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/raytracer --width 1280 --height 720 --samples 150 --output output/render.png
```

Flag `-j` membuat proses kompilasi berjalan paralel di banyak core sehingga jauh lebih cepat selesai.

### Linux

Pasang compiler C++ dan CMake sesuai paket manajer distro yang kamu pakai:

* **Ubuntu / Debian:**
  ```bash
  sudo apt update && sudo apt install -y build-essential cmake
  ```
* **Fedora / RHEL (DNF):**
  ```bash
  sudo dnf install -y gcc-c++ cmake
  ```

Setelah terpasang, proses *build* dan jalankannya sama persis seperti di macOS:

```bash
mkdir -p output
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/raytracer --width 1280 --height 720 --samples 150 --output output/render.png
```

### Windows

#### Opsi 1: Lewat MSYS2 / MinGW-w64 (paling praktis)

Dengan toolchain GCC di MSYS2, kamu tidak perlu mengubah `CMakeLists.txt` sama sekali. Buka terminal MSYS2 UCRT64 lalu jalankan:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
mkdir -p output
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/raytracer.exe --width 1280 --height 720 --samples 150 --output output/render.png
```

#### Opsi 2: Lewat Visual Studio (MSVC)

Saat ini `CMakeLists.txt` memakai flag khusus GCC/Clang (`-Wall -Wextra -Wpedantic` dan `-O3 -march=native`). Agar MSVC bisa mengenalinya, ubah bagian `target_compile_options` di `CMakeLists.txt` menjadi:

```cmake
target_compile_options(raytracer PRIVATE
  $<$<CXX_COMPILER_ID:MSVC>:/W4 $<$<CONFIG:Release>:/O2>>
  $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic $<$<CONFIG:Release>:-O3 -march=native>>
)
```

Kemudian jalankan dari *Developer PowerShell for VS*:

```powershell
New-Item -ItemType Directory -Force output
cmake -S . -B build
cmake --build build --config Release
.\build\Release\raytracer.exe --width 1280 --height 720 --samples 150 --output output/render.png
```

### Pemakaian Sehari-hari di VS Code

Sebaiknya **jangan menekan tombol Run (ikon Play) di pojok kanan atas VS Code**, karena tombol itu umumnya hanya meng-compile satu file yang sedang terbuka (misalnya `main.cpp` saja) tanpa menggabungkan file `.cpp` lain di folder `src/`. Akibatnya proses akan gagal.

Gunakan terminal bawaan VS Code atau tekan `Cmd + Shift + B` (macOS) / `Ctrl + Shift + B` (Linux/Windows) untuk *build*. Kabar baiknya, perintah `cmake -S . -B build ...` cukup dijalankan **sekali di awal** saja (kecuali kamu menghapus folder `build/`).

* Jika hanya ingin merender ulang tanpa mengedit kode, cukup jalankan `./build/raytracer`.
* Jika habis mengubah kode, cukup jalankan `cmake --build build -j && ./build/raytracer`.

---

## Mengatur Hasil Render Lewat Terminal

Kamu tidak perlu mengubah kode setiap kali ingin mencoba ukuran gambar atau tingkat kehalusan yang berbeda. Tambahkan saja opsi berikut saat menjalankan `./build/raytracer`:

| Opsi | Penjelasan | Nilai Bawaan |
| :--- | :--- | :--- |
| `--width <px>` | Lebar gambar dalam piksel. | `960` |
| `--height <px>` | Tinggi gambar dalam piksel. | `540` |
| `--samples <n>` | Berapa kali sinar ditembakkan per piksel. Semakin besar angkanya, gambar makin bersih dan minim bintik kasar, tetapi waktu tunggu makin lama. | `100` |
| `--depth <n>` | Maksimal berapa kali sebuah sinar boleh memantul sebelum dihentikan agar program tidak berputar tanpa ujung di antara dua cermin atau di dalam kaca. | `30` |
| `--threads <n>` | Jumlah *thread* CPU yang bekerja bersamaan. Jika diisi `0`, program otomatis memakai semua core yang terdeteksi (atau `4` jika gagal mendeteksi). | `0` |
| `--output <path>` | Alamat dan nama file `.png` yang ingin disimpan. | `output/render.png` |
| `--help`, `-h` | Menampilkan ringkasan daftar opsi langsung di terminal. | - |

### Mencoba Perbandingan 1 Thread vs Semua Thread

Kalau penasaran seberapa besar pengaruh *multithreading*, jalankan dua perintah ini dengan ukuran dan sampel yang sama lalu bandingkan detik yang muncul di akhir:

```bash
./build/raytracer --width 800 --height 450 --samples 50 --threads 1 --output output/single.png
./build/raytracer --width 800 --height 450 --samples 50 --output output/multi.png
```

---

## Contoh Kecepatan Render (Benchmark)

Berikut catatan uji coba yang sudah dijalankan langsung di perangkat pengembangan:

| Perangkat & Compiler | Ukuran Gambar | Samples | Threads | Waktu Selesai |
| :--- | :---: | :---: | :---: | :---: |
| MacBook Pro 2019 (Intel x86_64), Apple Clang 21.0.0 (`-O3 -march=native`) | `1280x720` | `150` | `16` | `23.19 detik` |

*Kecepatan render akan berbeda-beda di setiap komputer tergantung jenis CPU, suhu laptop saat bekerja penuh, banyaknya objek dalam adegan, dan tinggi nilai `--depth`.*

---

## Ingin Mengubah Isi Adegan 3D-nya?

Seluruh benda yang tampil pada gambar diatur di dalam fungsi `build_demo_scene()` pada `src/main.cpp`. Kamu bisa menambahkan bola atau segitiga baru, mengganti warna dan jenis bahannya, atau menggeser posisi kamera (`rt::Camera`).

Sebagai gambaran singkat, seperti ini cara menambahkan satu bola logam berwarna emas:

```cpp
auto gold = std::make_shared<rt::Metal>(rt::Color(0.95, 0.76, 0.38), 0.1);
scene.add(std::make_shared<rt::Sphere>(rt::Point3(0.0, 1.0, 0.0), 1.0, gold));
```

Jika ingin mengubah suasana warna langit, panggil `scene.set_background(warna_atas, warna_bawah)` sebelum merender. Setelah diedit dan disimpan, jalankan ulang `cmake --build build -j && ./build/raytracer` untuk melihat perubahannya.

---

## Masalah yang Sering Terjadi

* **Muncul pesan `Gagal menyimpan file ke ...`:** Periksa apakah folder tujuan (misalnya `output/`) memang sudah dibuat. Program tidak membuat folder baru secara otomatis.
* **File `third_party/stb_image_write.h` kosong atau error saat di-`#include`:** Kemungkinan file headernya belum terisi kode aslinya. Unduh ulang lewat terminal di dalam folder proyek:
  ```bash
  curl -sL [https://raw.githubusercontent.com/nothings/stb/master/stb_image_write.h](https://raw.githubusercontent.com/nothings/stb/master/stb_image_write.h) -o third_party/stb_image_write.h
  ```
* **Laptop terasa hangat dan kipas berputar kencang saat render:** Ini hal yang wajar karena semua *thread* CPU sedang bekerja maksimal menghitung jutaan pantulan sinar. Pastikan bagian bawah atau ventilasi laptop tidak tertutup bantal atau kain, dan pada sistem modern prosesor juga sudah memiliki pengaman suhu otomatis.

---

## Rencana Pengembangan Berikutnya

Mesin inti ini masih sangat terbuka untuk diperluas. Beberapa fitur yang direncanakan untuk ditambahkan ke depannya antara lain:

* Pembaca file model 3D `.obj` supaya tidak terbatas pada bola dan segitiga yang ditulis manual di kode.
* Adegan studio gelap (*Cornell Box*) dengan pencahayaan lampu area yang lebih dramatis.
* Tekstur prosedural seperti pola lantai papan catur 3D.
* Jendela *live preview* opsional berbasis SDL2 agar proses pengisian piksel dapat dilihat langsung selama render berjalan.

---

## Kredit

* [`stb_image_write.h`](https://github.com/nothings/stb) oleh Sean Barrett, yang menangani penyimpanan data piksel ke format gambar PNG.