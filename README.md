# Task 2 — Card Battle Core Loop

## Konsep Game

Game kartu battle antara Player vs Bot. Setiap turn, kedua sisi dapat kartu poker dan kemungkinan kartu tarot. Kartu poker menentukan base damage, kartu tarot berfungsi sebagai multiplier damage. Game berlanjut sampai HP salah satu sisi habis.

---

## Step 1 — Core Loop

1. Kartu dibagikan ke Player dan Bot (4 poker + 1 tarot, atau 5 poker — random)
2. Player menyerang menggunakan kartu poker
3. Bot menyerang menggunakan kartu poker
4. Efek tarot dihitung sebagai damage multiplier
5. Damage dikalkulasi untuk kedua sisi
6. HP diupdate
7. Cek kondisi menang/kalah
8. Repeat sampai salah satu HP habis

---

## Step 2 — Invariant Identification

### Urutan yang TIDAK BOLEH berubah :

1. Deal kartu
2. Player turn
3. Bot turn
4. Resolve damage (update HP)
5. Cek outcome

Kalau urutan ini berubah, logic game rusak. Contoh :

- Kalau damage diproses sebelum kedua sisi main kartu, salah satu aksi akan diabaikan
- Kalau outcome dicek sebelum HP diupdate, game gak bisa deteksi pemenang dengan benar
- Kalau kartu dibagikan setelah turn, player gak punya kartu untuk dimainkan

### Komponen yang harus selalu ada :

1. **Player** (Character)
2. **Bot** (Character)
3. **CardDealer** untuk generate kartu
4. **DamageCalculator** untuk hitung damage
5. **GameSession** yang mengontrol loop

Tanpa komponen ini, core loop gak bisa berfungsi.

---

## Step 3 — Mutable Elements

1. **Formula damage** — sekarang pokerValue tarotMultiplier, bisa diganti jadi include defense, critical hit, atau armor. Tidak mempengaruhi urutan loop.

2. **Logic pembagian kartu** — rasio poker ke tarot, range value kartu, dan jumlah kartu bisa diubah. Tetap terjadi di fase deal.

3. **Range multiplier tarot** — sekarang 2x atau 3x, bisa dikembangkan untuk include healing, shield, atau efek spesial. Tetap di dalam fase deal/damage.

4. **HP Bot dan HP Player** — nilai awal bisa disesuaikan untuk balancing difficulty. Tidak mengubah urutan phase.

Semua ini mutable karena yang berubah cuma angka dan logic keputusan, bukan urutan struktural dari game loop.

---

## Step 4 — Struktur File

```
Task2/
├── include/
│   ├── Character.h
│   ├── CardDealer.h
│   ├── DamageCalculator.h
│   └── GameSession.h
├── src/
│   ├── Character.cpp
│   ├── CardDealer.cpp
│   ├── DamageCalculator.cpp
│   ├── GameSession.cpp
│   └── main.cpp
└── README.md
```

---

## Reflection

### 1. Apa invariant structure game ini?

Invariant struktur ada di urutan turn di dalam GameSession::StartGame(). Yaitu : Deal → Player Turn → Bot Turn → Resolve Damage → Check Outcome → Repeat. Urutan ini tidak boleh diubah, apapun modifikasi yang dilakukan. GameSession menjaga urutan phase ini.

### 2. Bagian mana yang mutable?

Bagian yang mutable adalah formula dan logic di dalamnya. Cara damage dihitung di DamageCalculator, cara kartu di-generate di CardDealer, dan stats awal dari Character. Semua ini bisa diubah atau diganti tanpa menyentuh GameSession.

### 3. Kalau mau tambah fitur baru, class mana yang berubah?

Kalau mau tambah fitur baru, misalnya kartu healing atau mekanik shield, yang diubah adalah CardDealer untuk generate tipe kartu baru dan DamageCalculator untuk handle efek baru. GameSession loop tetap tidak berubah sama sekali karena dia cuma panggil DealCards(), PlayerTurn(), BotTurn(), ResolveDamage(), dan CheckOutcome() tanpa peduli detail di dalamnya.

### 4. Kalau urutan loop diubah, apa yang rusak?

Kalau urutan loop diubah, misalnya cek outcome sebelum resolve damage, game gak bisa deteksi pemenang di turn yang seharusnya menang. Atau kalau bot attack sebelum kartu dibagikan, gak ada kartu untuk dimainkan. Invariant loop melindungi game dari inkonsistensi seperti ini. Pemisahan antara struktur (invariant) dan behavior (mutable) ini yang menjadi disiplin arsitektur utama.
