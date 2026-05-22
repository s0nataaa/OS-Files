/*
 * Soal2_NIMTanpaNol.c
 * Simulasi Hierarki Alur Komando — fork() & wait()
 *
 * Hierarki:
 *         A (Jendral Rusdi)
 *        / \
 *       B   C (Mayor Reza Kecap | Mayor Epstein)
 *      / \
 *     D   E (Sersan Ambatukam | Sersan Ambatublow)
 *
 * Urutan tampil: A → B → D → E → C
 *
 * Compile: gcc Soal2_NIMTanpaNol.c -o soal2
 * Run    : ./soal2
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <sys/wait.h>
#include <sys/types.h>

/* Fungsi untuk mengubah string menjadi HURUF KAPITAL (tugas Process C) */
void to_uppercase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = toupper(str[i]);
    }
}

int main() {
    char pesan[256];

    /* ============================================================
     * PROCESS A — Jendral Rusdi
     * Menerima input kalimat dari keyboard
     * ============================================================ */
    printf("============================================\n");
    printf("[Process A] Jendral Rusdi (PID=%d)\n", getpid());
    printf("[Process A] Masukkan pesan: ");
    fgets(pesan, sizeof(pesan), stdin);

    // Hapus newline di akhir string dari fgets
    pesan[strcspn(pesan, "\n")] = '\0';

    printf("[Process A] Pesan diterima: \"%s\"\n", pesan);
    printf("[Process A] Meneruskan perintah ke Mayor Reza Kecap (B) dan Mayor Epstein (C)...\n");
    printf("============================================\n");

    /* ============================================================
     * FORK 1: Process A membuat Process C (Mayor Epstein)
     * Dibuat LEBIH DULU tapi akan di-wait() oleh A
     * sehingga C baru jalan setelah B, D, E selesai
     * ============================================================ */
    pid_t pid_c = fork();

    if (pid_c < 0) {
        perror("Fork untuk Process C gagal");
        exit(1);
    }

    if (pid_c == 0) {
        /* --------------------------------------------------------
         * PROCESS C — Mayor Epstein
         * Tugas: Ubah pesan menjadi HURUF KAPITAL
         * -------------------------------------------------------- */
        char pesan_rahasia[256];
        strcpy(pesan_rahasia, pesan); // Salin pesan dari A (inherited)

        to_uppercase(pesan_rahasia);

        printf("\n============================================\n");
        printf("[Process C] Mayor Epstein (PID=%d, ParentPID=%d)\n",
               getpid(), getppid());
        printf("[Process C] Memproses pesan menjadi format RAHASIA...\n");
        printf("[Process C] Pesan rahasia: \"%s\"\n", pesan_rahasia);
        printf("============================================\n");

        exit(0); // Process C selesai
    }

    /* ============================================================
     * FORK 2: Process A membuat Process B (Mayor Reza Kecap)
     * ============================================================ */
    pid_t pid_b = fork();

    if (pid_b < 0) {
        perror("Fork untuk Process B gagal");
        exit(1);
    }

    if (pid_b == 0) {
        /* --------------------------------------------------------
         * PROCESS B — Mayor Reza Kecap
         * Tugas: Mendelegasikan ke Process D dan E
         * -------------------------------------------------------- */
        printf("\n============================================\n");
        printf("[Process B] Mayor Reza Kecap (PID=%d, ParentPID=%d)\n",
               getpid(), getppid());
        printf("[Process B] Pesan diterima: \"%s\"\n", pesan);
        printf("[Process B] Mendelegasikan ke Sersan Ambatukam (D) dan Ambatublow (E)...\n");
        printf("============================================\n");

        /* ------ FORK 3: Process B membuat Process D ------ */
        pid_t pid_d = fork();

        if (pid_d < 0) {
            perror("Fork untuk Process D gagal");
            exit(1);
        }

        if (pid_d == 0) {
            /* ------------------------------------------------
             * PROCESS D — Sersan Ambatukam
             * ------------------------------------------------ */
            printf("\n============================================\n");
            printf("[Process D] Sersan Ambatukam (PID=%d, ParentPID=%d)\n",
                   getpid(), getppid());
            printf("[Process D] Pesan diterima: \"%s\"\n", pesan);
            printf("[Process D] Siap melaksanakan perintah!\n");
            printf("============================================\n");

            exit(0); // Process D selesai
        }

        /* B menunggu D selesai dulu sebelum fork E
         * → Memastikan urutan D sebelum E */
        waitpid(pid_d, NULL, 0);

        /* ------ FORK 4: Process B membuat Process E ------ */
        pid_t pid_e = fork();

        if (pid_e < 0) {
            perror("Fork untuk Process E gagal");
            exit(1);
        }

        if (pid_e == 0) {
            /* ------------------------------------------------
             * PROCESS E — Sersan Ambatublow
             * ------------------------------------------------ */
            printf("\n============================================\n");
            printf("[Process E] Sersan Ambatublow (PID=%d, ParentPID=%d)\n",
                   getpid(), getppid());
            printf("[Process E] Pesan diterima: \"%s\"\n", pesan);
            printf("[Process E] Siap melaksanakan perintah!\n");
            printf("============================================\n");

            exit(0); // Process E selesai
        }

        /* B menunggu E selesai → tidak ada zombie */
        waitpid(pid_e, NULL, 0);

        printf("\n[Process B] Semua sersan telah menyelesaikan tugas!\n");
        exit(0); // Process B selesai
    }

    /* ============================================================
     * PROCESS A — menunggu B selesai dulu, BARU C dieksekusi
     * Ini yang memastikan urutan: A → B → D → E → C
     * ============================================================ */
    waitpid(pid_b, NULL, 0); // Tunggu B (dan turunannya D, E) selesai
    waitpid(pid_c, NULL, 0); // Tunggu C selesai

    printf("\n============================================\n");
    printf("[Process A] Semua proses telah selesai.\n");
    printf("[Process A] Jendral Rusdi mengakhiri komando.\n");
    printf("============================================\n");

    return 0;
}