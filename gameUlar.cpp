#include <ncurses.h>  
#include <unistd.h>    
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

const int LEBAR = 40;
const int TINGGI = 20;
const int MAX_ULAR = 100;
const int MAX_DATA = 100;

void tampilkanLoading() {
    clear();
    attron(COLOR_PAIR(2));
    mvprintw(8, 12, "Memuat Game Snake...");
    mvprintw(9, 10, "[                    ]");
    attroff(COLOR_PAIR(2));
    refresh();

    for (int i = 1; i <= 20; i++) {
        attron(COLOR_PAIR(1));
        mvprintw(9, 10 + i, "=");
        attroff(COLOR_PAIR(1));
        refresh();
        usleep(50000);
    }
    usleep(300000);
}

void simpanSkor(const string& nama, int skor) {
    ofstream fileSkor("leaderboard.txt", ios::app);
    if (fileSkor.is_open()) {
        fileSkor << nama << " " << skor << "\n";
    }
    fileSkor.close();
}

void tampilkanLeaderboard() {
    clear();
    ifstream fileSkor;
    fileSkor.open("leaderboard.txt");

    string namaList[MAX_DATA];
    int skorList[MAX_DATA];
    int jumlahData = 0;

    if (fileSkor.fail()) {
        mvprintw(5, 5, "Belum ada data skor tersimpan!");
        mvprintw(7, 5, "Tekan tombol apa saja untuk kembali...");
        refresh();
        getch();
        return;
    }

    while (fileSkor >> namaList[jumlahData] >> skorList[jumlahData]) {
        jumlahData++;
        if (jumlahData >= MAX_DATA) break;
    }
    fileSkor.close();

    for (int i = 0; i < jumlahData - 1; i++) {
        for (int j = 0; j < jumlahData - i - 1; j++) {
            if (skorList[j] < skorList[j + 1]) {
                int tempSkor = skorList[j];
                skorList[j] = skorList[j + 1];
                skorList[j + 1] = tempSkor;

                string tempNama = namaList[j];
                namaList[j] = namaList[j + 1];
                namaList[j + 1] = tempNama;
            }
        }
    }

    WINDOW *lbWin = newwin(18, 45, 2, 5);
    box(lbWin, 0, 0);
    mvwprintw(lbWin, 1, 13, "=== LEADERBOARD ===");

    int batas = (jumlahData < 10) ? jumlahData : 10;
    for (int i = 0; i < batas; i++) {
        mvwprintw(lbWin, 3 + i, 4, "%d. %-15s : %d", i + 1, namaList[i].c_str(), skorList[i]);
    }

    mvwprintw(lbWin, 14, 4, "Tekan 'c' untuk cari nama pemain");
    mvwprintw(lbWin, 15, 4, "Tekan tombol lain untuk kembali");
    wrefresh(lbWin);
    flushinp();

    int tombol = getch();
    if (tombol == 'c' || tombol == 'C') {
        echo();
        char cariNama[30];
        mvwprintw(lbWin, 16, 4, "Masukkan nama: ");
        wrefresh(lbWin);
        wgetstr(lbWin, cariNama);
        noecho();

        bool ketemu = false;
        for (int i = 0; i < jumlahData; i++) {
            if (namaList[i] == string(cariNama)) {
                mvwprintw(lbWin, 16, 4, "Ditemukan! Peringkat %d (Skor: %d)   ", i + 1, skorList[i]);
                ketemu = true;
                break;
            }
        }
        if (!ketemu) {
            mvwprintw(lbWin, 16, 4, "Pemain '%s' tidak ditemukan!       ", cariNama);
        }
        wrefresh(lbWin);
        getch();
    }

    delwin(lbWin);
}

void mainkanGame() {
    clear();
    echo();
    char namaPemain[30];
    mvprintw(5, 5, "Masukkan Nama Pemain (tanpa spasi): ");
    refresh();
    getstr(namaPemain);
    noecho();
    flushinp();

    clear();
    refresh();

    WINDOW *arena = newwin(TINGGI, LEBAR, 2, 4);
    keypad(arena, TRUE);
    nodelay(arena, TRUE);

    int ularX[MAX_ULAR], ularY[MAX_ULAR];
    int panjangUlar = 3;
    int arah = KEY_RIGHT;
    int skor = 0;
    bool gameOver = false;

    for (int i = 0; i < panjangUlar; i++) {
        ularX[i] = (LEBAR / 2) - i;
        ularY[i] = TINGGI / 2;
    }

    int makanX = 1 + rand() % (LEBAR - 2);
    int makanY = 1 + rand() % (TINGGI - 2);

    while (!gameOver) {
        int tombol = wgetch(arena);
        switch (tombol) {
            case KEY_UP:
                if (arah != KEY_DOWN) arah = KEY_UP;
                break;
            case KEY_DOWN:
                if (arah != KEY_UP) arah = KEY_DOWN;
                break;
            case KEY_LEFT:
                if (arah != KEY_RIGHT) arah = KEY_LEFT;
                break;
            case KEY_RIGHT:
                if (arah != KEY_LEFT) arah = KEY_RIGHT;
                break;
            case 'q':
            case 'Q':
                gameOver = true;
                break;
        }

        for (int i = panjangUlar - 1; i > 0; i--) {
            ularX[i] = ularX[i - 1];
            ularY[i] = ularY[i - 1];
        }

        if (arah == KEY_UP) ularY[0]--;
        else if (arah == KEY_DOWN) ularY[0]++;
        else if (arah == KEY_LEFT) ularX[0]--;
        else if (arah == KEY_RIGHT) ularX[0]++;

        if (ularX[0] <= 0 || ularX[0] >= LEBAR - 1 || ularY[0] <= 0 || ularY[0] >= TINGGI - 1) {
            gameOver = true;
        }

        for (int i = 1; i < panjangUlar; i++) {
            if (ularX[0] == ularX[i] && ularY[0] == ularY[i]) {
                gameOver = true;
                break;
            }
        }

        if (ularX[0] == makanX && ularY[0] == makanY) {
            skor += 10;
            if (panjangUlar < MAX_ULAR) panjangUlar++;
            makanX = 1 + rand() % (LEBAR - 2);
            makanY = 1 + rand() % (TINGGI - 2);
        }

        werase(arena);
        box(arena, 0, 0);

        wattron(arena, COLOR_PAIR(3));
        mvwprintw(arena, makanY, makanX, "*");
        wattroff(arena, COLOR_PAIR(3));

        wattron(arena, COLOR_PAIR(1));
        for (int i = 0; i < panjangUlar; i++) {
            if (i == 0) mvwprintw(arena, ularY[i], ularX[i], "O");
            else mvwprintw(arena, ularY[i], ularX[i], "o");
        }
        wattroff(arena, COLOR_PAIR(1));

        mvprintw(1, 4, "Pemain: %s | Skor: %d | 'q' keluar", namaPemain, skor);
        refresh();
        wrefresh(arena);

        usleep(120000);
    }
    delwin(arena);
    simpanSkor(string(namaPemain), skor);

    clear();
    attron(COLOR_PAIR(3));
    mvprintw(8, 10, "=== GAME OVER ===");
    attroff(COLOR_PAIR(3));
    mvprintw(10, 10, "Skor Akhir %s: %d", namaPemain, skor);
    mvprintw(12, 10, "Tekan tombol apa saja untuk ke menu...");
    refresh();
    getch();
}
int tampilkanMenu() {
    const char *opsi[] = {"Mulai Game", "Leaderboard", "Keluar"};
    int jumlahOpsi = 3;
    int pilihanTerpilih = 0;

    WINDOW *menuWin = newwin(10, 30, 5, 10);
    keypad(menuWin, TRUE);

    do {
        werase(menuWin);
        box(menuWin, 0, 0);
        mvwprintw(menuWin, 1, 7, "=== SNAKE GAME ===");

        for (int i = 0; i < jumlahOpsi; i++) {
            if (i == pilihanTerpilih) {
                wattron(menuWin, A_REVERSE);
            }
            mvwprintw(menuWin, 3 + i, 5, "%s", opsi[i]);
            wattroff(menuWin, A_REVERSE);
        }
        mvwprintw(menuWin, 8, 3, "Gunakan Panah & Enter");
        wrefresh(menuWin);

        int tombol = wgetch(menuWin);
        switch (tombol) {
            case KEY_UP:
                pilihanTerpilih = (pilihanTerpilih == 0) ? jumlahOpsi - 1 : pilihanTerpilih - 1;
                break;
            case KEY_DOWN:
                pilihanTerpilih = (pilihanTerpilih == jumlahOpsi - 1) ? 0 : pilihanTerpilih + 1;
                break;
            case 10:
                delwin(menuWin);
                return pilihanTerpilih;
        }
    } while (true);
}
int main() {
    srand(time(0));
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    start_color();
    init_pair(1, COLOR_GREEN, COLOR_BLACK);
    init_pair(2, COLOR_CYAN, COLOR_BLACK);
    init_pair(3, COLOR_RED, COLOR_BLACK);

    tampilkanLoading();

    while (true) {
        clear();
        refresh();
        int pilihan = tampilkanMenu();

        if (pilihan == 0) {
            mainkanGame();
        } else if (pilihan == 1) {
            tampilkanLeaderboard();
        } else if (pilihan == 2) {
            break;
        }
    }

    endwin();
    return 0;
}
