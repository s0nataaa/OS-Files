/*
 * soalNo2.c
 * Simulasi Penggunaan Printer dengan Shared Memory & Semaphore
 *
 * Compile: gcc soalNo2.c -o soalNo2
 * Run    : ./soalNo2
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/wait.h>

#define SHM_KEY 0x1234
#define SEM_KEY 0x5678
#define MAX     100     // Kapasitas maksimum tinta
#define MIN     50      // Batas minimum tinta sebelum panggil pengisi

typedef struct {
    int printer;        // Sisa tinta saat ini
    int refill;         // Flag: 1 = butuh isi ulang
    int used;           // Jumlah pemakaian sejak isi ulang terakhir
} SharedData;

// Global untuk cleanup saat SIGINT (Ctrl+C)
int shmid_global, semid_global;
pid_t pid_pengisi_global;

// ============================================================
// Semaphore helper
// ============================================================
void sem_wait_op(int semid, int sem_num) {
    struct sembuf op = {sem_num, -1, 0};
    semop(semid, &op, 1);
}

void sem_signal_op(int semid, int sem_num) {
    struct sembuf op = {sem_num, 1, 0};
    semop(semid, &op, 1);
}

// ============================================================
// Cleanup handler — dipanggil saat program selesai / di-kill
// ============================================================
void cleanup(int sig) {
    // Kill pengisi dulu
    kill(pid_pengisi_global, SIGTERM);

    // Hapus shared memory & semaphore
    shmctl(shmid_global, IPC_RMID, NULL);
    semctl(semid_global, 0, IPC_RMID);

    printf("\n[SISTEM] Cleanup selesai. Program berhenti.\n");
    exit(0);
}

// ============================================================
// MAIN
// ============================================================
int main() {
    // -- Bersihkan SHM & SEM lama kalau masih tersisa --
    // (Fix Bug 2: sisa dari run sebelumnya yang di-kill paksa)
    int old_shm = shmget(SHM_KEY, sizeof(SharedData), 0666);
    if (old_shm >= 0) shmctl(old_shm, IPC_RMID, NULL);
    int old_sem = semget(SEM_KEY, 1, 0666);
    if (old_sem >= 0) semctl(old_sem, 0, IPC_RMID);

    // -- Buat Shared Memory --
    // Fix Bug 1: tambah IPC_CREAT
    int shmid = shmget(SHM_KEY, sizeof(SharedData), IPC_CREAT | 0666);
    if (shmid < 0) { perror("shmget gagal"); exit(EXIT_FAILURE); }

    SharedData *data = (SharedData *)shmat(shmid, NULL, 0);
    if (data == (SharedData *)-1) { perror("shmat gagal"); exit(EXIT_FAILURE); }

    // Inisialisasi data awal
    data->printer = MAX;
    data->refill  = 0;
    data->used    = 0;

    // -- Buat Semaphore --
    int semid = semget(SEM_KEY, 1, IPC_CREAT | 0666);
    if (semid < 0) { perror("semget gagal"); exit(EXIT_FAILURE); }
    semctl(semid, 0, SETVAL, 1); // Inisialisasi semaphore = 1 (binary/mutex)

    // Simpan ke global untuk cleanup
    shmid_global = shmid;
    semid_global = semid;

    printf("=== PROGRAM PRINTER ===\n");
    fflush(stdout);
    printf("Tinta awal: %d kertas\n\n", data->printer);
    fflush(stdout);

    // ============================================================
    // FORK: Process PENGISI
    // ============================================================
    pid_t pid_pengisi = fork();
    if (pid_pengisi < 0) { perror("fork pengisi gagal"); exit(EXIT_FAILURE); }

    if (pid_pengisi == 0) {
        /* --- CHILD: PENGISI --- */
        srand(time(NULL) ^ getpid());
        while (1) {
            // Tunggu sampai ada flag refill
            if (data->refill == 1) {
                sem_wait_op(semid, 0); // Kunci akses — karyawan tidak boleh pakai saat pengisian

                int refilltotal = (rand() % 11) + 10; // Random 10-20 kertas
                int prevTinta   = data->printer;

                data->printer += refilltotal;
                if (data->printer > MAX) data->printer = MAX; // Jangan melebihi kapasitas

                printf("[PENGISI] Sedang mengisi tinta...\n");
                printf("[PENGISI] Tinta diisi +%d kertas. Tinta: %d -> %d kertas\n\n",
                        refilltotal, prevTinta, data->printer);

                // Reset flag & counter setelah isi ulang
                data->refill = 0;
                data->used   = 0;

                sleep(2); // Simulasi waktu mengisi
                sem_signal_op(semid, 0); // Buka kunci — karyawan boleh pakai lagi
            }
            usleep(100000); // Polling setiap 100ms
        }
        exit(0);
    }

    pid_pengisi_global = pid_pengisi;

    // Daftarkan signal handler untuk cleanup saat Ctrl+C
    signal(SIGINT, cleanup);

    // ============================================================
    // FORK: Process KARYAWAN (3 karyawan)
    // ============================================================
    int jumlah_karyawan = 3;
    pid_t pidMilikKaryawanPertama, pidMilikKaryawanKedua, pidMilikKaryawanKetiga;
    pid_t *pids[] = {
        &pidMilikKaryawanPertama,
        &pidMilikKaryawanKedua,
        &pidMilikKaryawanKetiga
    };

    for (int i = 0; i < jumlah_karyawan; i++) {
        *pids[i] = fork();
        if (*pids[i] < 0) { perror("fork karyawan gagal"); exit(EXIT_FAILURE); }

        if (*pids[i] == 0) {
            /* --- CHILD: KARYAWAN --- */
            char name[30];
            sprintf(name, "Karyawan %d", i + 1);
            srand(time(NULL) ^ getpid()); // Seed berbeda tiap child

            while (1) {
                sleep((rand() % 3) + 1); // Simulasi jeda antar penggunaan (1-3 detik)

                // Fix Bug 3: cek & set refill di dalam semaphore
                sem_wait_op(semid, 0);

                // Cek apakah tinta sudah di bawah batas minimum
                if (data->printer <= MIN) {
                    printf("[%s] Tinta tinggal %d (<= %d). Memanggil pengisi!\n\n",
                            name, data->printer, MIN);
                    data->refill = 1;
                    sem_signal_op(semid, 0);
                    sleep(3); // Tunggu pengisi selesai
                    continue;
                }

                // Cek apakah sedang dalam proses refill
                if (data->refill == 1) {
                    sem_signal_op(semid, 0);
                    sleep(2); // Tunggu pengisi selesai
                    continue;
                }

                // --- Gunakan printer ---
                int lembar = (rand() % 5) + 1; // Random 1-5 lembar
                data->printer -= lembar;
                data->used++;

                printf("[%s] Sedang print..\n", name);
                printf("[%s] Telah print %d kertas. Sisa kapasitas printer adalah %d kertas\n\n",
                        name, lembar, data->printer);

                // Setiap 5 kali pemakaian → panggil pengisi
                if (data->used >= 5) {
                    printf("Sudah 5 kali, %s memanggil pengisi.\n\n", name);
                    data->refill = 1;
                }

                sem_signal_op(semid, 0); // Fix Bug 3: lepas kunci setelah selesai
            }
            exit(0);
        }
    }

    // ============================================================
    // PARENT menunggu semua karyawan
    // Fix Bug 5: tambah wait() agar tidak ada zombie
    // ============================================================
    for (int i = 0; i < jumlah_karyawan; i++) {
        wait(NULL);
    }

    // Setelah semua karyawan selesai, kill pengisi & cleanup
    kill(pid_pengisi, SIGTERM);
    wait(NULL);

    shmdt(data);
    shmctl(shmid, IPC_RMID, NULL);
    semctl(semid, 0, IPC_RMID);

    printf("\n=== PROGRAM SELESAI ===\n");
    return 0;
}

